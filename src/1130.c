// Physics of the minigame players: walking, jumping, punching, floors, walls and collisions. Mario Party 2: 1060.c.

#include "common.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/mgitem.h"
#include "game/mgplayer_defs.h"
#include "game/hmfman.h"
#include "1130.h"

extern Vec3f mgPlayerPosOld;

void MgPlayerThrow(void*, f32 speed);
void HmfSprAttrChange(s16, u8, u8);
void HmfSprRestart(s16);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DMotionShiftTimeGet(s16);

f32 MgFloorHeightSelect(omObjData *obj, f32 y);

s32 MgTriSideCheck(Vec *pos, s16 *face, s16 (*verts)[3]);
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);

s32 MgSphereFaceHitSide(HmfHitCircle *sphere, s16 *face, s16 (*verts)[3]);

s32 MgFaceInsideCheck(Vec *pos, s16 *face, s16 (*verts)[3], Vec *dir);
f32 MgEdgeSideGet(f32 x, f32 y, f32 z, s16 *a, s16 *b, Vec *dir);

s32 MgFaceInsideCheckXZ(Vec *pos, s16 *face, s16 (*verts)[3]);
f32 HuTriSideXZ(f32 x, f32 z, s16 *a, s16 *b);

void MgPlayerPushFace(omObjData *obj);

s32 MgFaceCallInsideCheck(s32 model, s16 *face, s16 (*verts)[3], Vec *pos);

void MgPlayerTiltUpdate(omObjData *obj, Vec *normal);

void MgPlayerPushAdd(f32 dx, f32 dz, f32 dist);
s32 HuVecNormalizeCheck(Vec *v);

f32 MgTriHeightGet(f32 x, f32 y, f32 z, s16 (*verts)[3], s16 *face, Vec *dir, Vec *out);

void MgPlayerBump(omObjData *obj, HmfHitCircle *sphere, f32 speed);
extern Vec MgWallPos[];
void omVibrate(s16 player, s16 duration, s16 off, s16 on);

typedef struct MgWallSphere {
    HmfHitCircle local;
    Vec world;
} MgWallSphere;
extern u16 ContBtn[];
extern f32 MgFallSpeedStart;
extern omObjData *MgFloorObjs[];

s32 MgMeshWallCollide(s32 model, s16 *face, s16 (*verts)[3], HmfHitCircle *sphere);
s32 ColQuadNearest(Vec *quad, Vec *pos, f32 radius, Vec *out);
s32 ColTriangleNearest(Vec *tri, Vec *pos, f32 radius, Vec *out);

s32 MgMeshWallCollideMtx(s32 model, s16 *face, s16 (*verts)[3], MgWallSphere *sphere);
void MgMtxMultVec(f32 mtx[4][4], Vec *v);
extern f32 MgObjMtx[4][4];
extern f32 MgObjMtxInv[4][4];

s8 MgPlayerWallCheck(omObjData *obj, HmfHitCircle *sphere, f32 speed);
void MgBoxCollide(omObjData *obj, HmfHitCircle *sphere);
void MgBoxWallCollide(omObjData *obj, HmfHitCircle *sphere, f32 height);
void Hu3DGridHitCheck(s16 model, HmfHitList *list, Hu3DAnimHitFunc func, Vec *pos);
void MgObjMtxInvGet(f32 (*mtx)[4], f32 (*inv)[4], Vec *pos, omObjData *obj);
s32 MgAreaCheckMargin(HmfObjData *area, Vec *pos, f32 margin);
s32 MgWallBumpCheck(s8 no);

s32 MgPlayerPlayerCollide(omObjData *obj, f32 x, f32 y, f32 z);

f32 MgFloorStandCheck(omObjData *obj, f32 rotY, f32 x, f32 y, f32 z);
s32 MgPlayerAreaCheck(Vec *pos, MgObjWork *work);
s16 *Hu3DGridHitListNext(HmfHitList *list);
f32 HuFaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face);
f32 MgFloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal);
void Hu3DShadowConform(s16 modelId, Vec *normal);

void MgDebugCamera(omObjData *obj, s32 playerNo);
extern s8 MgDebugMenuNo;
extern u8 MgDebugToggleF;
extern f32 MgDebugRadius;
extern f32 MgDebugHeight;

s32 MgBoxCornerCheck(HmfHitCircle *sphere, MgObjWork *work);
f32 HuAngleWrap(f32 angle);
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);
s32 MgPlayerGrab(omObjData *obj, omObjData *other);
s32 MgAreaCheck(HmfObjData *area, Vec *pos);
void MgMtxMultVecY(f32 mtx[4][4], Vec *vec);
void MgMtxRotVec(f32 mtx[4][4], Vec *vec);
void MgPlayerModelDispSet(omObjData *obj, u8 index, u8 show);
void HmfSprFrameSet(s16 index, u16 arg1);
void MgPlayerSquashStart(omObjData *obj, u8 bits);
void MgPlayerKnockbackPair(omObjData *a, omObjData *b);
void MgPlayerStumble(omObjData *obj, f32 x, f32 z);
void MgPlayerSePlay(MgPlayerData *work, s32 se);
f32 MgFloorFallCheck(omObjData *obj, f32 x, f32 y, f32 z, f32 prevY);
s32 MgPlayerStateGet(omObjData *obj);
f32 MgPlayerSpeedStepGet(f32 speed);
void MgPlayerSink(omObjData *obj, f32 x, f32 y, f32 z);
void MgPlayerPunchHitCheck(omObjData *obj, f32 x, f32 y, f32 z);
s32 MgStickSmooth(omObjData *obj, s16 x, s16 z);
s16 MgStickRotateGet(s16 index, s16 limit, s8 x, s8 y);
void MgPlayerGrabEnd(omObjData *obj);
void MgStickClamp(s16 *stickX, s16 *stickY);
void MgObjTransSet(omObjData *obj, f32 x, f32 y, f32 z);
void MgPlayerSquashUpdate(omObjData *obj);

// Height on a mesh triangle along a direction.
f32 MgTriHeightGet(f32 x, f32 y, f32 z, s16 (*verts)[3], s16 *face, Vec *dir, Vec *out) {
    s16 *v = verts[face[1]];
    f32 px = v[0];
    f32 py = v[1];
    f32 pz = v[2];
    f32 dx = dir->x;
    f32 dy = dir->y;
    f32 dz = dir->z;
    Vec n;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 d;
    f32 t;

    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &n);
    nx = n.x;
    ny = n.y;
    nz = n.z;
    d = nx * dx + ny * dy + nz * dz;
    t = (nx * (px - x) + ny * (py - y) + nz * (pz - z)) / d;
    x += dx * t;
    out->x = x;
    y += dy * t;
    out->y = y;
    z += dz * t;
    out->z = z;
    return y;
}

// Returns the floor's height if the player's hit flag 0x2 is set for the floor object stood on, else the player's own height.
f32 MgFloorHeightSelect(omObjData *obj, f32 y) {
    MgPlayerData *player = obj->data;
    f32 curY = obj->trans.y;

    if (player->hitFlags[(u8)player->floorNo] & 2) {
        curY = y;
    }
    return curY;
}

// Tests which side of a triangle's plane a point is on: -1 or 1.
s32 MgTriSideCheck(Vec *pos, s16 *face, s16 (*verts)[3]) {
    Vec n;
    s16 *v;
    f32 dx;
    f32 dy;
    f32 dz;

    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &n);
    v = verts[face[1]];
    dx = v[0];
    dy = v[1];
    dz = v[2];
    dx -= pos->x;
    dy -= pos->y;
    dz -= pos->z;
    if (!(dx * n.x + dy * n.y + dz * n.z < 0.0f)) {
        return 1;
    }
    return -1;
}

// Moves a sphere onto the plane of a wall face. Returns its side, -1 or 1, or 0 if the sphere is too far away or the face is a floor.
s32 MgSphereFaceHitSide(HmfHitCircle *sphere, s16 *face, s16 (*verts)[3]) {
    Vec n;
    s16 *v;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 move;
    s32 side = -1;

    if ((face[0] & 0x3F00) > 0x200) {
        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &n);
        v = verts[face[1]];
        x = v[0];
        y = v[1];
        z = v[2];
        dx = x - sphere->pos.x;
        dy = y - sphere->pos.y;
        dz = z - sphere->pos.z;
        dist = dx * n.x + dy * n.y + dz * n.z;
        if (dist >= 0.0f) {
            side = 1;
        }
        dist = fabs(dist);
        if (dist > sphere->radius) {
            return 0;
        }
        move = dx * n.x + dy * n.y + dz * n.z;
        sphere->pos.x += move * n.x;
        sphere->pos.y += move * n.y;
        sphere->pos.z += move * n.z;
        return side;
    }
    return 0;
}

// Which side of a mesh edge a point is on.
f32 MgEdgeSideGet(f32 x, f32 y, f32 z, s16 *a, s16 *b, Vec *dir) {
    f32 ax = a[0] - x;
    f32 ay = a[1] - y;
    f32 az = a[2] - z;
    f32 bx = b[0] - x;
    f32 by = b[1] - y;
    f32 bz = b[2] - z;

    return (ay * bz - az * by) * dir->x + (az * bx - ax * bz) * dir->y + (ax * by - ay * bx) * dir->z;
}

