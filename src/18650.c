// Motions of the minigame players: which motion plays, squashing, effect models. Mario Party 2: 19BF0.c.

#include "common.h"
#include "game/hmfman.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/mgplayer_defs.h"

void MgModelMotionEndHide(u8 mdl);
f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

void MgPlayerEffectRewind(omObjData *obj);

void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);

s32 MgPlayerMotionCheck(omObjData *obj, u16 motion);

void MgPlayerMotionCopy(omObjData *obj, s32 src, s32 dst);

s32 MgPlayerMotionSwapPlay(omObjData *obj, u16 motion, u16 topMotion);

s32 MgPlayerStateGet(omObjData *obj);
#include "common.h"
#include "game/mgplayer.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/mgplayer_defs.h"
#include "18650.h"


u16 MgPlayerMotionGet(omObjData *obj);

f32 Hu3DMotionMaxTimeGet(s16 motion);

void MgPlayerMotionTexSet(omObjData *obj);
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr);

s32 Hu3DMotionCreate(void *data, s32 flags);

void Hu3DMotionShiftStartSet(s16 modelId, f32 frame);

f32 Hu3DMotionShiftTimeGet(s16 idx);

s32 MgPlayerMotionForce(omObjData *obj, u16 motion);

s16 MotionModelRead(s32);

// Current motion number.
u16 MgPlayerMotionGet(omObjData *obj) {
    return *(u16 *) ((u8 *) (obj->data) + 0xCA) & 0x3FFF;
}

// Groups the current motion into a state bit.
s32 MgPlayerStateGet(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 ret;
    u16 id;

    if (work->loopCount == 0xFFFF) {
        return MG_STATE_END;
    }
    id = MgPlayerMotionGet(obj);
    switch (id) {
        case MG_MOTION_IDLE:
        case 11:
        case 24:
            ret = MG_STATE_IDLE;
            break;
        case MG_MOTION_SINK:
            ret = MG_STATE_SINK;
            break;
        case MG_MOTION_WALK:
        case MG_MOTION_RUN:
        case MG_MOTION_RUN_TURN_L:
        case MG_MOTION_RUN_TURN_R:
            ret = MG_STATE_MOVE;
            break;
        case 25:
        case 27:
            ret = MG_STATE_8;
            break;
        case 26:
            ret = MG_STATE_10;
            break;
        case MG_MOTION_JUMP:
            ret = MG_STATE_JUMP;
            break;
        case MG_MOTION_THROW:
            ret = MG_STATE_THROW;
            break;
        case MG_MOTION_PUNCH:
            ret = MG_STATE_PUNCH;
            break;
        case MG_MOTION_AIR_ATTACK:
            ret = MG_STATE_AIR_ATTACK;
            break;
        case MG_MOTION_HIPDROP:
            ret = MG_STATE_HIPDROP;
            break;
        case MG_MOTION_LAND:
            ret = MG_STATE_LAND;
            break;
        case MG_MOTION_HIPDROP_END:
        case MG_MOTION_RECOVER:
        case 28:
        case MG_MOTION_HIT_FRONT:
        case MG_MOTION_HIT_BACK:
        case MG_MOTION_GETUP_FRONT:
        case MG_MOTION_GETUP_BACK:
            ret = MG_STATE_RECOVER;
            break;
        case MG_MOTION_HURT_FRONT:
        case 12:
        case 29:
            ret = MG_STATE_HURT_FRONT;
            break;
        case MG_MOTION_HURT_BACK:
        case 23:
            ret = MG_STATE_HURT_BACK;
            break;
        case 13:
        case 14:
        case 15:
            ret = MG_STATE_STOP;
            break;
        case MG_MOTION_BRAKE:
            ret = MG_STATE_BRAKE;
            break;
        case MG_MOTION_TURN:
            ret = MG_STATE_TURN;
            break;
        default:
            ret = 0;
            break;
    }
    work->actionFlags = ret;
    return ret;
}

