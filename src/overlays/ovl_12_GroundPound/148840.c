// Ground Pound: the player, the computer player and small helper functions.

#include "common.h"

// For each level: chance out of 256 that a computer player goes to a pointed post.
u8 groundPound_ComPointedChance[] = { 128, 84, 42, 0 };
// For each level: chance out of 1024 that a pointed post in the way is not noticed.
u8 groundPound_ComMissChance[] = { 0, 42, 84, 128, 0, 0, 0, 0, 0, 0, 0, 0 };
s32 groundPound_RandomSeed = 0;

typedef struct { char pad_00[0x56]; u8 padNo; char pad_57; s8 playerNo; char pad_59[0x83]; s32 hitFunc; } PlayerInitWork;
extern f32 MgAccelDiv;
extern s32 groundPound_HurtTimer;
extern u16 groundPound_ComButtonOld;
// Set, but never read.
extern u8 groundPound_ComPadNo;
extern s32 groundPound_WalkState;
extern s32 groundPound_WalkEndWait;
extern s32 groundPound_ClearF;
extern Vec groundPound_PlayerStartPos;
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void groundPound_PlayerMain(omObjData *arg0);
void groundPound_ComInit(omObjData *arg0);
s32 groundPound_RandomGet(void);

// Loads the character with the motions and sets the start values.
void groundPound_PlayerCreate(omObjData *obj) {
    PlayerInitWork *work;
    s32 dir;
    s32 motNo;
    s32 random;
    s32 i;

    groundPound_HurtTimer = 0;
    groundPound_ClearF = 0;
    groundPound_WalkState = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    if (i >= 4) {
        i = 0;
    }
    dir = CharFileNoTbl[GwPlayer[i].character].motionDir;
    motNo = CharFileNoTbl[GwPlayer[i].character].model[1];
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, dir, motNo, i, 0x699, 0x689);
    obj->scale.x *= 1.3f;
    obj->scale.y *= 1.3f;
    obj->scale.z *= 1.3f;
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1A, 0x68D);
    obj->model[5] = LoadFormFile(0x1C, 0x68D);
    obj->model[7] = LoadFormFile(0x1E, 0x68D);
    obj->model[8] = LoadFormFile(0x1D, 0x68D);
    work = obj->data;
    omSetTra(obj, groundPound_PlayerStartPos.x, groundPound_PlayerStartPos.y, groundPound_PlayerStartPos.z);
    MgAccelDiv = 10.0f;
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegister(obj, 6, dir | 5, 1, 19);
    MgPlayerMotionRegister(obj, 8, dir | 9, 1, 29);
    MgPlayerMotionRegister(obj, 9, dir | 0xA, 1, 39);
    MgPlayerMotionRegister(obj, 17, dir | 0x18, 0, 14);
    MgPlayerMotionRegister(obj, 18, dir | 0x1C, 2, 0);
    MgPlayerMotionRegister(obj, 19, dir | 0x1D, 2, 0);
    MgPlayerMotionRegister(obj, 10, dir | 0x1E, 1, 39);
    MgPlayerMotionRegister(obj, 21, dir | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x60, 1, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x61, 1, 0);
    MgPlayerMotionRegister(obj, 16, dir | 0x17, 1, 0);
    MgPlayerMotionRegister(obj, 30, dir | 0x63, 0, 0);
    MgPlayerMotionRegister(obj, 31, dir | 0x64, 0, 0);
    random = groundPound_RandomGet();
    motNo = 0x38;
    if (random & 1) {
        motNo = 0xF;
    }
    MgPlayerMotionRegister(obj, 13, dir | motNo, 1, 119);
    motNo = 0x10 | ((random & 8) ? 0 : 0x3C);
    MgPlayerMotionRegister(obj, 14, dir | motNo, 1, 120);
    MgPlayerMotionRegister(obj, 23, dir | 0x49, 1, 0);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerObjs[MgPlayerNum++] = obj;
    MgPlayerMotionSet(obj, 1);
    if (GwPlayer[work->playerNo].flags & 1) {
        groundPound_ComPadNo = work->padNo;
        groundPound_ComButtonOld = 0;
        groundPound_ComInit(obj);
    }
    work->hitFunc = 0;
    groundPound_WalkEndWait = 10;
    obj->func_ptr = groundPound_PlayerMain;
}

typedef struct { char pad_00[0x56]; s8 padNo; char pad_57; s8 playerNo; } PlayerMainWork;
s32 MgWorkMotionCheck(unkGlobalStruct_00*, s32);
void groundPound_PostCheck(omObjData *arg0);
void groundPound_ComMain(omObjData *arg0);
extern u16 ContBtn[4];
extern s8 ContStkY[4];