// Tests whether a point is inside a mesh face.
s32 MgFaceInsideCheck(Vec *pos, s16 *face, s16 (*verts)[3], Vec *dir) {
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    s32 count = ((u16)face[0] >> 14) + 2;
    s32 i;
    s32 next;

    face++;
    if (MgEdgeSideGet(x, y, z, verts[face[0]], verts[face[1]], dir) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            if (MgEdgeSideGet(x, y, z, verts[face[i]], verts[face[next]], dir) < 0.0f) {
                return FALSE;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            if (MgEdgeSideGet(x, y, z, verts[face[i]], verts[face[next]], dir) > 0.0f) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// Flat (X/Z) inside test for a mesh face.
s32 MgFaceInsideCheckXZ(Vec *pos, s16 *face, s16 (*verts)[3]) {
    f32 x;
    f32 z;
    s32 count;
    s32 i;
    s32 next;

    if ((u32)(face[0] & 0x3F00) > 0x200) {
        return FALSE;
    }
    x = pos->x;
    z = pos->z;
    count = ((u16)face[0] >> 14) + 2;
    face++;
    if (HuTriSideXZ(x, z, verts[face[0]], verts[face[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            if (HuTriSideXZ(x, z, verts[face[i]], verts[face[next]]) < 0.0f) {
                return FALSE;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            if (HuTriSideXZ(x, z, verts[face[i]], verts[face[next]]) > 0.0f) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// Collision with items (they hurt, give coins or are pushed) and with other players (jump on the head, push). Returns 2 when the player has jumped on somebody.
s32 MgPlayerPlayerCollide(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *player = obj->data;
    f32 radius = player->radius;
    f32 step = player->speed;
    MgItemWork *itemWork;
    omObjData *other;
    MgPlayerData *otherPlayer;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 flatDist;
    f32 dot;
    f32 bottom;
    f32 xx;
    f32 zz;
    u16 i;
    u8 sprite;
    u8 model;

    if (player->stateFlags & MG_PLAYER_SLOW) {
        step *= 0.6f;
    }
    if (player->velY != VEL_Y_GROUNDED) {
        step *= player->airSpeedScale * player->speedScale;
    } else {
        step *= player->speedScale;
    }
    x += sindf(player->angle) * step;
    z += cosdf(player->angle) * step;
    player->punchF = 0;
    for (i = 0; i < MgObjNum; i++) {
        other = MgObjs[i];
        itemWork = other->data;
        if (itemWork->active == 0) {
            continue;
        }
        dx = other->trans.x - (x + MgFloorPushX);
        dy = other->trans.y - y;
        dz = other->trans.z - (z + MgFloorPushZ);
        flatDist = 100.0f;
        if (itemWork->height != 0.0f && other->trans.y <= y && y <= other->trans.y + itemWork->height) {
            flatDist = kmc_sqrtf(dx * dx + dz * dz) - (radius + itemWork->radius);
        }
        dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (radius + itemWork->radius);
        if (dist < 0.0f || flatDist < 0.0f) {
            if (player->hitFunc != NULL && player->hitFunc(obj, other) == 1) {
                continue;
            }
            // Type 7 hurts. The player blinks and is safe for the next 105 frames.
            if (itemWork->type == 7) {
                if (player->blinkTime != 0) {
                    mgBlinkHoldCnt++;
                } else if (!(player->stateFlags & MG_PLAYER_STEADY)) {
                    dot = sindf(player->angle);
                    dot = MgDirDot(dot, cosdf(player->angle), dx, dz);
                    if (player->stateFlags & MG_PLAYER_HOLD) {
                        MgPlayerThrow(obj, MgSpeedWalk);
                    }
                    if (dot > 0.0f) {
                        MgPlayerMotionSet(obj, MG_MOTION_HURT_FRONT);
                        player->speed = -MgSpeedMax;
                    } else {
                        MgPlayerMotionSet(obj, MG_MOTION_HURT_BACK);
                        player->speed = MgSpeedMax;
                    }
                    player->velY = -MgJumpSpeed * 0.7f;
                    player->blinkTime = 105;
                    MgPlayerEffectPlay(obj, 5, other->trans.x, y, other->trans.z, 0.0f, atan2df(dx, dz) + 180.0f);
                    MgPlayerSePlay2(player, MG_SE_HIT);
                    omVibrate(player->playerNo, 2, 2, 20);
                }
            } else if (itemWork->flags & MG_ITEM_CARRY) {
                if (itemWork->flags & MG_ITEM_HELD) {
                    continue;
                }
                dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (itemWork->radius + player->radius);
                if (dist < 0.0f) {
                    if (itemWork->velY < VEL_Y_GROUNDED) {
                        itemWork->velY = -MgJumpSpeed * 0.6f;
                        dot = sindf(itemWork->rotY);
                        if (MgDirDot(dot, cosdf(itemWork->rotY), dx, dz) < 0.0f) {
                            itemWork->speed = -MgSpeedSlow;
                        } else {
                            itemWork->speed = MgSpeedSlow;
                        }
                    } else if (itemWork->speed == MgSpeedStop) {
                        if (player->velY != VEL_Y_GROUNDED) {
                            MgPlayerStumble(obj, dx, dz);
                            MgPlayerSePlay(player, MG_SE_STOMP);
                        } else {
                            if (dx == 0.0f && dz == 0.0f) {
                                dx = sindf(player->angle);
                                dz = cosdf(player->angle);
                            }
                            MgPlayerPushAdd(dx, dz, dist);
                        }
                    } else {
                        itemWork->speed = -itemWork->speed;
                    }
                }
            } else if (player->blinkTime != 0) {
                mgBlinkHoldCnt++;
            } else {
                sprite = itemWork->sprites[3];
                model = other->model[3];
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
                HmfSprFrameSet(sprite, 0);
                HmfSprAttrChange(sprite, 4, 4);
                Hu3DModelPosSet(model, x, y, z);
                Hu3DModelScaleSet(model, 5.0f, 5.0f, 5.0f);
                switch (itemWork->type) {
                    case 3:
                        GwPlayer[player->playerNo].coins_mg += 1;
                        PlaySound(0xFC);
                        break;
                    case 4:
                        GwPlayer[player->playerNo].coins_mg += 3;
                        PlaySound(0xFD);
                        break;
                    case 5:
                        GwPlayer[player->playerNo].coins_mg += 2;
                        PlaySound(0x105);
                        break;
                    case 6:
                        GwPlayer[player->playerNo].coins_mg += 5;
                        PlaySound(0x109);
                        omVibrate(player->playerNo, 2, 3, 10);
                        break;
                }
                itemWork->active = 0;
                MgPlayerModelDispSet(other, 0, 0);
                MgPlayerModelDispSet(other, 1, 0);
            }
        }
    }
    y += player->radius;
    for (i = 0; i < MgPlayerNum; i++) {
        other = MgPlayerObjs[i];
        otherPlayer = other->data;
        if (player == otherPlayer) {
            continue;
        }
        dx = other->trans.x - (x + MgFloorPushX);
        dy = other->trans.y + otherPlayer->radius - y;
        dz = other->trans.z - (z + MgFloorPushZ);
        xx = dx * dx;
        zz = dz * dz;
        dist = kmc_sqrtf(xx + zz) - (player->radius + otherPlayer->radius) * 0.6f;
        flatDist = kmc_sqrtf(xx + dy * dy + zz) - (otherPlayer->radius + player->radius);
        if ((dist < 0.0f || flatDist < 0.0f) && player->velY != VEL_Y_GROUNDED && !(player->stateFlags & MG_PLAYER_NO_STOMP)) {
            // Landing on the head: the feet must be within the height of the other player.
            bottom = y - (otherPlayer->height + otherPlayer->radius);
            if (bottom <= other->trans.y && other->trans.y <= y - player->radius + player->height) {
                if (!(otherPlayer->stateFlags & MG_PLAYER_SQUASH_ANY) && player->blinkTime == 0 && otherPlayer->blinkTime == 0) {
                    if (otherPlayer->velY != VEL_Y_GROUNDED) {
                        if (player->actionFlags & MG_STATE_HIPDROP) {
                            if (dist < 0.0f && dy < -player->height * 0.5f) {
                                MgPlayerEffectPlay(obj, 7, x, y, z, 0.0f, 0.0f);
                                if (!(otherPlayer->stateFlags & MG_PLAYER_STEADY)) {
                                    MgPlayerSquashStart(other, 1);
                                    MgPlayerMotionSet(other, MG_MOTION_HIT_FRONT);
                                    if (otherPlayer->stateFlags & MG_PLAYER_HOLD) {
                                        MgPlayerThrow(other, MgSpeedSlow);
                                    }
                                }
                                otherPlayer->velY = player->velY;
                                otherPlayer->speed = MgSpeedStop;
                                MgPlayerStumble(obj, dx, dz);
                                MgPlayerSePlay(player, MG_SE_STOMP);
                            } else {
                                if (MgKnockbackF == 1) {
                                    MgPlayerKnockbackPair(obj, other);
                                } else {
                                    dist = kmc_sqrtf(dx * dx + dz * dz) - (otherPlayer->radius + player->radius);
                                    MgPlayerPushAdd(dx, dz, dist);
                                }
                                return 0;
                            }
                        } else {
                            if (dist < 0.0f && dy < -player->height * 0.2) {
                                if (!(otherPlayer->stateFlags & MG_PLAYER_STEADY)) {
                                    MgPlayerEffectPlay(obj, 6, x, y, z, -90.0f, 0.0f);
                                    MgPlayerSquashStart(other, 2);
                                    if (otherPlayer->stateFlags & MG_PLAYER_HOLD) {
                                        MgPlayerThrow(other, MgSpeedSlow);
                                    }
                                }
                                if (otherPlayer->velY < 0.0f) {
                                    otherPlayer->velY = 0.0f;
                                }
                                otherPlayer->speed = MgSpeedStop;
                                MgPlayerStumble(obj, dx, dz);
                                MgPlayerSePlay(player, MG_SE_STOMP);
                            } else {
                                if (MgKnockbackF == 1) {
                                    MgPlayerKnockbackPair(obj, other);
                                } else {
                                    dist = kmc_sqrtf(dx * dx + dz * dz) - (otherPlayer->radius + player->radius);
                                    MgPlayerPushAdd(dx, dz, dist);
                                }
                                return 0;
                            }
                        }
                        omVibrate(player->playerNo, 2, 3, 10);
                        omVibrate(otherPlayer->playerNo, 2, 3, 10);
                        return 2;
                    }
                    if (dist < 0.0f && dy < 0.0f) {
                        if (!(otherPlayer->stateFlags & MG_PLAYER_STEADY)) {
                            if (player->actionFlags & MG_STATE_HIPDROP) {
                                MgPlayerSquashStart(other, 1);
                                MgPlayerMotionSet(other, MG_MOTION_IDLE);
                                MgPlayerEffectPlay(obj, 7, x, y, z, 0.0f, 0.0f);
                                if (otherPlayer->stateFlags & MG_PLAYER_HOLD) {
                                    MgPlayerThrow(other, MgSpeedSlow);
                                }
                            } else {
                                MgPlayerEffectPlay(obj, 6, x, y, z, -90.0f, 0.0f);
                                MgPlayerSquashStart(other, 2);
                                if (otherPlayer->stateFlags & MG_PLAYER_HOLD) {
                                    MgPlayerThrow(other, MgSpeedSlow);
                                }
                            }
                        }
                        MgPlayerStumble(obj, dx, dz);
                        MgPlayerSePlay(player, MG_SE_STOMP);
                        omVibrate(player->playerNo, 2, 3, 10);
                        omVibrate(otherPlayer->playerNo, 2, 2, 20);
                        return 2;
                    }
                    MgPlayerStumble(obj, dx, dz);
                    player->velY = -MgJumpSpeed * 0.6f;
                    player->speed = player->speed * 0.5;
                    MgPlayerSePlay(player, MG_SE_STOMP);
                    omVibrate(player->playerNo, 2, 3, 10);
                    omVibrate(otherPlayer->playerNo, 2, 2, 20);
                } else if (player->velY != VEL_Y_GROUNDED && otherPlayer->velY != VEL_Y_GROUNDED) {
                    if (player->blinkTime != 0 || otherPlayer->blinkTime != 0) {
                        if (MgKnockbackF == 1) {
                            MgPlayerKnockbackPair(obj, other);
                            omVibrate(player->playerNo, 2, 3, 10);
                            return 0;
                        }
                        MgPlayerPushAdd(dx, dz, flatDist);
                        return 0;
                    }
                } else {
                    if (player->actionFlags & MG_STATE_HIPDROP) {
                        MgPlayerEffectPlay(obj, 7, x, y, z, 0.0f, 0.0f);
                        omVibrate(player->playerNo, 2, 3, 10);
                        MgPlayerStumble(obj, dx, dz);
                        MgPlayerSePlay(player, MG_SE_STOMP);
                    } else {
                        MgPlayerEffectPlay(obj, 6, x, y, z, -90.0f, 0.0f);
                        omVibrate(player->playerNo, 2, 3, 10);
                        MgPlayerStumble(obj, dx, dz);
                        MgPlayerSePlay(player, MG_SE_STOMP);
                    }
                }
            } else if (flatDist < 0.0f) {
                if (MgKnockbackF == 1) {
                    MgPlayerKnockbackPair(obj, other);
                } else {
                    MgPlayerPushAdd(dx, dz, flatDist);
                }
            }
        } else {
            dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (otherPlayer->radius + player->radius);
            if (dist < 0.0f) {
                if (otherPlayer->velY != VEL_Y_GROUNDED && player->velY == VEL_Y_GROUNDED) {
                    continue;
                }
                MgPlayerPushAdd(dx, dz, dist);
                player->hitObjNo = i;
            }
        }
    }
    return 0;
}

// If this frame's push is longer than the player's radius, replaces it with a step backward at the player's speed, probably so that no one is pushed through a wall.
void MgPlayerPushFace(omObjData *obj) {
    MgPlayerData *player = obj->data;
    f32 radius = player->radius;
    f32 rotY;

    if (kmc_sqrtf(MgFloorPushX * MgFloorPushX + MgFloorPushZ * MgFloorPushZ) > radius
        || fabs(MgFloorPushX) > radius || fabs(MgFloorPushZ) > radius) {
        rotY = player->angle;
        MgFloorPushX = -sindf(rotY) * player->speed;
        MgFloorPushZ = -cosdf(rotY) * player->speed;
    }
}

// Face callback that calls MgFaceInsideCheckXZ.
s32 MgFaceCallInsideCheck(s32 model, s16 *face, s16 (*verts)[3], Vec *pos) {
    return MgFaceInsideCheckXZ(pos, face - 1, verts);
}

// Sphere against the walls of a mesh.
s32 MgMeshWallCollide(s32 model, s16 *face, s16 (*verts)[3], HmfHitCircle *sphere) {
    HmfHitCircle pos;
    Vec center;
    Vec hit;
    Vec quad[4];
    Vec tri[3];
    Vec dir;
    f32 dx;
    f32 dz;
    f32 push;
    s32 result;
    s32 side;
    s16 *type;

    center.x = pos.pos.x = sphere->pos.x + MgFloorPushX;
    center.y = pos.pos.y = sphere->pos.y;
    center.z = pos.pos.z = sphere->pos.z + MgFloorPushZ;
    pos.radius = sphere->radius;
    type = face - 1;
    side = MgSphereFaceHitSide(&pos, type, verts);
    if (side == 0) {
        return 0;
    }
    if (((u16)*type >> 14) + 2 == 4) {
        quad[0].x = verts[face[0]][0];
        quad[0].y = verts[face[0]][1];
        quad[0].z = verts[face[0]][2];
        quad[1].x = verts[face[1]][0];
        quad[1].y = verts[face[1]][1];
        quad[1].z = verts[face[1]][2];
        quad[2].x = verts[face[2]][0];
        quad[2].y = verts[face[2]][1];
        quad[2].z = verts[face[2]][2];
        quad[3].x = verts[face[3]][0];
        quad[3].y = verts[face[3]][1];
        quad[3].z = verts[face[3]][2];
        result = ColQuadNearest(quad, &center, pos.radius, &hit);
    } else {
        tri[0].x = verts[face[0]][0];
        tri[0].y = verts[face[0]][1];
        tri[0].z = verts[face[0]][2];
        tri[1].x = verts[face[1]][0];
        tri[1].y = verts[face[1]][1];
        tri[1].z = verts[face[1]][2];
        tri[2].x = verts[face[2]][0];
        tri[2].y = verts[face[2]][1];
        tri[2].z = verts[face[2]][2];
        result = ColTriangleNearest(tri, &center, pos.radius, &hit);
    }
    if (result == 1) {
        MgWallPos[MgWallHitNum].x = hit.x;
        MgWallPos[MgWallHitNum].y = hit.y;
        MgWallPos[MgWallHitNum].z = hit.z;
        MgWallHitNum++;
        dx = hit.x - center.x;
        dz = hit.z - center.z;
        push = pos.radius - kmc_sqrtf(dx * dx + dz * dz);
        if (side > 0) {
            face--;
            if (MgTriSideCheck(&mgPlayerPosOld, face, verts) < 0) {
                dir.x = mgPlayerPosOld.x - center.x;
                dir.y = mgPlayerPosOld.y - center.y;
                dir.z = mgPlayerPosOld.z - center.z;
                HuVecNormalizeCheck(&dir);
                if (MgFaceInsideCheck(&center, face, verts, &dir) == 1) {
                    push = kmc_sqrtf(dx * dx + dz * dz) + pos.radius;
                }
            } else {
                push = 0.0f;
            }
        }
        MgPlayerPushAdd(-dx, -dz, push);
    }
    return result;
}

// Same, for a mesh with a transform.
s32 MgMeshWallCollideMtx(s32 model, s16 *face, s16 (*verts)[3], MgWallSphere *sphere) {
    HmfHitCircle pos;
    HmfHitCircle center;
    Vec hit;
    Vec quad[4];
    Vec tri[3];
    Vec dir;
    f32 dx;
    f32 dz;
    f32 push;
    s32 result;
    s32 side;
    s16 *type;

    center.pos.x = pos.pos.x = sphere->local.pos.x + MgFloorPushX;
    center.pos.y = pos.pos.y = sphere->local.pos.y;
    center.pos.z = pos.pos.z = sphere->local.pos.z + MgFloorPushZ;
    pos.radius = center.radius = sphere->local.radius;
    type = face - 1;
    side = MgSphereFaceHitSide(&pos, type, verts);
    if (side == 0) {
        return 0;
    }
    if (((u16)*type >> 14) + 2 == 4) {
        quad[0].x = verts[face[0]][0];
        quad[0].y = verts[face[0]][1];
        quad[0].z = verts[face[0]][2];
        quad[1].x = verts[face[1]][0];
        quad[1].y = verts[face[1]][1];
        quad[1].z = verts[face[1]][2];
        quad[2].x = verts[face[2]][0];
        quad[2].y = verts[face[2]][1];
        quad[2].z = verts[face[2]][2];
        quad[3].x = verts[face[3]][0];
        quad[3].y = verts[face[3]][1];
        quad[3].z = verts[face[3]][2];
        result = ColQuadNearest(quad, &center.pos, pos.radius, &hit);
    } else {
        tri[0].x = verts[face[0]][0];
        tri[0].y = verts[face[0]][1];
        tri[0].z = verts[face[0]][2];
        tri[1].x = verts[face[1]][0];
        tri[1].y = verts[face[1]][1];
        tri[1].z = verts[face[1]][2];
        tri[2].x = verts[face[2]][0];
        tri[2].y = verts[face[2]][1];
        tri[2].z = verts[face[2]][2];
        result = ColTriangleNearest(tri, &center.pos, pos.radius, &hit);
    }
    if (result == 1) {
        center.pos.x = sphere->world.x + MgFloorPushX;
        center.pos.y = sphere->world.y;
        center.pos.z = sphere->world.z + MgFloorPushZ;
        MgMtxMultVec(MgObjMtx, &hit);
        MgWallPos[MgWallHitNum].x = hit.x;
        MgWallPos[MgWallHitNum].y = hit.y;
        MgWallPos[MgWallHitNum].z = hit.z;
        MgWallHitNum++;
        dx = hit.x - center.pos.x;
        dz = hit.z - center.pos.z;
        push = pos.radius - kmc_sqrtf(dx * dx + dz * dz);
        if (side > 0) {
            pos.pos.x = mgPlayerPosOld.x;
            pos.pos.y = mgPlayerPosOld.y;
            pos.pos.z = mgPlayerPosOld.z;
            MgMtxMultVec(MgObjMtxInv, &pos.pos);
            face--;
            if (MgTriSideCheck(&pos.pos, face, verts) < 0) {
                dir.x = pos.pos.x - center.pos.x;
                dir.y = pos.pos.y - center.pos.y;
                dir.z = pos.pos.z - center.pos.z;
                HuVecNormalizeCheck(&dir);
                if (MgFaceInsideCheck(&center.pos, face, verts, &dir) == 1) {
                    push = kmc_sqrtf(dx * dx + dz * dz) + pos.radius;
                }
            } else {
                push = 0.0f;
            }
        }
        if (push >= 0.0f) {
            MgPlayerPushAdd(-dx, -dz, push);
        }
    }
    return result;
}

// Moves a player who stands on the floor: collisions, floor under the new place, shadow and slope. Returns the height, or MG_HEIGHT_NONE when a fall starts.
f32 MgFloorStandCheck(omObjData *obj, f32 rotY, f32 x, f32 y, f32 z) {
    s8 floorNo = -1;
    HmfHitCircle sphere;
    Vec faceNormal;
    Vec floorNormal;
    Vec *normal = NULL;
    MgPlayerData *player = obj->data;
    MgObjWork *floor;
    MgObjWork *ground;
    s16 (*verts)[3];
    s16 *face;
    f32 newX;
    f32 newZ;
    f32 shadowY;
    f32 maxY;
    f32 floorY;
    f32 speed;
    f32 weight;
    f32 step;
    s16 model;

    player->floorNo = player->hitObjNo = floorNo;
    speed = player->speed;
    weight = player->speedScale;
    if (player->stateFlags & MG_PLAYER_SLOW) {
        step = speed * 0.6f * weight;
    } else {
        step = speed * weight;
    }
    if (fabs(player->slopeX) > 1.0) {
        MgFloorPushX += player->slopeX;
    }
    if (fabs(player->slopeZ) > 1.0) {
        MgFloorPushZ += player->slopeZ;
    }
    newX = x + sindf(rotY) * step + MgFloorPushX;
    newZ = z + cosdf(rotY) * step + MgFloorPushZ;
    maxY = shadowY = FLOOR_NONE;
    if (MgPlayerPlayerCollide(obj, newX, y, newZ) != 2) {
        MgPlayerPushFace(obj);
        speed = player->speed;
        weight = player->speedScale;
        if (player->stateFlags & MG_PLAYER_SLOW) {
            step = speed * 0.6f * weight;
        } else {
            step = speed * weight;
        }
        newX = x + sindf(rotY) * step;
        newZ = z + cosdf(rotY) * step;
        sphere.pos.x = newX + MgFloorPushX;
        sphere.pos.y = y;
        sphere.pos.z = newZ + MgFloorPushZ;
        sphere.radius = player->radius;
        MgPlayerWallCheck(obj, &sphere, 0.0f);
        MgPlayerPushFace(obj);
        sphere.pos.x = newX + MgFloorPushX;
        sphere.pos.y = y;
        sphere.pos.z = newZ + MgFloorPushZ;
        if (!(player->hitFlags[MgStageObjNo] & 1)) {
            floor = MgFloorObjs[MgStageObjNo]->data;
            if (floor->flags & MG_OBJ_SHAPE_ANY) {
                if (MgPlayerAreaCheck(&sphere.pos, floor) == 1) {
                    floorY = floor->topY;
                    if (floorY > maxY && floorY < y + 150.0f) {
                        maxY = floorY;
                        floorNo = MgStageObjNo;
                        if (maxY > shadowY && shadowY < y + 35.0f) {
                            shadowY = maxY;
                            faceNormal.x = 0.0f;
                            faceNormal.y = 1.0f;
                            faceNormal.z = 0.0f;
                            normal = &faceNormal;
                        }
                    }
                }
            } else {
                model = MgFloorObjs[MgStageObjNo]->model[0];
                verts = HmfModelData[model].hmf->srcVtx;
                Hu3DGridHitCheck(model, &MgHitList, MgFaceCallInsideCheck, &sphere.pos);
                face = Hu3DGridHitListNext(&MgHitList);
                while (face != NULL) {
                    floorY = HuFaceHeightGet(newX, y, newZ, verts, face);
                    if (floorY > maxY) {
                        maxY = floorY;
                        floorNo = MgStageObjNo;
                    }
                    if (floorY > shadowY && shadowY < y + 35.0f) {
                        shadowY = floorY;
                        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &faceNormal);
                        normal = &faceNormal;
                    }
                    face = Hu3DGridHitListNext(&MgHitList);
                }
                // Changes nothing, but the game does it.
                if (maxY == FLOOR_NONE) {
                    maxY = FLOOR_NONE;
                }
            }
        }
        floorY = MgFloorHeightGet(obj, newX + MgFloorPushX, y, newZ + MgFloorPushZ, &floorNormal);
        if (floorY > maxY && floorY < y + 35.0f) {
            floorNo = MgFloorNoCur;
            maxY = floorY;
        } else {
            if (floorY < y + 150.0f && floorY > y + 35.0f) {
                maxY = MG_HEIGHT_NONE;
            }
            player->floorNo = -1;
        }
        if (floorY > shadowY && floorY < y + 35.0f) {
            shadowY = floorY;
            normal = &floorNormal;
        }
        // Steps of up to 35 units are walked up and down, anything deeper starts a fall.
        if (maxY > y - 35.0f && maxY < y + 35.0f) {
            if (floorNo != -1) {
                player->floorNo = floorNo;
            }
            y = MgFloorHeightSelect(obj, maxY);
            if (player->hitFlags[floorNo] & 8) {
                MgPlayStatFinishSet();
            }
            player->velY = VEL_Y_GROUNDED;
        } else {
            MgPlayerMotionSet(obj, MG_MOTION_JUMP);
            player->velY = MgFallSpeedStart;
            player->floorNo = -1;
            MgPlayerSePlay2(player, MG_SE_FALL);
            return MG_HEIGHT_NONE;
        }
    } else {
        sphere.pos.x = newX + MgFloorPushX;
        sphere.pos.y = y;
        sphere.pos.z = newZ + MgFloorPushZ;
        sphere.radius = player->radius;
        MgPlayerWallCheck(obj, &sphere, 0.0f);
    }
    if (obj->model[1] != 0) {
        if (shadowY != FLOOR_NONE) {
            if (MgShadowType == 1) {
                shadowY += 2.0f;
            }
            Hu3DModelPosSet(obj->model[1], newX, shadowY, newZ);
            Hu3DShadowConform(obj->model[1], normal);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    if (player->floorNo >= 0) {
        ground = MgFloorObjs[player->floorNo]->data;
        player->slopeX = normal->x * ground->tiltScale;
        player->slopeY = normal->y;
        player->slopeZ = normal->z * ground->tiltScale;
        if (ground->flags & MG_OBJ_TILT) {
            MgPlayerTiltUpdate(obj, normal);
        }
    } else {
        player->slopeX = player->slopeY = player->slopeZ = 0.0f;
        player->tiltX = player->tiltZ = 0.0f;
        obj->rot.x = obj->rot.z = 0.0f;
    }
    return y;
}

// Keeps a player inside of a box.
void MgBoxCollide(omObjData *obj, HmfHitCircle *sphere) {
    MgObjWork *box;
    f32 minX;
    f32 minZ;
    f32 maxX;
    f32 maxZ;
    f32 half;
    s32 first;

    first = MgWallHitNum;
    box = obj->data;
    minX = box->minX + sphere->radius;
    minZ = box->minZ + sphere->radius;
    maxX = box->maxX - sphere->radius;
    maxZ = box->maxZ - sphere->radius;
    if (sphere->pos.x <= minX) {
        MgWallPos[MgWallHitNum].x = box->minX;
        MgWallPos[MgWallHitNum].y = sphere->pos.y;
        MgWallPos[MgWallHitNum].z = sphere->pos.z;
        MgWallHitNum++;
    }
    if (sphere->pos.x >= maxX) {
        MgWallPos[MgWallHitNum].x = box->maxX;
        MgWallPos[MgWallHitNum].y = sphere->pos.y;
        MgWallPos[MgWallHitNum].z = sphere->pos.z;
        MgWallHitNum++;
    }
    if (sphere->pos.z <= minZ) {
        MgWallPos[MgWallHitNum].x = sphere->pos.x;
        MgWallPos[MgWallHitNum].y = sphere->pos.y;
        MgWallPos[MgWallHitNum].z = box->minZ;
        MgWallHitNum++;
    }
    if (sphere->pos.z >= maxZ) {
        MgWallPos[MgWallHitNum].x = sphere->pos.x;
        MgWallPos[MgWallHitNum].y = sphere->pos.y;
        MgWallPos[MgWallHitNum].z = box->maxZ;
        MgWallHitNum++;
    }
    if (first == MgWallHitNum) {
        half = sphere->radius * 0.5f;
        if (sphere->pos.x <= minX - half) {
            MgWallPos[MgWallHitNum].x = box->minX;
            MgWallPos[MgWallHitNum].y = sphere->pos.y;
            MgWallPos[MgWallHitNum].z = sphere->pos.z;
            MgWallHitNum++;
        }
        if (sphere->pos.x >= maxX + half) {
            MgWallPos[MgWallHitNum].x = box->maxX;
            MgWallPos[MgWallHitNum].y = sphere->pos.y;
            MgWallPos[MgWallHitNum].z = sphere->pos.z;
            MgWallHitNum++;
        }
        if (sphere->pos.z <= minZ - half) {
            MgWallPos[MgWallHitNum].x = sphere->pos.x;
            MgWallPos[MgWallHitNum].y = sphere->pos.y;
            MgWallPos[MgWallHitNum].z = box->minZ;
            MgWallHitNum++;
        }
        if (sphere->pos.z >= maxZ + half) {
            MgWallPos[MgWallHitNum].x = sphere->pos.x;
            MgWallPos[MgWallHitNum].y = sphere->pos.y;
            MgWallPos[MgWallHitNum].z = box->maxZ;
            MgWallHitNum++;
        }
    }
    for (; first < MgWallHitNum; first++) {
        minX = MgWallPos[first].x - sphere->pos.x;
        minZ = MgWallPos[first].z - sphere->pos.z;
        MgPlayerPushAdd(-minX, -minZ, sphere->radius - kmc_sqrtf(minX * minX + minZ * minZ));
        if (obj->trans.x != 0.0f || obj->trans.y != 0.0f || obj->trans.z != 0.0f || obj->rot.x != 0.0f || obj->rot.y != 0.0f || obj->rot.z != 0.0f) {
            MgMtxMultVec(MgObjMtx, &MgWallPos[first]);
        }
    }
}

// Tests a sphere against the four corners of a box, seen from above. Returns 0 and records a wall hit if it touches one, 1 if not. The sides are not tested.
s32 MgBoxCornerCheck(HmfHitCircle *sphere, MgObjWork *work) {
    f32 dx;
    f32 dz;
    f32 dist;

    if (sphere->pos.x <= work->minX) {
        dx = work->minX - sphere->pos.x;
        if (sphere->pos.z <= work->minZ) {
            dz = work->minZ - sphere->pos.z;
            dist = kmc_sqrtf(dx * dx + dz * dz) - sphere->radius;
            if (dist < 0.0f) {
                MgWallPos[MgWallHitNum].x = work->minX;
                MgWallPos[MgWallHitNum].y = sphere->pos.y;
                MgWallPos[MgWallHitNum].z = work->minZ;
                MgWallHitNum++;
                return 0;
            }
        } else if (sphere->pos.z >= work->maxZ) {
            dz = work->maxZ - sphere->pos.z;
            dist = kmc_sqrtf(dx * dx + dz * dz) - sphere->radius;
            if (dist < 0.0f) {
                MgWallPos[MgWallHitNum].x = work->minX;
                MgWallPos[MgWallHitNum].y = sphere->pos.y;
                MgWallPos[MgWallHitNum].z = work->maxZ;
                MgWallHitNum++;
                return 0;
            }
        }
    } else if (sphere->pos.x >= work->maxX) {
        dx = work->maxX - sphere->pos.x;
        if (sphere->pos.z <= work->minZ) {
            dz = work->minZ - sphere->pos.z;
            dist = kmc_sqrtf(dx * dx + dz * dz) - sphere->radius;
            if (dist < 0.0f) {
                MgWallPos[MgWallHitNum].x = work->maxX;
                MgWallPos[MgWallHitNum].y = sphere->pos.y;
                MgWallPos[MgWallHitNum].z = work->minZ;
                MgWallHitNum++;
                return 0;
            }
        } else if (sphere->pos.z >= work->maxZ) {
            dz = work->maxZ - sphere->pos.z;
            dist = kmc_sqrtf(dx * dx + dz * dz) - sphere->radius;
            if (dist < 0.0f) {
                MgWallPos[MgWallHitNum].x = work->maxX;
                MgWallPos[MgWallHitNum].y = sphere->pos.y;
                MgWallPos[MgWallHitNum].z = work->maxZ;
                MgWallHitNum++;
                return 0;
            }
        }
    }
    return 1;
}

// Pushes a player out of a box's sides.
void MgBoxWallCollide(omObjData *obj, HmfHitCircle *sphere, f32 height) {
    s32 first = MgWallHitNum;
    MgObjWork *work = obj->data;
    f32 x = sphere->pos.x;
    f32 z = sphere->pos.z;
    f32 x1;
    f32 z1;
    f32 x2;
    f32 z2;
    f32 dist;

    if (sphere->pos.y < height + work->topY && sphere->pos.y > work->topY - work->height) {
        x1 = work->minX - sphere->radius;
        z1 = work->minZ - sphere->radius;
        x2 = work->maxX + sphere->radius;
        z2 = work->maxZ + sphere->radius;
        if (((x1 <= x) & (x < x2)) && ((z1 < z) & (z < z2))) {
            if (MgBoxCornerCheck(sphere, work) == 1) {
                if (x >= x1 && x <= work->minX) {
                if (work->minZ <= sphere->pos.z && sphere->pos.z <= work->maxZ) {
                    if (work->minX == sphere->pos.x) {
                        MgWallPos[MgWallHitNum].x = work->minX + 1.0f;
                    } else {
                        MgWallPos[MgWallHitNum].x = work->minX;
                    }
                    MgWallPos[MgWallHitNum].y = sphere->pos.y;
                    MgWallPos[MgWallHitNum].z = sphere->pos.z;
                    MgWallHitNum++;
                }
            } else if (x <= x2 && x >= work->maxX) {
                if (work->minZ <= sphere->pos.z && sphere->pos.z <= work->maxZ) {
                    if (work->maxX == sphere->pos.x) {
                        MgWallPos[MgWallHitNum].x = work->maxX - 1.0f;
                    } else {
                        MgWallPos[MgWallHitNum].x = work->maxX;
                    }
                    MgWallPos[MgWallHitNum].y = sphere->pos.y;
                    MgWallPos[MgWallHitNum].z = sphere->pos.z;
                    MgWallHitNum++;
                }
            } else if (z >= z1 && z <= work->minZ) {
                if (work->minX <= sphere->pos.x && sphere->pos.x <= work->maxX) {
                    MgWallPos[MgWallHitNum].x = sphere->pos.x;
                    MgWallPos[MgWallHitNum].y = sphere->pos.y;
                    if (work->minZ == sphere->pos.z) {
                        MgWallPos[MgWallHitNum].z = work->minZ + 1.0f;
                    } else {
                        MgWallPos[MgWallHitNum].z = work->minZ;
                    }
                    MgWallHitNum++;
                }
            } else if (z <= z2 && z >= work->maxZ) {
                if (work->minX <= sphere->pos.x && sphere->pos.x <= work->maxX) {
                    MgWallPos[MgWallHitNum].x = sphere->pos.x;
                    MgWallPos[MgWallHitNum].y = sphere->pos.y;
                    if (work->maxZ == sphere->pos.z) {
                        MgWallPos[MgWallHitNum].z = work->maxZ - 1.0f;
                    } else {
                        MgWallPos[MgWallHitNum].z = work->maxZ;
                    }
                    MgWallHitNum++;
                }
            }
            }
            for (; first < MgWallHitNum; first++) {
                x1 = MgWallPos[first].x - sphere->pos.x;
                z1 = MgWallPos[first].z - sphere->pos.z;
                dist = kmc_sqrtf(x1 * x1 + z1 * z1);
                MgPlayerPushAdd(x1, z1, dist - sphere->radius);
                if (obj->trans.x != 0.0f || obj->trans.y != 0.0f || obj->trans.z != 0.0f || obj->rot.x != 0.0f || obj->rot.y != 0.0f || obj->rot.z != 0.0f) {
                    MgMtxMultVec(MgObjMtx, &MgWallPos[first]);
                }
            }
        }
    }
}

// Bounces a player who runs or jumps against a wall. A speed other than 0 is given to the player in any case.
void MgPlayerBump(omObjData *obj, HmfHitCircle *sphere, f32 speed) {
    MgPlayerData *player;
    f32 step;
    f32 rate;
    f32 weight;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 x;
    f32 z;
    f32 limit;
    s32 i;

    if (MgWallHitNum == 0) {
        return;
    }
    player = obj->data;
    if (player->motionLockF == 0) {
        rate = player->speed;
        weight = player->speedScale;
        if (player->stateFlags & MG_PLAYER_SLOW) {
            step = rate * 0.6f * weight;
        } else {
            step = rate * weight;
        }
    } else {
        step = player->speed;
    }
    if (player->velY != VEL_Y_GROUNDED) {
        step *= player->airSpeedScale;
    }
    for (i = 0; i < MgWallHitNum; i++) {
        dx = MgWallPos[i].x - sphere->pos.x;
        dy = MgWallPos[i].y - sphere->pos.y;
        dz = MgWallPos[i].z - sphere->pos.z;
        kmc_sqrtf(dx * dx + dy * dy + dz * dz);
        x = sindf(player->angle) * step;
        x += MgFloorPushX;
        z = cosdf(player->angle) * step + MgFloorPushZ;
        if (MgDirDot(x, z, dx, dz) > 0.9f && player->velY != VEL_Y_GROUNDED && player->speed > MgSpeedRun) {
            limit = player->speed;
            if (player->stateFlags & MG_PLAYER_SLOW) {
                limit *= 0.6f;
            }
            limit *= player->airSpeedScale * player->speedScale * 0.98f;
            if (kmc_sqrtf(MgFloorPushX * MgFloorPushX + MgFloorPushZ * MgFloorPushZ) < limit) {
                if (player->stateFlags & MG_PLAYER_STUMBLE) {
                    player->speed = -MgSpeedMax;
                } else {
                    player->speed = -MgSpeedSlow;
                }
                MgPlayerMotionSet(obj, MG_MOTION_HIT_FRONT);
                MgPlayerSePlay2(player, MG_SE_BUMP);
                omVibrate(player->playerNo, 5, 0, 5);
                return;
            }
        }
        if (speed != 0.0f) {
            player->speed = speed;
            MgPlayerSePlay2(player, MG_SE_BUMP);
            omVibrate(player->playerNo, 2, 3, 10);
            return;
        }
    }
}

// Moves a player who is in the air. At a landing velY becomes VEL_Y_GROUNDED. Returns the height. prevY is not used.
f32 MgFloorFallCheck(omObjData *obj, f32 x, f32 y, f32 z, f32 prevY) {
    HmfHitCircle sphere;
    Vec faceNormal;
    Vec floorNormal;
    MgPlayerData *player = obj->data;
    MgObjWork *floor;
    s16 (*verts)[3];
    s16 *face;
    Vec *normal;
    f32 newX;
    f32 newZ;
    f32 shadowY;
    f32 maxY;
    f32 floorY;
    f32 speed;
    f32 slip;
    f32 weight;
    f32 step;
    s16 model;
    f32 scale;

    player->floorNo = player->hitObjNo = -1;
    speed = player->speed;
    slip = player->airSpeedScale;
    weight = player->speedScale;
    if (player->stateFlags & MG_PLAYER_SLOW) {
        step = speed * 0.6f * slip * weight;
    } else {
        step = speed * slip * weight;
    }
    newX = x + sindf(player->angle) * step + MgFloorPushX;
    newZ = z + cosdf(player->angle) * step + MgFloorPushZ;
    maxY = shadowY = FLOOR_NONE;
    if (MgPlayerPlayerCollide(obj, newX, y, newZ) != 2) {
        MgPlayerPushFace(obj);
        speed = player->speed;
        slip = player->airSpeedScale;
        weight = player->speedScale;
        if (player->stateFlags & MG_PLAYER_SLOW) {
            step = speed * 0.6f * slip * weight;
        } else {
            step = speed * slip * weight;
        }
        newX = x + sindf(player->angle) * step;
        newZ = z + cosdf(player->angle) * step;
        sphere.pos.x = newX;
        sphere.pos.y = y;
        sphere.pos.z = newZ;
        sphere.radius = player->radius;
        MgPlayerWallCheck(obj, &sphere, 0.0f);
        MgPlayerPushFace(obj);
        sphere.pos.x = newX + MgFloorPushX;
        sphere.pos.y = y;
        sphere.pos.z = newZ + MgFloorPushZ;
        if (!(player->hitFlags[MgStageObjNo] & 1)) {
            floor = MgFloorObjs[MgStageObjNo]->data;
            if (floor->flags & MG_OBJ_SHAPE_ANY) {
                if (MgPlayerAreaCheck(&sphere.pos, floor) == 1) {
                    floorY = floor->topY;
                    if (floorY > maxY && floorY < y + 150.0f) {
                        maxY = floorY;
                        MgFloorNoCur = MgStageObjNo;
                        if (maxY > shadowY && shadowY < y + 35.0f) {
                            shadowY = maxY;
                            faceNormal.x = 0.0f;
                            faceNormal.y = 1.0f;
                            faceNormal.z = 0.0f;
                            normal = &faceNormal;
                        }
                    }
                }
            } else {
                model = MgFloorObjs[MgStageObjNo]->model[0];
                verts = HmfModelData[model].hmf->srcVtx;
                Hu3DGridHitCheck(model, &MgHitList, MgFaceCallInsideCheck, &sphere.pos);
                face = Hu3DGridHitListNext(&MgHitList);
                while (face != NULL) {
                    floorY = HuFaceHeightGet(newX + MgFloorPushX, y, newZ + MgFloorPushZ, verts, face);
                    if (floorY > maxY && floorY < y + 150.0f) {
                        maxY = floorY;
                        MgFloorNoCur = MgStageObjNo;
                    }
                    if (floorY > shadowY && shadowY < y + 35.0f) {
                        shadowY = floorY;
                        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &faceNormal);
                        normal = &faceNormal;
                    }
                    face = Hu3DGridHitListNext(&MgHitList);
                }
                // Changes nothing, but the game does it.
                if (maxY == FLOOR_NONE) {
                    maxY = FLOOR_NONE;
                }
            }
        }
        floorY = MgFloorHeightGet(obj, newX + MgFloorPushX, y, newZ + MgFloorPushZ, &floorNormal);
        if (floorY > maxY && floorY < y + 150.0f) {
            maxY = floorY;
        } else {
            player->floorNo = -1;
        }
        if (floorY > shadowY && floorY < y + 150.0f) {
            shadowY = floorY;
            normal = &floorNormal;
        }
        if (maxY == FLOOR_NONE) {
            shadowY = FLOOR_NONE;
            player->airSpeedScale = mgAirSpeedScaleDef;
            if (player->velY < 0.0f) {
                player->velY = 0.0f;
            }
            player->floorNo = -1;
        } else if (maxY > y) {
            player->floorNo = MgFloorNoCur;
            y = MgFloorHeightSelect(obj, maxY);
            player->velY = VEL_Y_GROUNDED;
            player->stateFlags &= ~MG_PLAYER_STUMBLE;
            if (player->hitFlags[(s8)MgFloorNoCur] & 8) {
                MgPlayStatFinishSet();
            }
        } else {
            player->floorNo = -1;
        }
    } else {
        sphere.pos.x = newX + MgFloorPushX;
        sphere.pos.y = y;
        sphere.pos.z = newZ + MgFloorPushZ;
        sphere.radius = player->radius;
        MgPlayerWallCheck(obj, &sphere, 0.0f);
    }
    if (obj->model[1] != 0) {
        if (shadowY != FLOOR_NONE) {
            if (MgShadowType == 1) {
                shadowY += 2.0f;
            }
            Hu3DModelPosSet(obj->model[1], newX, shadowY, newZ);
            shadowY = y - shadowY;
            if (shadowY > 200.0f) {
                scale = 0.6f;
            } else {
                scale = 1.0 - fabs(shadowY) / 500.0;
            }
            Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
            Hu3DShadowConform(obj->model[1], normal);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    player->slopeX = player->slopeY = player->slopeZ = 0.0f;
    player->tiltX = player->tiltZ = 0.0f;
    obj->rot.x = obj->rot.z = 0.0f;
    return y;
}

// Runs the wall collision of a player with the stage and all other objects. Returns the number of the last object that was hit, or -1.
s8 MgPlayerWallCheck(omObjData *obj, HmfHitCircle *sphere, f32 speed) {
    MgPlayerData *player = obj->data;
    HmfHitCircle world;
    MgWallSphere local;
    omObjData *floorObj;
    MgObjWork *floor;
    s16 i;
    s16 count = 0;

    world.pos.x = sphere->pos.x;
    world.pos.y = player->height / 2.0f + sphere->pos.y;
    world.pos.z = sphere->pos.z;
    world.radius = sphere->radius;
    mgWallCode = -1;
    MgWallHitNum = 0;
    if (!(player->hitFlags[MgStageObjNo] & 1)) {
        floorObj = MgFloorObjs[MgStageObjNo];
        floor = floorObj->data;
        // As in MgItemWallCheck, the push along Z is added to the height.
        if (floor->flags & MG_OBJ_BOX) {
            world.pos.x += MgFloorPushX;
            world.pos.y += MgFloorPushZ;
            MgBoxCollide(floorObj, &world);
        } else if (floor->flags & MG_OBJ_BOX_WALL) {
            world.pos.x += MgFloorPushX;
            world.pos.y += MgFloorPushZ;
            MgBoxWallCollide(floorObj, &world, player->height / 2.0f);
        } else if (!(floor->flags & MG_OBJ_NO_WALL)) {
            Hu3DGridHitCheck(MgFloorObjs[MgStageObjNo]->model[0], &MgHitList, MgMeshWallCollide, &world.pos);
        }
        if (count != MgWallHitNum) {
            mgWallCode = floor->no;
        }
    }
    for (i = 0; i < MgFloorObjNum; i++) {
        floorObj = MgFloorObjs[i];
        floor = floorObj->data;
        if (i == MgStageObjNo || (floor->flags & MG_OBJ_NO_WALL) || (player->hitFlags[i] & 1)) {
            continue;
        }
        count = MgWallHitNum;
        local.local.pos.x = local.world.x = sphere->pos.x;
        local.local.pos.y = local.world.y = player->height / 2.0f + sphere->pos.y;
        local.local.pos.z = local.world.z = sphere->pos.z;
        local.local.radius = world.radius = sphere->radius;
        MgObjMtxInvGet(MgObjMtx, MgObjMtxInv, &local.local.pos, floorObj);
        if ((floor->flags & MG_OBJ_AREA) && !MgAreaCheckMargin(HmfModelData[floorObj->model[0]].hmf->objs, &local.local.pos, player->radius)) {
            continue;
        }
        if (floor->flags & MG_OBJ_BOX) {
            local.local.pos.x += MgFloorPushX;
            local.local.pos.y += MgFloorPushZ;
            MgBoxCollide(floorObj, &local.local);
        } else if (floor->flags & MG_OBJ_BOX_WALL) {
            local.local.pos.x += MgFloorPushX;
            local.local.pos.y += MgFloorPushZ;
            MgBoxWallCollide(floorObj, &local.local, player->height / 2.0f);
        } else {
            Hu3DGridHitCheck(MgFloorObjs[i]->model[0], &MgHitList, MgMeshWallCollideMtx, &local.local.pos);
        }
        if (count != MgWallHitNum) {
            mgWallCode = floor->no;
        }
    }
    world.pos.x = sphere->pos.x + MgFloorPushX;
    world.pos.y = player->height / 2.0f + sphere->pos.y;
    world.pos.z = sphere->pos.z + MgFloorPushZ;
    world.radius = sphere->radius;
    if (MgWallBumpCheck(mgWallCode) == 1) {
        MgPlayerBump(obj, &world, speed);
    }
    return mgWallCode;
}

// Highest floor under a point, over all floor objects but the stage. Floors 150 or more above the point do not count.
f32 MgFloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal) {
    MgPlayerData *player = obj->data;
    f32 maxY = FLOOR_NONE;
    f32 floorY;
    omObjData *floorObj;
    MgObjWork *floor;
    s16 (*verts)[3];
    s16 *face;
    HmfHitCircle pos;
    Vec vec;
    Vec dir;
    s16 i;
    s16 model;
    u8 moved;

    pos.radius = 10.0f;
    player->floorNo = -1;
    for (i = 0; i < MgFloorObjNum; i++) {
        floorObj = MgFloorObjs[i];
        floor = floorObj->data;
        if (i == MgStageObjNo || (player->hitFlags[i] & 1)) {
            continue;
        }
        pos.pos.x = x;
        pos.pos.y = y;
        pos.pos.z = z;
        MgObjMtxInvGet(MgObjMtx, MgObjMtxInv, &pos.pos, floorObj);
        if ((floor->flags & MG_OBJ_AREA) && !MgAreaCheck(HmfModelData[floorObj->model[0]].hmf->objs, &pos.pos)) {
            continue;
        }
        if (floor->flags & MG_OBJ_SHAPE_ANY) {
            if ((floor->flags & MG_OBJ_BOX_WALL) && !MgPlayerAreaCheck(&pos.pos, floor)) {
                continue;
            }
            floorY = floor->topY;
            if (!(floorObj->trans.x == 0.0f && floorObj->trans.y == 0.0f && floorObj->trans.z == 0.0f && floorObj->rot.x == 0.0f && floorObj->rot.y == 0.0f && floorObj->rot.z == 0.0f)) {
                pos.pos.y = floorY;
                MgMtxMultVecY(MgObjMtx, &pos.pos);
                if (pos.pos.y >= maxY && pos.pos.y < y + 150.0f) {
                    maxY = pos.pos.y;
                    player->floorNo = MgFloorNoCur = i;
                    if (normal != NULL) {
                        vec.x = 0.0f;
                        vec.y = 1.0f;
                        vec.z = 0.0f;
                        MgMtxRotVec(MgObjMtx, &vec);
                        normal->x = vec.x;
                        normal->y = vec.y;
                        normal->z = vec.z;
                        HuVecNormalizeCheck(normal);
                    }
                }
            } else if (floorY >= maxY && floorY < y + 150.0f) {
                maxY = floorY;
                MgFloorNoCur = i;
                player->floorNo = i;
                if (normal != NULL) {
                    normal->x = 0.0f;
                    normal->y = 1.0f;
                    normal->z = 0.0f;
                }
            }
        } else {
            model = floorObj->model[0];
            verts = HmfModelData[model].hmf->srcVtx;
            Hu3DGridHitCheck(model, &MgHitList, MgFaceCallInsideCheck, &pos.pos);
            face = Hu3DGridHitListNext(&MgHitList);
            while (face != NULL) {
                moved = FALSE;
                if (!(HmfModelData[model].posX == 0.0f && HmfModelData[model].posY == 0.0f && HmfModelData[model].posZ == 0.0f && HmfModelData[model].rotX == 0.0f && HmfModelData[model].rotY == 0.0f && HmfModelData[model].rotZ == 0.0f)) {
                    vec.x = x;
                    vec.y = y + 10.0f;
                    vec.z = z;
                    MgMtxMultVec(MgObjMtxInv, &vec);
                    dir.x = vec.x - pos.pos.x;
                    dir.y = vec.y - pos.pos.y;
                    dir.z = vec.z - pos.pos.z;
                    HuVecNormalizeCheck(&dir);
                    MgTriHeightGet(pos.pos.x, pos.pos.y, pos.pos.z, verts, face, &dir, &pos.pos);
                    MgMtxMultVecY(MgObjMtx, &pos.pos);
                    floorY = pos.pos.y;
                    moved = TRUE;
                } else {
                    floorY = HuFaceHeightGet(pos.pos.x, pos.pos.y, pos.pos.z, verts, face);
                }
                if (floorY >= maxY && floorY < y + 150.0f) {
                    maxY = floorY;
                    MgFloorNoCur = i;
                    player->floorNo = i;
                    if (normal != NULL) {
                        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], normal);
                        if (moved == TRUE) {
                            vec.x = normal->x;
                            vec.y = normal->y;
                            vec.z = normal->z;
                            MgMtxRotVec(MgObjMtx, &vec);
                            normal->x = vec.x;
                            normal->y = vec.y;
                            normal->z = vec.z;
                            HuVecNormalizeCheck(normal);
                        }
                    }
                }
                face = Hu3DGridHitListNext(&MgHitList);
            }
        }
    }
    return maxY;
}

// Tilts a fast-moving player to the floor normal.
void MgPlayerTiltUpdate(omObjData *obj, Vec *normal) {
    MgPlayerData *player = obj->data;
    f32 rotX;
    f32 rotZ;
    f32 curX;
    f32 curZ;

    if (player->speed > MgSpeedRun) {
        rotX = -(atan2df(normal->y, normal->z) - 90.0f);
        rotZ = atan2df(normal->y, normal->x) - 90.0f;
        curX = player->tiltX;
        curZ = player->tiltZ;
        if (curX < rotX) {
            player->tiltX = curX + 4.0f;
            if (player->tiltX > rotX) {
                player->tiltX = rotX;
            }
        } else if (curX > rotX) {
            player->tiltX -= 4.0f;
            if (player->tiltX < rotX) {
                player->tiltX = rotX;
            }
        }
        if (curZ < rotZ) {
            player->tiltZ += 4.0f;
            if (player->tiltZ > rotZ) {
                player->tiltZ = rotZ;
            }
        } else if (curZ > rotZ) {
            player->tiltZ -= 4.0f;
            if (player->tiltZ < rotZ) {
                player->tiltZ = rotZ;
            }
        }
    } else {
        if (fabs(player->tiltX) > 2.0) {
            obj->rot.x = player->tiltX = player->tiltX * 0.3;
        }
        if (fabs(player->tiltZ) > 2.0) {
            obj->rot.z = player->tiltZ = player->tiltZ * 0.3;
        }
    }
    obj->rot.x = player->tiltX;
    obj->rot.z = player->tiltZ;
}

// Remembers the position at the start of the frame.
void MgPlayerPosSave(Object* obj) {
    mgPlayerPosOld.x = obj->rot.x;
    mgPlayerPosOld.y = obj->rot.y;
    mgPlayerPosOld.z = obj->rot.z;
}

void MgPlayerHitDownUpdate(omObjData* obj);

// Called for each picture: reads the controller and moves the player, depending on the motion that plays.
void MgPlayerMain(omObjData *obj) {
    MgPlayerData *player = obj->data;
    s8 pad = player->padNo;
    f32 speed = 0.0f;
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    s16 stickX;
    s16 stickY;
    u16 model;
    u16 pressed;
    u16 held;
    s32 flags;
    s32 idle;
    f32 startVelY;
    f32 newY;
    f32 dustX;
    omObjData *floorObj;

    MgPlayerPosSave((Object *) obj);
    model = obj->model[0];
    startVelY = player->velY;
    MgFloorPushX = MgFloorPushZ = 0.0f;
    mgBlinkHoldCnt = 0;
    mgWallCode = player->wallNo = -1;
    if (mgPlayStat == 1 && pad >= 0 && !(player->stateFlags & MG_PLAYER_FLAT)) {
        stickX = ContStkX[pad];
        stickY = ContStkY[pad];
        if (stickX > 60) {
            stickX = 60;
        }
        if (stickY > 60) {
            stickY = 60;
        }
        if (stickX < -60) {
            stickX = -60;
        }
        if (stickY < -60) {
            stickY = -60;
        }
        MgStickClamp(&stickX, &stickY);
        if (!(player->stateFlags & MG_PLAYER_SLOW)) {
            pressed = ContBtnTrg[pad];
            held = ContBtn[pad];
        } else {
            pressed = held = 0;
        }
    } else {
        stickX = stickY = 0;
        pressed = held = 0;
    }
    flags = MgPlayerStateGet(obj);
    // The motion is over: stand still, or fall if the floor is gone.
    if (flags & MG_STATE_END) {
        idle = 1;
        if (player->velY == VEL_Y_GROUNDED) {
            if (MgFloorStandCheck(obj, player->angle, x, y, z) != MG_HEIGHT_NONE) {
                if (pressed & A_BUTTON) {
                    if (MgPlayerMotionSet(obj, MG_MOTION_JUMP) == 1) {
                        player->velY = -MgJumpSpeed;
                        MgPlayerSePlay2(player, MG_SE_JUMP);
                        idle = 0;
                    }
                }
            }
        } else {
            f32 velY = player->velY;

            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            newY = y + velY * velY * (player->velY >= 0.0f ? -35.0f : 35.0f);
            player->velY += MgGravity;
            if (MgPlayerMotionSet(obj, MG_MOTION_JUMP) == 1) {
                MgPlayerSePlay2(player, MG_SE_JUMP);
                idle = 0;
            }
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (player->velY == VEL_Y_GROUNDED) {
                floorObj = MgFloorObjs[player->floorNo];
                if (((MgObjWork *) floorObj->data)->type == 2) {
                    MgPlayerSink(obj, x, floorObj->trans.y, z);
                }
            }
        }
        if (idle == 1) {
            MgPlayerMotionSet(obj, MG_MOTION_IDLE);
        }
        player->actionTime = 0;
    } else if (flags & (MG_STATE_JUMP | MG_STATE_AIR_ATTACK | MG_STATE_HIPDROP)) {
        // In the air.
        f32 velY;
        f32 frame;

        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(model);
        }
        velY = player->velY;
        if (!(flags & (MG_STATE_AIR_ATTACK | MG_STATE_HIPDROP))) {
            if (frame > 5.0f && frame < 7.0f && !(held & A_BUTTON)) {
                if (!(player->stateFlags & MG_PLAYER_STUMBLE) && velY < 0.0f) {
                    // Letting go of A early makes the jump lower.
                    player->velY = -MgJumpSpeed * 0.2f;
                }
            }
            if (STICK_IS_TILTED(stickX, stickY)) {
                f32 angle;
                f32 length;

                MgFloorPushX = stickX / MgAirStickDiv * player->speedScale;
                MgFloorPushZ = -(f32) stickY / MgAirStickDiv * player->speedScale;
                length = kmc_sqrtf(MgFloorPushX * MgFloorPushX + MgFloorPushZ * MgFloorPushZ);
                angle = atan2df(MgFloorPushX, MgFloorPushZ) + player->cameraYaw;
                MgFloorPushX = sindf(angle) * length;
                MgFloorPushZ = cosdf(angle) * length;
                if (player->stateFlags & MG_PLAYER_STUMBLE) {
                    MgFloorPushX *= 0.2f;
                    MgFloorPushZ *= 0.2f;
                }
            }
            if (pressed & B_BUTTON) {
                if (player->stateFlags & MG_PLAYER_HOLD) {
                    if (MgPlayerMotionSet(obj, MG_MOTION_THROW) == 1) {
                        player->velY = -MgJumpSpeed * 0.4f;
                        MgPlayerGrabEnd(obj);
                        MgPlayerSePlay2(player, MG_SE_THROW);
                    }
                } else if (MgPlayerMotionSet(obj, MG_MOTION_AIR_ATTACK) == 1) {
                    player->velY = -MgJumpSpeed * 0.4f;
                    MgPlayerSePlay2(player, MG_SE_AIR_ATTACK);
                }
            }
            if (pressed & Z_TRIG) {
                if (!(player->stateFlags & MG_PLAYER_STUMBLE)) {
                    if (MgPlayerMotionSet(obj, MG_MOTION_HIPDROP) == 1) {
                        player->speed = MgSpeedStop;
                        player->velY = -MgJumpSpeed * 0.1f;
                        if (player->stateFlags & MG_PLAYER_HOLD) {
                            MgPlayerThrow(obj, MgSpeedSlow * 0.6f);
                        }
                        MgPlayerSePlay2(player, MG_SE_HIPDROP);
                    }
                }
            }
            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            newY = y + velY * velY * (player->velY >= 0.0f ? -35.0f : 35.0f);
            player->velY += MgGravity;
        } else {
            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            if (frame > 26.0f) {
                newY = y + velY * velY * (player->velY >= 0.0f ? -35.0f : 35.0f);
                player->velY += MgGravity * 2.0f;
            } else if (flags & MG_STATE_AIR_ATTACK) {
                newY = y + velY * velY * (player->velY >= 0.0f ? -35.0f : 35.0f);
                player->velY += MgGravity / 2.0f;
            } else {
                newY = y;
            }
            if (flags & MG_STATE_AIR_ATTACK) {
                MgPlayerPunchHitCheck(obj, x, newY, z);
            }
        }
        y = MgFloorFallCheck(obj, x, newY, z, y);
        if (player->velY == VEL_Y_GROUNDED) {
            floorObj = MgFloorObjs[player->floorNo];
            if (((MgObjWork *) floorObj->data)->type == 2) {
                MgPlayerSink(obj, x, floorObj->trans.y, z);
            } else if (flags & MG_STATE_HIPDROP) {
                if (!(player->stateFlags & MG_PLAYER_POUNDED) && player->blinkTime == 0) {
                    player->velY = -MgJumpSpeed * 0.6f;
                    MgPlayerEffectPlay(obj, 7, x, y, z, 0.0f, 0.0f);
                    MgPlayerEffectPlay(obj, 8, x, y, z, 0.0f, 0.0f);
                    player->stateFlags |= MG_PLAYER_POUNDED;
                    MgPlayerSePlay2(player, MG_SE_HIPDROP_LAND);
                    omVibrate(player->playerNo, 10, 0, 10);
                } else {
                    MgPlayerMotionSet(obj, MG_MOTION_HIPDROP_END);
                    MgPlayerEffectPlay(obj, 8, x, y, z, 0.0f, 0.0f);
                    player->stateFlags &= ~MG_PLAYER_POUNDED;
                }
            } else if (STICK_IS_RELEASED(stickX, stickY)) {
                player->speed = MgSpeedStop;
                MgPlayerMotionSet(obj, MG_MOTION_LAND);
                MgPlayerSePlay2(player, MG_SE_LAND);
                MgStickSmoothReset(obj);
            } else {
                MgPlayerMotionSet(obj, MG_MOTION_WALK);
                player->speed = MgSpeedRun;
                MgPlayerSePlay2(player, MG_SE_RUN);
            }
        }
        player->actionTime = 0;
    } else if (flags & (MG_STATE_8 | MG_STATE_10 | MG_STATE_HURT_FRONT | MG_STATE_HURT_BACK | MG_STATE_RECOVER | MG_STATE_LAND)) {
        // Hit, getting up or landing: slides to a stop.
        f32 velY;

        if (flags & MG_STATE_LAND) {
            if (pressed & A_BUTTON) {
                if (MgPlayerMotionSet(obj, MG_MOTION_JUMP) == 1) {
                    player->velY = -MgJumpSpeed;
                    MgPlayerSePlay2(player, MG_SE_JUMP);
                }
            }
        } else if (player->speed == MgSpeedStop) {
            if (flags & MG_STATE_HURT_FRONT) {
                MgPlayerMotionSet(obj, MG_MOTION_GETUP_FRONT);
            } else if (flags & MG_STATE_10) {
                MgPlayerMotionSet(obj, MG_MOTION_HIPDROP_END);
            } else if (flags & MG_STATE_HURT_BACK) {
                MgPlayerMotionSet(obj, MG_MOTION_GETUP_BACK);
            } else if (flags & MG_STATE_8) {
                MgPlayerMotionSet(obj, MG_MOTION_RECOVER);
            } else {
                MgPlayerMotionSet(obj, MG_MOTION_IDLE);
            }
        } else {
            if (player->speed < MgSpeedStop) {
                player->speed += MgFriction * 2.0f;
                if (player->speed >= MgSpeedStop) {
                    player->speed = MgSpeedStop;
                }
            } else if (player->speed >= MgSpeedStop) {
                player->speed += -MgFriction * 2.0f;
                if (player->speed <= MgSpeedStop) {
                    player->speed = MgSpeedStop;
                }
            }
        }
        velY = player->velY;
        if (velY == VEL_Y_GROUNDED) {
            if (flags & MG_STATE_10) {
                if (player->speed > MgSpeedMax) {
                    player->angle += -(f32) stickX / MgTurnDiv;
                } else {
                    f32 turnSpeed = player->speed <= MgSpeedSlow ? MgSpeedSlow : player->speed;

                    player->angle += -(stickX / MgTurnDiv) * (turnSpeed / MgSpeedMax);
                }
            }
            newY = MgFloorStandCheck(obj, player->angle, x, y, z);
            if (newY != MG_HEIGHT_NONE) {
                y = newY;
            }
        } else {
            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            newY = y + velY * velY * (player->velY >= 0.0f ? -35.0f : 35.0f);
            player->velY += MgGravity;
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (player->velY == VEL_Y_GROUNDED) {
                floorObj = MgFloorObjs[player->floorNo];
                if (((MgObjWork *) floorObj->data)->type == 2) {
                    MgPlayerSink(obj, x, floorObj->trans.y, z);
                } else if (flags & MG_STATE_10) {
                    MgPlayerMotionSet(obj, MG_MOTION_HIPDROP_END);
                } else if (flags & MG_STATE_8) {
                    MgPlayerMotionSet(obj, MG_MOTION_RECOVER);
                } else if (!(flags & (MG_STATE_HURT_FRONT | MG_STATE_HURT_BACK))) {
                    MgPlayerMotionSet(obj, MG_MOTION_IDLE);
                }
            }
        }
        player->actionTime = 0;
    } else if (flags & (MG_STATE_BRAKE | MG_STATE_TURN)) {
        // Braking and turning round.
        f32 rate;
        f32 frame;

        MgStickSmooth(obj, stickX, stickY);
        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(model);
        }
        if (flags & MG_STATE_TURN) {
            player->angle += 25.0f;
            if (frame >= 14.0f) {
                MgPlayerMotionSet(obj, MG_MOTION_WALK);
                player->speed = MgSpeedRun;
                MgPlayerSePlay2(player, MG_SE_RUN);
                player->stateFlags &= ~MG_PLAYER_TURN;
            }
        } else if (frame >= 10.0f) {
            if (STICK_IS_TILTED(stickX, stickY)) {
                if (MgDirDot(stickX, -stickY, sindf(player->angle), cosdf(player->angle)) < 0.0f) {
                    MgPlayerMotionSet(obj, MG_MOTION_TURN);
                }
            }
            if (frame >= 15.0f) {
                if (STICK_IS_TILTED(stickX, stickY)) {
                    MgPlayerMotionSet(obj, MG_MOTION_RUN);
                    player->speed = MgSpeedRun;
                    MgPlayerSePlay2(player, MG_SE_RUN);
                } else {
                    MgPlayerMotionSet(obj, MG_MOTION_IDLE);
                }
            }
        }
        if (player->floorNo >= 0) {
            rate = ((MgObjWork *) MgFloorObjs[player->floorNo]->data)->slowdown;
        } else {
            rate = MgFriction;
        }
        rate *= 2.0f;
        if (player->speed < MgSpeedStop) {
                player->speed += rate;
                if (player->speed >= MgSpeedStop) {
                    player->speed = MgSpeedStop;
                }
            } else if (player->speed >= MgSpeedStop) {
                player->speed -= rate;
                if (player->speed <= MgSpeedStop) {
                    player->speed = MgSpeedStop;
                }
            }
        newY = MgFloorStandCheck(obj, player->angle, x, y, z);
        if (newY != MG_HEIGHT_NONE) {
            y = newY;
            if (pressed & A_BUTTON) {
                if (MgPlayerMotionSet(obj, MG_MOTION_JUMP) == 1) {
                    player->velY = -MgJumpSpeed;
                    player->stateFlags &= ~MG_PLAYER_POUNDED;
                    MgPlayerSePlay2(player, MG_SE_JUMP);
                }
            } else if (pressed & B_BUTTON) {
                if (player->stateFlags & MG_PLAYER_HOLD) {
                    if (MgPlayerMotionSet(obj, MG_MOTION_THROW) == 1) {
                        MgPlayerGrabEnd(obj);
                        MgPlayerSePlay2(player, MG_SE_THROW);
                    }
                } else if (MgPlayerMotionSet(obj, MG_MOTION_PUNCH) == 1) {
                    MgPlayerSePlay2(player, MG_SE_PUNCH);
                }
                MgStickSmoothReset(obj);
            }
        }
        player->actionTime = 0;
    } else if (flags & (MG_STATE_PUNCH | MG_STATE_THROW)) {
        // Punching or throwing, on the ground or in the air.
        if (flags & MG_STATE_THROW) {
            MgPlayerHitDownUpdate(obj);
        } else {
            MgPlayerPunchHitCheck(obj, x, y, z);
        }
        if (player->velY == VEL_Y_GROUNDED) {
            if (player->speed < MgSpeedStop) {
                player->speed += MgFriction * 2.0f;
                if (player->speed > MgSpeedStop) {
                    player->speed = MgSpeedStop;
                }
            } else if (player->speed > MgSpeedStop) {
                player->speed += -MgFriction * 2.0f;
                if (player->speed < MgSpeedStop) {
                    player->speed = MgSpeedStop;
                }
            }
            newY = MgFloorStandCheck(obj, player->angle, x, y, z);
            if (newY != MG_HEIGHT_NONE) {
                y = newY;
            }
        } else {
            f32 frame;
            f32 velY = player->velY;

            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(model);
        }
            newY = y + velY * velY * (player->velY >= 0.0f ? -35.0f : 35.0f);
            if (frame > 30.0f) {
                player->velY += MgGravity * 2.0f;
            } else {
                player->velY += MgGravity / 2.0f;
            }
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (player->velY == VEL_Y_GROUNDED) {
                floorObj = MgFloorObjs[player->floorNo];
                if (((MgObjWork *) floorObj->data)->type == 2) {
                    MgPlayerSink(obj, x, floorObj->trans.y, z);
                } else if (STICK_IS_RELEASED(stickX, stickY)) {
                    player->speed = MgSpeedStop;
                    MgPlayerMotionSet(obj, MG_MOTION_LAND);
                    MgPlayerSePlay2(player, MG_SE_LAND);
                } else {
                    MgPlayerMotionSet(obj, MG_MOTION_WALK);
                    player->speed = MgSpeedWalk;
                    MgPlayerSePlay2(player, MG_SE_RUN);
                }
            }
        }
        player->actionTime = 0;
    } else if (flags & (MG_STATE_IDLE | MG_STATE_MOVE)) {
        // Standing, walking and running.
        s32 stick;
        s16 moveX;
        s16 moveY;

        stick = MgStickSmooth(obj, stickX, stickY);
        moveX = stick >> 16;
        moveY = stick;
        speed = kmc_sqrtf(moveX * moveX + moveY * moveY) / MgStickSpeedDiv;
        player->speed += speed / MgAccelDiv;
        if (player->floorNo > 0) {
            MgObjWork *floor = MgFloorObjs[player->floorNo]->data;

            if (stickX | stickY) {
                player->speed -= floor->slowdown;
            } else {
                player->speed += -floor->slowdown * 3.0f;
            }
        } else if (stickX | stickY) {
            player->speed -= MgFriction;
        } else {
            player->speed += -MgFriction * 3.0f;
        }
        speed = MgPlayerSpeedStepGet(speed);
        if (player->speed > speed) {
            player->speed = speed;
        }
        if (player->speed < MgSpeedStop) {
            player->speed = MgSpeedStop;
        }
        if (STICK_IS_TILTED(moveX, moveY)) {
            player->angle = atan2df(moveX, -moveY) + player->cameraYaw;
        }
        newY = MgFloorStandCheck(obj, player->angle, x, y, z);
        if (newY != MG_HEIGHT_NONE) {
            y = newY;
            if (!(MgPlayerStateGet(obj) & (MG_STATE_HURT_FRONT | MG_STATE_HURT_BACK))) {
                if (pressed & A_BUTTON) {
                if (MgPlayerMotionSet(obj, MG_MOTION_JUMP) == 1) {
                    player->velY = -MgJumpSpeed;
                    player->stateFlags &= ~MG_PLAYER_POUNDED;
                    MgPlayerSePlay2(player, MG_SE_JUMP);
                }
                } else if (pressed & B_BUTTON) {
                if (player->stateFlags & MG_PLAYER_HOLD) {
                    if (MgPlayerMotionSet(obj, MG_MOTION_THROW) == 1) {
                        MgPlayerGrabEnd(obj);
                        MgPlayerSePlay2(player, MG_SE_THROW);
                    }
                } else if (MgPlayerMotionSet(obj, MG_MOTION_PUNCH) == 1) {
                    MgPlayerSePlay2(player, MG_SE_PUNCH);
                }
                } else {
                    f32 dx = stickX - moveX;
                    f32 dz = stickY - moveY;

                    // The stick was pulled round, or let go, at full speed: brake.
                    if (kmc_sqrtf(dx * dx + dz * dz) > 65.0f) {
                        if (fabs(player->speed) >= MgSpeedRun) {
                            if (MgPlayerMotionSet(obj, MG_MOTION_BRAKE) == 1) {
                                player->stateFlags |= MG_PLAYER_TURN;
                            } else {
                                MgPlayerMotionSet(obj, MG_MOTION_BRAKE);
                            }
                            player->speed = MgSpeedWalk;
                            MgPlayerSePlay2(player, MG_SE_BRAKE);
                            dustX = x + sindf(player->angle) * 70.0f;
                            MgPlayerEffectPlay(obj, 4, dustX, y, z + cosdf(player->angle) * 70.0f, 0.0f, player->angle + 180.0f);
                        }
                    } else if (kmc_sqrtf(moveX * moveX + moveY * moveY) > 43.0f && STICK_IS_RELEASED(stickX, stickY)) {
                        if (fabs(player->speed) >= MgSpeedRun) {
                            MgPlayerMotionSet(obj, MG_MOTION_BRAKE);
                            player->speed = MgSpeedWalk;
                            MgPlayerSePlay2(player, MG_SE_BRAKE);
                            dustX = x + sindf(player->angle) * 70.0f;
                            MgPlayerEffectPlay(obj, 4, dustX, y, z + cosdf(player->angle) * 70.0f, 0.0f, player->angle + 180.0f);
                        }
                    } else if (player->speed == MgSpeedStop) {
                        player->actionTime = 0;
                        MgPlayerMotionSet(obj, MG_MOTION_IDLE);
                        if (player->soundState > 0) {
                            HuAudFXStop(player->soundNo);
                            player->soundState = -1;
                        }
                    } else if (speed > MgSpeedRun) {
                        s32 motion = 2;
                        // Lean into a curve that lasts for more than 12 frames.
                        s16 turn = MgStickRotateGet(player->playerNo, 12, stickX, stickY);

                        if (turn > 0) {
                            player->actionTime++;
                            if (player->actionTime >= 0) {
                                if (player->actionTime > 12) {
                                    player->actionTime = 12;
                                    motion = 4;
                                }
                            }
                        } else if (turn < 0) {
                            player->actionTime--;
                            if (player->actionTime < 0) {
                                if (player->actionTime < -12) {
                                    player->actionTime = -12;
                                    motion = 3;
                                }
                            }
                        } else {
                            player->actionTime = 0;
                        }
                        if (MgPlayerMotionSet(obj, motion) == 1) {
                                MgPlayerSePlay(player, MG_SE_RUN);
                            } else {
                                f32 frame = Hu3DMotionShiftTimeGet(model);

                                if (frame == -1.0f) {
                                    frame = Hu3DMotionTimeGet(model);
                                }
                                if (frame == 0.0f) {
                                    MgPlayerSePlay(player, MG_SE_RUN);
                                }
                            }
                        if (player->runTime < 60) {
                            dustX = x - sindf(player->angle) * 20.0f;
                                MgPlayerEffectPlay(obj, 3, dustX, y, z - cosdf(player->angle) * 20.0f, 0.0f, player->angle);
                        }
                        player->runTime++;
                        if (player->runTime > 200) {
                            player->runTime = 200;
                        }
                        if (player->slopeX > MgSpeedWalk || player->slopeZ > MgSpeedWalk) {
                            dustX = x - sindf(player->angle) * 20.0f;
                                MgPlayerEffectPlay(obj, 3, dustX, y, z - cosdf(player->angle) * 20.0f, 0.0f, player->angle);
                        }
                    } else {
                        player->actionTime = 0;
                        if (MgPlayerMotionSet(obj, MG_MOTION_WALK) == 1) {
                                MgPlayerSePlay(player, MG_SE_WALK);
                            } else {
                                f32 frame = Hu3DMotionShiftTimeGet(model);

                                if (frame == -1.0f) {
                                    frame = Hu3DMotionTimeGet(model);
                                }
                                if (frame == 0.0f) {
                                    MgPlayerSePlay(player, MG_SE_WALK);
                                }
                            }
                        player->runTime = 0;
                    }
                }
            }
        }
    } else if (flags & MG_STATE_SINK) {
        // Goes down to 75 units below the surface.
        omObjData *floorObj = MgFloorObjs[player->floorNo];

        y -= 20.0f;
        if (y < floorObj->trans.y - 75.0f) {
            y = floorObj->trans.y - 75.0f;
        }
        if (player->speed > MgSpeedStop) {
            player->speed -= MgFriction;
            if (player->speed <= MgSpeedStop) {
                player->speed = MgSpeedStop;
            }
        } else if (player->speed < MgSpeedStop) {
            player->speed += MgFriction;
            if (player->speed >= MgSpeedStop) {
                player->speed = MgSpeedStop;
            }
        }
        if (obj->model[2] != 0) {
            Hu3DModelPosSet(obj->model[2], x, floorObj->trans.y - 64.0f, z);
            Hu3DModelScaleSet(obj->model[2], 6.0f, 6.0f, 6.0f);
        }
    }
    speed = player->speed;
    if (player->stateFlags & MG_PLAYER_SLOW) {
        speed *= 0.6f;
    }
    if (startVelY != VEL_Y_GROUNDED) {
        speed *= player->airSpeedScale * player->speedScale;
    } else {
        speed *= player->speedScale;
    }
    x += sindf(player->angle) * speed + MgFloorPushX;
    z += cosdf(player->angle) * speed + MgFloorPushZ;
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, player->angle, 0.0f);
    MgObjTransSet(obj, x, y, z);
    MgPlayerMotionUpdate(obj);
    MgPlayerSquashUpdate(obj);
}

// Adds a push along (x, z) to this frame's movement.
void MgPlayerPushAdd(f32 dx, f32 dz, f32 dist) {
    Vec dir;

    dir.x = dx;
    dir.y = 0.0f;
    dir.z = dz;
    HuVecNormalizeCheck(&dir);
    MgFloorPushX += dist * dir.x;
    MgFloorPushZ += dist * dir.z;
}

// Rounds a speed up to one of the fixed walk speeds.
f32 MgPlayerSpeedStepGet(f32 speed) {
    if (speed < MgSpeedSlow)
        return MgSpeedSlow;

    if (!(speed < MgSpeedWalk)) {
        if (!(speed < MgSpeedRun)) {
            return speed;
        } else {
            return MgSpeedRun;
        }
    } else {
        return MgSpeedWalk;
    }
}

// The player landed on a floor of type 2, probably water: starts the sinking motion, restarts the sprite of the splash and stops the movement.
void MgPlayerSink(omObjData* obj, f32 x, f32 y, f32 z) {
    s32 sprite;
    MgPlayerData *player;

    player = obj->data;
    MgPlayerMotionSet(obj, MG_MOTION_SINK);
    sprite = player->spriteNos[2];
    HmfSprRestart(sprite);
    HmfSprAttrChange(sprite, 4, 4);
    Hu3DModelPosSet(obj->model[2], x, y, z);
    player->speed = MgSpeedStop;
    MgPlayStatFinishSet();
}

// Throws what the player holds at frames 28 to 29 of the throwing motion.
void MgPlayerHitDownUpdate(omObjData* obj) {
    MgPlayerData *player = obj->data;
    f32 frame = Hu3DMotionShiftTimeGet(obj->model[0]);
    s32 started, notOver;

    if (frame == -1.0f) {
        frame = Hu3DMotionTimeGet(obj->model[0]);
    }
    
    started = !(frame >= 28.0f) ? 0 : 1;
    notOver = !(frame <= 29.0f) ? 0 : 1;
    
    if (started & notOver) {
        MgPlayerThrow(obj, (player->speed + MgSpeedWalk) * player->throwScale);
    }
}

// Punch hit check, frames 16 to 20 of the motion: a point ahead of the player hits other players, takes items and bounces off walls.
void MgPlayerPunchHitCheck(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *player = obj->data;
    f32 frame = Hu3DMotionShiftTimeGet(obj->model[0]);
    omObjData *other;
    MgPlayerData *otherPlayer;
    MgItemWork *itemWork;
    HmfHitCircle sphere;
    f32 rotY;
    f32 hitX;
    f32 hitY;
    f32 hitZ;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 dot;
    f32 angle;
    u16 i;

    if (frame == -1.0f) {
        frame = Hu3DMotionTimeGet(obj->model[0]);
    }
    if ((frame < 16.0f) | (frame > 20.0f)) {
        return;
    }
    if (player->blinkTime != 0) {
        mgBlinkHoldCnt++;
        return;
    }
    dist = player->punchReach + player->radius;
    rotY = player->angle;
    hitX = x + sindf(rotY) * dist;
    hitY = y;
    hitZ = z + cosdf(rotY) * dist;
    player->punchF = 1;
    for (i = 0; i < MgPlayerNum; i++) {
        other = MgPlayerObjs[i];
        otherPlayer = other->data;
        if (otherPlayer->actionFlags & (MG_STATE_HURT_FRONT | MG_STATE_HURT_BACK | MG_STATE_RECOVER)) {
            continue;
        }
        if (otherPlayer->stateFlags & MG_PLAYER_SQUASH_ANY) {
            continue;
        }
        if (otherPlayer->blinkTime != 0) {
            continue;
        }
        if (player == otherPlayer) {
            continue;
        }
        dx = other->trans.x - hitX;
        dy = other->trans.y - hitY;
        dz = other->trans.z - hitZ;
        if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < otherPlayer->radius + 30.0f) {
            if (!(otherPlayer->stateFlags & MG_PLAYER_STEADY)) {
                dot = sindf(otherPlayer->angle);
                dot = MgDirDot(dot, cosdf(otherPlayer->angle), dx, dz);
                if (otherPlayer->stateFlags & MG_PLAYER_HOLD) {
                    MgPlayerThrow(other, MgSpeedWalk);
                }
                if (dot < 0.0f) {
                    MgPlayerMotionSet(other, MG_MOTION_HIT_FRONT);
                    if (otherPlayer->velY == VEL_Y_GROUNDED) {
                        otherPlayer->speed = -MgSpeedMax;
                    } else {
                        otherPlayer->speed = -MgSpeedMax;
                        otherPlayer->velY = -MgJumpSpeed * 0.6f;
                    }
                    otherPlayer->angle = HuAngleWrap(player->angle + 180.0f);
                } else {
                    MgPlayerMotionSet(other, MG_MOTION_HIT_BACK);
                    if (otherPlayer->velY == VEL_Y_GROUNDED) {
                        otherPlayer->speed = MgSpeedMax;
                    } else {
                        otherPlayer->speed = MgSpeedMax;
                        otherPlayer->velY = -MgJumpSpeed * 0.6f;
                    }
                    otherPlayer->angle = player->angle;
                }
                MgPlayerEffectPlay(obj, 6, other->trans.x, other->trans.y, other->trans.z, 0.0f, atan2df(dx, dz) + 180.0f);
                MgPlayerSePlay2(player, MG_SE_HIT);
                omVibrate(player->playerNo, 2, 3, 10);
                omVibrate(otherPlayer->playerNo, 2, 2, 20);
            }
            player->hitObjNo = i;
            otherPlayer->hitPlayerNo = player->playerNo;
        }
    }
    if (!(player->stateFlags & (MG_PLAYER_FLAT | MG_PLAYER_SQUASHED | MG_PLAYER_FLAT_END | MG_PLAYER_HOLD))) {
        for (i = 0; i < MgObjNum; i++) {
            other = MgObjs[i];
            itemWork = other->data;
            if (!(itemWork->flags & MG_ITEM_CARRY)) {
                continue;
            }
            if (itemWork->flags & MG_ITEM_HELD) {
                continue;
            }
            if (player->blinkTime != 0) {
                mgBlinkHoldCnt++;
                continue;
            }
            dx = other->trans.x - hitX;
            dy = other->trans.y - hitY;
            dz = other->trans.z - hitZ;
            dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (itemWork->radius + player->radius);
            if (dist < 0.0f) {
                if (player->hitFunc != NULL && player->hitFunc(obj, other) == 1) {
                    continue;
                }
                MgPlayerGrab(obj, other);
            }
        }
    }
    sphere.pos.x = sindf(rotY) * player->radius + obj->trans.x;
    sphere.pos.y = hitY;
    sphere.pos.z = cosdf(rotY) * player->radius + obj->trans.z;
    sphere.radius = player->punchReach;
    player->wallNo = MgPlayerWallCheck(obj, &sphere, -MgSpeedMax);
    if (MgWallHitNum != 0 && MgWallBumpCheck(mgWallCode) == 1) {
        angle = atan2df(MgWallPos[0].x - obj->trans.x, MgWallPos[0].z - obj->trans.z);
        MgPlayerEffectPlay(obj, 6, hitX, hitY, hitZ, 0.0f, angle + 180.0f);
    }
    MgWallHitNum = 0;
    MgFloorPushX = MgFloorPushZ = 0.0f;
}

// Debug camera and physics value controls.
void MgDebugCamera(omObjData *obj, s32 playerNo) {
    MgPlayerData *player;
    s32 i;

    if (playerNo != 0) {
        return;
    }
    if (ContBtn[playerNo] & R_TRIG) {
        CZoom -= 20.0f;
    }
    if (ContBtn[playerNo] & L_TRIG) {
        CZoom += 20.0f;
    }
    if (ContBtn[playerNo] & U_CBUTTONS) {
        CRot.x += 0.3f;
    }
    if (ContBtn[playerNo] & D_CBUTTONS) {
        CRot.x -= 0.3f;
    }
    if (ContBtn[playerNo] & R_CBUTTONS) {
        CRot.y += 1.0f;
    }
    if (ContBtn[playerNo] & L_CBUTTONS) {
        CRot.y -= 1.0f;
    }
    if (ContBtnTrg[playerNo] & U_JPAD) {
        MgDebugMenuNo--;
    } else if (ContBtnTrg[playerNo] & D_JPAD) {
        MgDebugMenuNo++;
    }
    if (MgDebugMenuNo < 0) {
        MgDebugMenuNo = 0;
    }
    if (MgDebugMenuNo > 0) {
        MgDebugMenuNo = 0;
    }
    switch (MgDebugMenuNo) {
        case 0:
            if (ContBtnTrg[playerNo] & (L_JPAD | R_JPAD)) {
                if (MgDebugToggleF) {
                    MgDebugToggleF = 0;
                } else {
                    MgDebugToggleF = 1;
                }
            }
            break;
        case 2:
            if (ContBtn[playerNo] & R_JPAD) {
                MgAccelDiv += 0.1f;
            }
            if (ContBtn[playerNo] & L_JPAD) {
                MgAccelDiv -= 0.1f;
            }
            if (MgAccelDiv > 50.0f) {
                MgAccelDiv = 50.0f;
            }
            if (MgAccelDiv < 1.0f) {
                MgAccelDiv = 1.0f;
            }
            break;
        case 3:
            if (ContBtn[playerNo] & R_JPAD) {
                MgFriction += 0.001f;
            }
            if (ContBtn[playerNo] & L_JPAD) {
                MgFriction -= 0.001f;
            }
            if (MgFriction > 0.999f) {
                MgFriction = 0.999f;
            }
            if (MgFriction < 0.001f) {
                MgFriction = 0.001f;
            }
            break;
        case 4:
            if (ContBtn[playerNo] & R_JPAD) {
                MgJumpSpeed += 0.01f;
            }
            if (ContBtn[playerNo] & L_JPAD) {
                MgJumpSpeed -= 0.01f;
            }
            if (MgJumpSpeed > 2.0f) {
                MgJumpSpeed = 2.0f;
            }
            if (MgJumpSpeed < 0.7f) {
                MgJumpSpeed = 0.7f;
            }
            break;
        case 5:
            if (ContBtn[playerNo] & R_JPAD) {
                MgGravity += 0.001f;
            }
            if (ContBtn[playerNo] & L_JPAD) {
                MgGravity -= 0.001f;
            }
            if (MgGravity > 0.2f) {
                MgGravity = 0.2f;
            }
            if (MgGravity < 0.01f) {
                MgGravity = 0.01f;
            }
            break;
        case 6:
            if (ContBtn[playerNo] & R_JPAD) {
                MgAirStickDiv += 0.1f;
            }
            if (ContBtn[playerNo] & L_JPAD) {
                MgAirStickDiv -= 0.1f;
            }
            if (MgAirStickDiv > 30.0f) {
                MgAirStickDiv = 30.0f;
            }
            if (MgAirStickDiv < 0.0f) {
                MgAirStickDiv = 0.0f;
            }
            break;
        case 7:
            if (ContBtn[playerNo] & R_JPAD) {
                MgTurnDiv += 0.1f;
            }
            if (ContBtn[playerNo] & L_JPAD) {
                MgTurnDiv -= 0.1f;
            }
            if (MgTurnDiv > 100.0f) {
                MgTurnDiv = 100.0f;
            }
            if (MgTurnDiv < 20.0f) {
                MgTurnDiv = 20.0f;
            }
            break;
        case 8:
            if (ContBtn[playerNo] & R_JPAD) {
                MgSpeedMax += 0.1f;
            }
            if (ContBtn[playerNo] & L_JPAD) {
                MgSpeedMax -= 0.1f;
            }
            if (MgSpeedMax > 30.0f) {
                MgSpeedMax = 30.0f;
            }
            if (MgSpeedMax < 10.0f) {
                MgSpeedMax = 10.0f;
            }
            MgSpeedSlow = MgSpeedMax / 4.0f;
            MgSpeedWalk = MgSpeedMax / 2.0f;
            MgSpeedRun = MgSpeedSlow * 3.0f;
            MgStickSpeedDiv = 60.0f / MgSpeedMax;
            break;
        case 9:
            if (ContBtn[playerNo] & R_JPAD) {
                MgDebugRadius += 0.1f;
            }
            if (ContBtn[playerNo] & L_JPAD) {
                MgDebugRadius -= 0.1f;
            }
            if (MgDebugRadius > 100.0f) {
                MgDebugRadius = 100.0f;
            }
            if (MgDebugRadius < 40.0f) {
                MgDebugRadius = 40.0f;
            }
            for (i = 0; i < MgPlayerNum; i++) {
                player = MgPlayerObjs[i]->data;
                player->radius = MgDebugRadius;
            }
            break;
        case 10:
            if (ContBtn[playerNo] & R_JPAD) {
                MgDebugHeight += 0.1f;
            }
            if (ContBtn[playerNo] & L_JPAD) {
                MgDebugHeight -= 0.1f;
            }
            if (MgDebugHeight > 100.0f) {
                MgDebugHeight = 100.0f;
            }
            if (MgDebugHeight < 10.0f) {
                MgDebugHeight = 40.0f;
            }
            for (i = 0; i < MgPlayerNum; i++) {
                player = MgPlayerObjs[i]->data;
                player->punchReach = MgDebugHeight;
            }
            break;
    }
    fontcolor = 15;
    sprintf(pfStrBuf, "*");
    print8(16, (MgDebugMenuNo + 2) * 8, pfStrBuf);
    sprintf(pfStrBuf, "CAMERA :[%s]", MgDebugToggleF ? "HOMING" : "LOCK");
    print8(24, 16, pfStrBuf);
    if (MgDebugToggleF) {
        Center.x = obj->trans.x;
        Center.y = obj->trans.y;
        Center.z = obj->trans.z - 300.0f;
        player->cameraYaw = CRot.y;
    }
}