// Hides a model once its motion has finished.
void MgModelMotionEndHide(u8 mdl) {
    f32 frame;

    if (mdl != 0) {
        frame = Hu3DMotionTimeGet(mdl);
        if (frame >= Hu3DModelMotionMaxTimeGet(mdl)) {
            Hu3DModelAttrChange(mdl, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Hides the effect models (slots 3 to 8) whose motion has finished.
void MgPlayerEffectRewind(omObjData *obj) {
    s32 i;

    for (i = 3; i < 9; i++) {
        if (i >= obj->mdlcnt) {
            break;
        }
        MgModelMotionEndHide(obj->model[i]);
    }
}

// Shows one effect model at a position.
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY) {
    u8 mdl = obj->model[index];
    f32 frame;

    if (obj->mdlcnt <= index) {
        return;
    }
    if (mdl != 0) {
        frame = Hu3DMotionTimeGet(mdl);
        if (frame >= Hu3DModelMotionMaxTimeGet(mdl)) {
            if (HmfModelData[mdl].hmf->colorMotion != NULL) {
                HmfModelData[mdl].hmf->colorMotion->time = 0.0f;
            }
            Hu3DMotionTimeSet(mdl, 0.0f);
        }
        Hu3DModelAttrChange(mdl, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(mdl, x, y, z);
        Hu3DModelRotSet(mdl, rotX, rotY, 0.0f);
    }
}

// Sets the face animation for the current motion.
void MgPlayerMotionTexSet(omObjData *obj) {
    MgPlayerData *work = obj->data;
    MgMotionTimer *timer = &work->timer;
    s16 *motions = obj->motion;
    s16 motion;
    s16 attr = 0;

    if (timer->attr & MG_MOTION_ATTR_LOOP) {
        attr = 2;
    }
    if (work->motions[MG_MOTION_FACE].attr & MG_MOTION_ATTR_FILE) {
        motion = motions[MG_MOTION_FACE] & 0x3FFF;
        Hu3DMotionOverlaySet(obj->model[0], motion, attr);
    } else {
        motion = Hu3DModelMotionGet(obj->motion[MG_MOTION_FACE] & 0x3FFF);
        Hu3DMotionOverlaySet(obj->model[0], motion, attr);
    }
}

// Starts a requested motion on the model, or else counts the finished loops of the current one.
void MgPlayerMotionUpdate(omObjData *obj) {
    s16 model = obj->model[0];
    MgPlayerData *work = obj->data;
    MgMotionTimer *timer;
    f32 frame;
    s16 motion;
    s32 attr;
    u16 interp;
    MgPlayerMotion *entry;

    if (work->motionChangeF != 0) {
        attr = 0;
        if (work->loopNum != 0) {
            timer = &work->timer;
            if (timer->attr & 4) {
                motion = obj->motion[timer->motionNo] & 0x3FFF;
                work->frameMax = Hu3DMotionMaxTimeGet(motion);
                interp = work->frameMax / 5.0f;
            } else {
                motion = Hu3DModelMotionGet(obj->motion[timer->motionNo] & 0x3FFF);
                work->frameMax = Hu3DModelMotionMaxTimeGet(obj->motion[timer->motionNo] & 0x3FFF);
                interp = work->frameMax / 5.0f;
            }
            if (timer->attr & 1) {
                attr = 2;
            }
            Hu3DMotionShiftSet(model, motion, 0, interp, attr);
            Hu3DMotionShiftStartSet(model, timer->loopStart);
            if (work->stateFlags & 0x100) {
                MgPlayerMotionTexSet(obj);
            }
        }
        work->motionChangeF = 0;
    } else {
        entry = MgPlayerMotionGet(obj) + work->motions;
        if (entry->attr & 1) {
            return;
        }
        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(model);
        }
        if (frame >= work->frameMax) {
            work->loopCount++;
            if (work->loopNum <= work->loopCount) {
                work->loopNum = 0;
                work->loopCount = 0xFFFF;
            }
        }
    }
}

void Hu3DMotionNext(HmfModel *model, u16 frames);

// Squash and stretch after being flattened, squeezing under something overhead, and the blinking after a hit.
void MgPlayerSquashUpdate(omObjData *obj) {
    MgPlayerData *work = obj->data;
    u16 time;
    u16 end;
    u16 blinkTime;
    s32 hide;
    s32 count;
    f32 frame;
    f32 scaleY;
    f32 scaleXZ;

    if (work->stateFlags & 7) {
        work->squashTime += 2;
        if (work->stateFlags & 2) {
            time = 60;
            end = 106;
            scaleY = 0.6f;
            scaleXZ = work->squashScale * 1.4f;
        } else {
            time = 120;
            end = 166;
            scaleY = 0.1f;
            scaleXZ = work->squashScale * 1.6f;
            if (work->squashTime >= 120 && (work->stateFlags & 1)) {
                work->stateFlags = (work->stateFlags & ~1) | 4;
            }
        }
        if (work->squashTime < end) {
            if (work->squashTime <= time) {
                obj->scale.x = obj->scale.z = scaleXZ;
                obj->scale.y = scaleY;
            } else if (work->squashTime <= time + 10) {
                frame = work->squashTime - time;
                obj->scale.y = frame * 0.05f + 0.2;
                obj->scale.z = obj->scale.x = 1.8 - frame * 0.08f;
            } else if (work->squashTime <= time + 20) {
                count = work->squashTime - 10;
                frame = count - time;
                obj->scale.y = 0.9 - frame * 0.05f;
                obj->scale.z = obj->scale.x = frame * 0.05f + 1.0;
            } else if (work->squashTime <= time + 30) {
                count = work->squashTime - 20;
                frame = count - time;
                obj->scale.y = frame * 0.05f + 0.7;
                obj->scale.z = obj->scale.x = 1.4 - frame * 0.04f;
            } else if (work->squashTime <= time + 38) {
                count = work->squashTime - 30;
                frame = count - time;
                obj->scale.y = 1.3 - frame * 0.1f;
                obj->scale.z = obj->scale.x = frame * 0.02f + 1.0;
            } else {
                count = work->squashTime - 38;
                frame = count - time;
                obj->scale.y = frame * 0.1f + 0.3;
                obj->scale.z = obj->scale.x = 1.1 - frame * 0.01f;
            }
        } else {
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            work->stateFlags &= ~7;
            work->squashTime = 0;
        }
    }
    if (work->blinkTime != 0) {
        blinkTime = work->blinkTime;
        work->blinkTime = blinkTime - 1;
        if (work->blinkTime == 0) {
            if (mgBlinkHoldCnt != 0) {
                work->blinkTime = blinkTime;
            } else {
                work->unkB0 = 1;
            }
        }
        hide = work->unkB0 & 1;
        hide = !hide;
        Hu3DModelAttrChange(*obj->model, 4, hide = hide * 4);
        if (hide != 0) {
            Hu3DMotionNext(&HmfModelData[*obj->model], 2);
        }
        work->unkB0 = (work->unkB0 + 1) & 3;
    }
    MgPlayerEffectRewind(obj);
}

// Starts a squash effect.
void MgPlayerSquashStart(omObjData *obj, u8 bits) {
    MgPlayerData *work = obj->data;

    work->stateFlags |= bits;
    work->squashTime = 0;
}

// Fills in the request for the next motion.
void MgMotionTimerSet(MgMotionTimer *change, u16 attr, u16 motionNo, u16 loopStart) {
    change->attr = attr;
    change->motionNo = motionNo;
    change->time = 0;
    change->loopStart = loopStart;
}

// True if the player is in this motion.
s32 MgPlayerMotionCheck(omObjData *obj, u16 motion) {
    MgPlayerData *work = obj->data;

    return work->timer.motionNo == motion;
}

// True if the player that owns this work is in this motion.
s32 MgWorkMotionCheck(MgPlayerData *work, s32 motion) {
    return work->timer.motionNo == (motion & 0xFFFF);
}

// Changes motion if the current one can be interrupted.
s32 MgPlayerMotionSet(omObjData *obj, u16 motion) {
    MgPlayerData *work = obj->data;
    MgPlayerMotion *entry;
    s16 attr;
    u16 loopStart;

    if (work->motionLockF != 0) {
        return 0;
    }
    entry = &work->motions[MgPlayerMotionGet(obj)];
    if (work->loopCount != 0xFFFF) {
        if ((entry->attr & 2) || MgWorkMotionCheck(work, motion) != 0) {
            return 0;
        }
    }
    entry = &work->motions[motion];
    if ((u16) obj->motion[motion] == 0xFFFF) {
        return 0;
    }
    attr = entry->attr;
    loopStart = entry->loopStart;
    work->loopCount = 0;
    work->loopNum = 1;
    MgMotionTimerSet(&work->timer, attr, motion, loopStart);
    work->motionChangeF = 1;
    return 1;
}

// Changes motion even if the current one can't be interrupted.
s32 MgPlayerMotionForce(omObjData *obj, u16 motion) {
    MgPlayerData *work = obj->data;
    MgPlayerMotion *entry;
    s16 attr;
    u16 loopStart;

    if (work->motionLockF != 0 || (entry = &work->motions[motion], (u16) obj->motion[motion] == 0xFFFF)) {
        return 0;
    }
    attr = entry->attr;
    loopStart = entry->loopStart;
    work->loopCount = 0;
    work->loopNum = 1;
    MgMotionTimerSet(&work->timer, attr, motion, loopStart);
    work->motionChangeF = 1;
    return 1;
}

// Plays a motion, with the motion of another slot on top of it.
s32 MgPlayerMotionSwapPlay(omObjData *obj, u16 motion, u16 topMotion) {
    MgPlayerData *work = obj->data;

    if (MgPlayerMotionForce(obj, motion) == 1) {
        MgPlayerMotionSwap(obj, MG_MOTION_FACE, topMotion);
        work->stateFlags |= MG_PLAYER_HOLD_MOTION;
        return 1;
    }
    return 0;
}

// Copies one motion slot to another.
void MgPlayerMotionCopy(omObjData *obj, s32 src, s32 dst) {
    obj->motion[dst] = obj->motion[src];
}

// Sets a motion slot's flags and the frame it starts again from.
void MgPlayerMotionAttrSet(omObjData *obj, s32 no, s16 attr, s16 loopStart) {
    MgPlayerMotion *motion;

    motion = &((MgPlayerData *) obj->data)->motions[no];
    motion->attr = attr;
    motion->loopStart = loopStart;
}

// Swaps two motion slots.
void MgPlayerMotionSwap(omObjData *obj, s32 no1, s32 no2) {
    MgPlayerData *work = obj->data;
    s32 motion = obj->motion[no1];
    MgPlayerMotion *motion1;
    MgPlayerMotion *motion2;
    u16 attr;
    u16 loopStart;

    obj->motion[no1] = obj->motion[no2];
    obj->motion[no2] = motion;
    motion1 = &work->motions[no1];
    motion2 = &work->motions[no2];
    loopStart = motion1->loopStart;
    attr = motion1->attr;
    motion1->loopStart = motion2->loopStart;
    motion1->attr = motion2->attr;
    motion2->loopStart = loopStart;
    motion2->attr = attr;
}

// Puts a motion file in a slot.
void MgPlayerMotionRegister(omObjData *obj, u16 index, s32 file, u16 attr, u16 loopStart) {
    s16 motion = MotionModelRead(file);

    if (motion >= 0) {
        MgPlayerData *work = obj->data;
        MgPlayerMotion *entry;
        obj->motion[index] = motion;
        entry = &work->motions[index];
        entry->attr = attr;
        entry->loopStart = loopStart;
    }
}

// Reads a motion from a data file and puts it in a slot.
void MgPlayerMotionRegisterData(omObjData *obj, u16 index, s32 dataNum, s32 attr, u16 loopStart) {
    MgPlayerData *data;
    MgPlayerMotion *entry;
    s16 motion;

    motion = Hu3DMotionCreate(DataRead(dataNum), 0x18);
    if (motion < 0) {
        return;
    }
    data = obj->data;
    obj->motion[index] = motion;
    entry = &data->motions[index];
    entry->attr = attr | MG_MOTION_ATTR_FILE;
    entry->loopStart = loopStart;
}