extern f32 groundPound_WalkGoalX;
// Runs one player in every frame.
void groundPound_PlayerMain(omObjData *obj) {
    PlayerMainWork *work = obj->data;

    if (mgPlayStat == 1) {
        if (groundPound_HurtTimer != 0) {
            if (--groundPound_HurtTimer == 0) {
                MgPlayerMotionSet(obj, 0);
            }
        }
    }
    if ((GwPlayer[work->playerNo].flags & 1) && mgPlayStat == 1) {
        groundPound_ComMain(obj);
    }
    switch (groundPound_WalkState) {
        case 1:
            ContBtnTrg[work->padNo] &= 0x1030;
            ContBtn[work->padNo] &= 0x1030;
            ContStkX[work->padNo] = 0;
            ContStkY[work->padNo] = 0;
            if (obj->trans.x > groundPound_WalkGoalX) {
                if (obj->trans.x - groundPound_WalkGoalX < 10.0f) {
                    groundPound_WalkState = 2;
                } else {
                    ContStkX[work->padNo] = -127;
                }
            } else {
                if (groundPound_WalkGoalX - obj->trans.x < 10.0f) {
                    groundPound_WalkState = 2;
                } else {
                    ContStkX[work->padNo] = 127;
                }
            }
            break;
        case 2:
            ContBtnTrg[work->padNo] &= 0x1030;
            ContBtn[work->padNo] &= 0x1030;
            ContStkX[work->padNo] = 0;
            ContStkY[work->padNo] = 0;
            if (groundPound_WalkEndWait != 0) {
                groundPound_WalkEndWait--;
            } else if (MgWorkMotionCheck(work, 0) != 0 && mgPlayStat != 2) {
                mgPlayStat = 2;
            }
            break;
    }
    MgPlayerMain(obj);
    groundPound_PostCheck(obj);
}

typedef struct { f32 x; f32 z; u16 flags; s16 no; } HitPost;
typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x1C]; u32 motionFlags; } FlatHitWork;
extern f32 groundPound_PostRadius;
// Square of the distance at which a post is hit.
extern f32 groundPound_HitDist2;
extern HitPost groundPound_FlatPost[];
extern s8 groundPound_FlatPostSink[];
f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DMotionShiftTimeGet(s16 idx);
void groundPound_ButterflyAwayStart(s16 arg0);
void groundPound_ButterflyLightSet(s16 arg0);
extern f32 groundPound_NearDist2;

// Hits of the flat posts. A post that stands keeps the player out. 1 = all flat posts are in the ground.
s32 groundPound_FlatPostCheck(omObjData *obj) {
    FlatHitWork *work = obj->data;
    HitPost *post = groundPound_FlatPost;
    s32 result = 1;
    s32 i;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 scale;
    s16 time;

    for (i = 0; i < 7; i++, post++) {
        if (post->flags == 0) {
            break;
        }
        dx = post->x - obj->trans.x;
        dz = post->z - obj->trans.z;
        dist = dx * dx + dz * dz;
        if (dist < groundPound_HitDist2 && !(post->flags & 2)) {
            if (obj->trans.y < 125.0f) {
                time = Hu3DMotionShiftTimeGet(obj->model[0]);
                if (time == -1.0f) {
                    time = Hu3DMotionTimeGet(obj->model[0]);
                }
                if (groundPound_WalkState == 0 && dist < groundPound_HitDist2 && (((work->motionFlags >> 9) & 1) & (time > 17))) {
                    groundPound_FlatPostSink[i] = 10;
                    post->flags |= 2;
                    HuAudFXPlayPlayerChecked(0x19C, 0);
                    groundPound_ButterflyAwayStart(post->no);
                } else if (dist < groundPound_NearDist2) {
                    if (dist != 0.0f) {
                        scale = groundPound_PostRadius / kmc_sqrtf(dist);
                        obj->trans.x = post->x - dx * scale;
                        obj->trans.z = post->z - dz * scale;
                    } else {
                        dist = work->angle;
                        obj->trans.x = sindf(dist) * groundPound_PostRadius + post->x;
                        obj->trans.z = cosdf(dist) * groundPound_PostRadius + post->z;
                    }
                }
            } else if (dist < groundPound_HitDist2) {
                groundPound_ButterflyLightSet(post->no);
            }
        }
        if (!(post->flags & 2)) {
            result = 0;
        }
    }
    return result;
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; char pad_40[0x18]; s8 playerNo; char pad_59[3]; u32 motionFlags; } PointedHitWork;
extern HitPost groundPound_PointedPost[];
void omVibrate(s16 player, s16 duration, s16 off, s16 on);

// The same for the pointed posts. A pound on them hurts the player.
void groundPound_PointedPostCheck(omObjData *obj) {
    PointedHitWork *work = obj->data;
    HitPost *post = groundPound_PointedPost;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 scale;
    s16 time;
    s32 i;

    for (i = 9; i != 0; i--, post++) {
        if (post->flags == 0) {
            break;
        }
        dx = post->x - obj->trans.x;
        dz = post->z - obj->trans.z;
        dist = dx * dx + dz * dz;
        if (obj->trans.y < 125.0f) {
            time = Hu3DMotionShiftTimeGet(obj->model[0]);
            if (time == -1.0f) {
                time = Hu3DMotionTimeGet(obj->model[0]);
            }
            if (dist < groundPound_HitDist2) {
                if (((work->motionFlags >> 9) & 1) & (time > 17)) {
                    MgPlayerMotionSet(obj, 0x17);
                    work->fallSpeed = -1.029f;
                    groundPound_HurtTimer = 60;
                    PlaySound(0x268);
                    CharFXPlayPlayer(0x45F, work->playerNo);
                    groundPound_ButterflyAwayStart(post->no);
                    omVibrate(work->playerNo, 0x14, 0, 0x14);
                    post->flags |= 2;
                }
            }
            if (dist < groundPound_NearDist2) {
                if (dist != 0.0f) {
                    scale = groundPound_PostRadius / kmc_sqrtf(dist);
                    obj->trans.x = post->x - dx * scale;
                    obj->trans.z = post->z - dz * scale;
                } else {
                    dist = work->angle;
                    obj->trans.x = sindf(dist) * groundPound_PostRadius + post->x;
                    obj->trans.z = cosdf(dist) * groundPound_PostRadius + post->z;
                }
            }
        } else if (dist < groundPound_HitDist2) {
            groundPound_ButterflyLightSet(post->no);
        }
    }
}

typedef struct {
    /* 0x00 */ char pad_00[72];
    /* 0x48 */ f32 radius;
} RadiusWork;

// Checks which post the player hits.
void groundPound_PostCheck(omObjData *obj) {
    f32 hitDist;
    f32 nearDist;
    RadiusWork *work;

    work = obj->data;
    hitDist = (f32) ((f64) work->radius + 49.4);
    groundPound_PostRadius = hitDist;
    groundPound_HitDist2 = hitDist * hitDist;
    nearDist = (f32) ((f64) work->radius + 45.5);
    groundPound_PostRadius = nearDist;
    groundPound_NearDist2 = nearDist * nearDist;
    groundPound_PointedPostCheck(obj);
    if (groundPound_FlatPostCheck(obj) != 0) {
        groundPound_ClearF = 1;
    }
}

typedef struct { char pad_00[0x58]; s8 playerNo; } ComInitWork;
extern void *groundPound_ComTarget;
extern s32 groundPound_ComBlockNo;
extern s32 groundPound_ComBlockWait;
extern s32 groundPound_ComLevel;

void groundPound_ComInit(omObjData *obj) {
    ComInitWork *work = obj->data;

    groundPound_ComBlockNo = -1;
    groundPound_ComBlockWait = 0;
    groundPound_ComLevel = GwPlayer[work->playerNo].cpu_difficulty;
    groundPound_ComTarget = 0;
}

typedef struct { f32 x; f32 z; u16 flags; char pad_0A[2]; } ComPost;

// Nearest post that was not pounded yet, of the flat or, by chance, of the pointed ones.
void *groundPound_ComPostFind(omObjData *obj) {
    ComPost *nearest;
    ComPost *post;
    f32 best;
    f32 dist;
    f32 dx;
    f32 dz;
    s32 i;

    i = groundPound_RandomGet() & 0xFF;
    if (i < groundPound_ComPointedChance[groundPound_ComLevel]) {
        post = (ComPost *) groundPound_PointedPost;
    } else {
        post = (ComPost *) groundPound_FlatPost;
    }
    best = 2560000.0f;
    nearest = NULL;
    for (i = 0; i < 7; i++, post++) {
        if (post->flags == 0) {
            break;
        }
        if (!(post->flags & 2)) {
            dx = obj->trans.x - post->x;
            dz = obj->trans.z - post->z;
            dist = dx * dx + dz * dz;
            if (dist < best) {
                best = dist;
                nearest = post;
            }
        }
    }
    return nearest;
}

// Pointed post next to the player in the direction angle, -1 = none.
s32 groundPound_ComPostAhead(omObjData *obj, f32 angle) {
    ComPost *post = groundPound_PointedPost;
    s32 result = -1;
    f32 dx;
    f32 dz;
    s32 i;

    for (i = 0; i < 9; i++, post++) {
        if (post->flags == 0) {
            break;
        }
        dx = post->x - obj->trans.x;
        dz = post->z - obj->trans.z;
        if (dx * dx + dz * dz < groundPound_NearDist2) {
            if (fabs(angle - atan2df(dz, dx)) < 45.0) {
                result = i;
                break;
            }
        }
    }
    return result;
}

typedef struct { f32 x; f32 z; u16 flags; char pad_0A[2]; } ComTargetPost;
typedef struct { char pad_00[0x48]; f32 radius; char pad_4C[0xA]; s8 padNo; } ComWork;
extern s32 groundPound_ComFrame;

// Computer player: walks to a post, jumps, and pounds it with Z.
void groundPound_ComMain(omObjData *obj) {
    ComWork *work = obj->data;
    u16 button = 0;
    ComTargetPost *target;
    f32 dx;
    f32 dz;
    f32 angle;
    f32 dist;

    groundPound_NearDist2 = 16900.0f;
    groundPound_PostRadius = work->radius + 0.0f;
    groundPound_HitDist2 = groundPound_PostRadius * groundPound_PostRadius;
    groundPound_ComFrame++;
    if (groundPound_ComTarget == 0) {
        groundPound_ComTarget = groundPound_ComPostFind(obj);
        if (groundPound_ComTarget == 0) {
            return;
        }
    }
    target = (ComTargetPost *) groundPound_ComTarget;
    dx = target->x - obj->trans.x;
    dz = target->z - obj->trans.z;
    angle = atan2df(dz, dx);
    dist = dx * dx + dz * dz;
    if (dist < groundPound_NearDist2) {
        if (dist < groundPound_HitDist2) {
            groundPound_ComTarget = 0;
            groundPound_ComBlockWait = 0;
            button |= 0x2000;
        } else if (groundPound_ComFrame & 3) {
            button |= 0x8000;
        }
    }
    if (groundPound_ComBlockNo < 0) {
        if (groundPound_ComBlockWait == 0) {
            groundPound_ComBlockNo = groundPound_ComPostAhead(obj, angle);
            if (groundPound_ComBlockNo >= 0) {
                if ((groundPound_RandomGet() & 0x3FF) < groundPound_ComMissChance[groundPound_ComLevel]) {
                    groundPound_ComBlockNo = -1;
                }
                groundPound_ComBlockWait = 15;
            }
        } else {
            groundPound_ComBlockWait--;
        }
    } else {
        target = (ComTargetPost *) &groundPound_PointedPost[groundPound_ComBlockNo];
        dx = target->x - obj->trans.x;
        dz = target->z - obj->trans.z;
        dist = dx * dx + dz * dz;
        if (dist < groundPound_HitDist2) {
            if (!(target->flags & 2)) {
                button |= 0x2000;
            }
            groundPound_ComBlockNo = -1;
            groundPound_ComBlockWait = 15;
        } else if (dist < groundPound_NearDist2) {
            if (groundPound_ComFrame & 3) {
                button |= 0x8000;
            }
        } else {
            groundPound_ComBlockNo = -1;
            groundPound_ComBlockWait = 15;
        }
    }
    ContBtnTrg[work->padNo] = ContBtn[work->padNo] = button;
    ContBtnTrg[work->padNo] = button & (button ^ groundPound_ComButtonOld);
    groundPound_ComButtonOld = button;
    ContStkX[work->padNo] = cosdf(angle) * 80.0f;
    ContStkY[work->padNo] = -sindf(angle) * 80.0f;
}

void groundPound_WalkStart(f32 goalX) {
    s32 state;

    groundPound_WalkGoalX = goalX;
    state = 2;
    if (goalX != 0.0f) {
        state = 1;
    }
    groundPound_WalkState = state;
}

// Sets up the camera.
void groundPound_CameraInit(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
}

// Next random number. A seed of 0 gives a new start value.
u32 groundPound_RandomNext(u32 seed) {
    s32 high, low;

    if (seed == 0) {
        seed = rand8();
        seed = seed ^ osGetCount();
        seed ^= 0xD826BC89;
    }

    high = seed / 0x1F31D;
    low = seed - (high * 0x1F31D);
    seed = high * 0xB14;
    seed =  seed - low * 0x41A7;
    return seed;
}

s32 groundPound_RandomGet(void) {
    return groundPound_RandomSeed = groundPound_RandomNext(groundPound_RandomSeed);
}
