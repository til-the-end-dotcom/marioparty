// Crane Game: finds what the crane touches when it goes down, and moves the camera.
// The counterpart of the first part in Mario Party 2 is 153590.c.
#include "common.h"
#include "CraneGame.h"

// Starts the list of models that things can fall onto.
void craneGame_HitInit(void) {
    craneGame_HitModelNum = 0;
    craneGame_HitSprite = Hu3DHookFuncCreate(0, craneGame_HitUpdate, 2);
}

// Frees the list of models that things can fall onto.
void craneGame_HitKill(void) {
    HitPart *part;
    s32 i;
    s32 j;

    if (craneGame_HitModelNum != 0) {
        for (i = 0; i < craneGame_HitModelNum; i++) {
            part = craneGame_HitModels[i].part;
            for (j = 0; j < craneGame_HitModels[i].partNum; j++) {
                HuMemDirectFree(part->face);
                part++;
            }
            HuMemDirectFree(craneGame_HitModels[i].part);
            HuMemDirectFree(craneGame_HitModels[i].vtx);
        }
    }
    craneGame_HitModelNum = 0;
    Hu3DModelKill(craneGame_HitSprite);
}

// Adds a model that things can fall onto.
void craneGame_HitAdd(s16 modelNo) {
    craneGame_HitModelInit(&craneGame_HitModels[craneGame_HitModelNum], modelNo);
    craneGame_HitModelNum++;
}

// Keeps the matrices that turn a place in the world into one in a part of a model.
void craneGame_HitUpdate(Gfx **gfx, HuCamMtxs *camera, s32 layer) {
    f32 mtx[4][4];
    f32 workMtx[4][4];
    f32 viewMtx[4][4];
    HitModel *hit;
    HitPart *part;
    HmfModel *model;
    HmfData *hmf;
    HmfObjData *mesh;
    s32 i;
    s32 j;

    HuMtxL2F(mtx, &camera->lookAtMtx);
    HuMtxTransF(workMtx, -mtx[3][0], -mtx[3][1], -mtx[3][2]);
    MtxInv(mtx, viewMtx);
    HuMtxCatF(workMtx, viewMtx, viewMtx);
    for (i = 0; i < craneGame_HitModelNum; i++) {
        hit = &craneGame_HitModels[i];
        model = &HmfModelData[hit->modelNo];
        if (model->hmf != NULL && !(model->attr & HU3D_ATTR_DISPOFF)) {
            hmf = model->hmf;
            if (hit->wait != 0) {
                hit->wait--;
            }
            for (j = 0; j < (hmf->objNum & 0x3F); j++) {
                mesh = &hmf->objs[j];
                part = &hit->part[j];
                HuMtxL2F(mtx, Hu3DSortList[hmf->sortNo][mesh->sortNo].mtx);
                HuMtxCatF(mtx, viewMtx, mtx);
                MtxInv(mtx, workMtx);
                HuMtxTransF(mtx, -mtx[3][0], -mtx[3][1], -mtx[3][2]);
                HuMtxCatF(mtx, workMtx, part->mtx);
            }
        }
    }
}

// Makes the data of one model.
void craneGame_HitModelInit(HitModel *hit, s16 modelNo) {
    HmfData *hmf = HmfModelData[modelNo].hmf;
    HmfObjData *mesh;
    HitPart *part;
    s32 i;

    hit->modelNo = modelNo;
    hit->wait = 4;
    i = hmf->srcVtxNum;
    i *= sizeof(HitVec);
    hit->vtx = HuMemDirectMalloc(i);
    HuMemCopy(hmf->srcVtx, hit->vtx, i);
    hit->partNum = hmf->objNum;
    i = hit->partNum;
    hit->part = HuMemDirectMalloc(i * sizeof(HitPart));
    for (i = 0; i < hmf->objNum; i++) {
        mesh = &hmf->objs[i];
        part = &hit->part[i];
        part->radius = sqrtf(mesh->maxX * mesh->maxX + mesh->maxY * mesh->maxY + mesh->maxZ * mesh->maxZ);
        part->faceNum = mesh->faceNum;
        part->face = HuMemDirectMalloc(part->faceNum * sizeof(HitFace));
        craneGame_HitFaceInit(hit->vtx, part->face, mesh->faces, part->faceNum);
    }
}

// Works out the plane of each face.
void craneGame_HitFaceInit(HitVec *vtx, HitFace *face, HmfObjFace *src, s16 faceNum) {
    Vec pos;
    Vec vec;
    Vec b;
    f32 scale;
    s32 i;
    s32 j;

    for (i = 0; i < faceNum; i++, src++) {
        for (j = 0; j < 4; j++) {
            face->vtx[j] = src->vtxNo[j];
        }
        if ((src->vtxNum & 7) < 4) {
            face->vtx[3] = -1;
        }
        pos.x = vtx[face->vtx[1]].x;
        vec.x = vtx[face->vtx[0]].x - pos.x;
        b.x = vtx[face->vtx[2]].x - pos.x;
        pos.y = vtx[face->vtx[1]].y;
        vec.y = vtx[face->vtx[0]].y - pos.y;
        b.y = vtx[face->vtx[2]].y - pos.y;
        pos.z = vtx[face->vtx[1]].z;
        vec.z = vtx[face->vtx[0]].z - pos.z;
        b.z = vtx[face->vtx[2]].z - pos.z;
        face->normal.x = vec.y * b.z - vec.z * b.y;
        face->normal.y = vec.z * b.x - vec.x * b.z;
        face->normal.z = vec.x * b.y - vec.y * b.x;
        scale = 1.0 / sqrtf(face->normal.x * face->normal.x + face->normal.y * face->normal.y + face->normal.z * face->normal.z);
        face->normal.x *= scale;
        face->normal.y *= scale;
        face->normal.z *= scale;
        face->dist = -(pos.x * face->normal.x + pos.y * face->normal.y + pos.z * face->normal.z);
        if (ABS(face->normal.x) >= ABS(face->normal.y)) {
            face->axis = ABS(face->normal.x) >= ABS(face->normal.z) ? 0 : 2;
        } else {
            face->axis = ABS(face->normal.y) >= ABS(face->normal.z) ? 1 : 2;
        }
        face++;
    }
}

// Applies a matrix to a point.
void craneGame_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

// Moves a point until it hits a model (but not the model "except"); returns whether it did.
s32 craneGame_HitMove(f32 *pos, f32 x, f32 y, f32 z, s16 except) {
    Vec end;
    Vec start;
    Vec move;
    HitPart *part;
    s32 result;
    s32 i;
    s32 j;

    craneGame_HitRate = 1.1f;
    end.x = x + pos[0];
    end.y = y + pos[1];
    end.z = z + pos[2];
    for (i = 0; i < craneGame_HitModelNum; i++) {
        if (craneGame_HitModels[i].modelNo != except && craneGame_HitModels[i].wait == 0) {
            craneGame_HitVtx = craneGame_HitModels[i].vtx;
            part = craneGame_HitModels[i].part;
            for (j = 0; j < craneGame_HitModels[i].partNum; j++, part++) {
                craneGame_MtxVecApply(part->mtx, pos[0], pos[1], pos[2], &start.x);
                craneGame_MtxVecApply(part->mtx, end.x, end.y, end.z, &move.x);
                move.x -= start.x;
                move.y -= start.y;
                move.z -= start.z;
                if (craneGame_HitBall(&start.x, &move.x, part->radius) != 0) {
                    craneGame_HitFace(part->face, part->faceNum, &start.x, &move.x);
                }
            }
        }
    }
    result = 0;
    if (craneGame_HitRate < 0.0 || craneGame_HitRate > 1.0) {
        craneGame_HitRate = 1.0f;
    } else {
        result = 1;
    }
    pos[0] = x * craneGame_HitRate + pos[0];
    pos[1] = y * craneGame_HitRate + pos[1];
    pos[2] = z * craneGame_HitRate + pos[2];
    return result;
}

// Returns whether a movement goes through a ball around the origin.
s32 craneGame_HitBall(f32 *pos, f32 *move, f32 radius) {
    f32 length = move[0] * move[0] + move[1] * move[1] + move[2] * move[2];
    f32 rate = -length;
    f32 range;
    f32 x;
    f32 y;
    f32 z;

    rate = (pos[0] * move[0] + pos[1] * move[1] + pos[2] * move[2]) / rate;
    range = radius / sqrtf(length);
    if (rate + range < 0.0 || rate - range > 1.0) {
        return 0;
    }
    x = rate * move[0] + pos[0];
    y = rate * move[1] + pos[1];
    z = rate * move[2] + pos[2];
    if (x * x + y * y + z * z >= radius * radius) {
        return 0;
    }
    return 1;
}

// Finds the first of the faces that a movement goes through.
void craneGame_HitFace(HitFace *face, s16 faceNum, f32 *pos, f32 *move) {
    f32 posX = pos[0];
    f32 posY = pos[1];
    f32 posZ = pos[2];
    f32 moveX = move[0];
    f32 moveY = move[1];
    f32 moveZ = move[2];
    f32 rate;
    HitVec *prev;
    HitVec *next;
    s16 x;
    s16 y;
    s16 z;
    s32 num = faceNum;
    s32 vtxNum;
    s32 sign;
    s32 side;
    s32 i;
    s32 j;

    for (i = 0; i < num; i++, face++) {
        rate = moveX * face->normal.x + moveY * face->normal.y + moveZ * face->normal.z;
        if (rate == 0.0) {
            continue;
        }
        rate = -(posX * face->normal.x + posY * face->normal.y + posZ * face->normal.z + face->dist) / rate;
        if (rate < 0.0 || rate >= craneGame_HitRate) {
            continue;
        }
        x = posX + rate * moveX;
        y = posY + rate * moveY;
        z = posZ + rate * moveZ;
        if (face->vtx[3] >= 0) {
            next = &craneGame_HitVtx[face->vtx[3]];
            vtxNum = 4;
        } else {
            next = &craneGame_HitVtx[face->vtx[2]];
            vtxNum = 3;
        }
        switch (face->axis) {
        case 0:
            sign = face->normal.x >= 0.0f ? 1 : -1;
            for (j = 0; j < vtxNum; j++) {
                prev = next;
                next = &craneGame_HitVtx[face->vtx[j]];
                side = (y - prev->y) * (next->z - prev->z) - (z - prev->z) * (next->y - prev->y);
                if (side != 0 && (sign ^ side) < 0) {
                    break;
                }
            }
            break;
        case 1:
            sign = face->normal.y >= 0.0f ? 1 : -1;
            for (j = 0; j < vtxNum; j++) {
                prev = next;
                next = &craneGame_HitVtx[face->vtx[j]];
                side = (z - prev->z) * (next->x - prev->x) - (x - prev->x) * (next->z - prev->z);
                if (side != 0 && (sign ^ side) < 0) {
                    break;
                }
            }
            break;
        case 2:
            sign = face->normal.z >= 0.0f ? 1 : -1;
            for (j = 0; j < vtxNum; j++) {
                prev = next;
                next = &craneGame_HitVtx[face->vtx[j]];
                side = (x - prev->x) * (next->y - prev->y) - (y - prev->y) * (next->x - prev->x);
                if (side != 0 && (sign ^ side) < 0) {
                    break;
                }
            }
            break;
        default:
            osSyncPrintf("Normal Error!\n");
            continue;
        }
        if (j >= vtxNum) {
            craneGame_HitRate = rate;
        }
    }
}

// Direction of a vector from 0 to 360.
f32 craneGame_CameraAtan2Deg(f32 x, f32 y) {
    f32 angle = atan2df(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

// Angles that point into a direction.
void craneGame_DirToAngles(f32 *dir, f32 *out) {
    f32 xz = sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);

    *out++ = craneGame_CameraAtan2Deg(xz, -dir[1]);
    *out++ = craneGame_CameraAtan2Deg(dir[2], dir[0]);
    *out = 0.0f;
}

// Clears the values of the camera.
void craneGame_CameraInit(void) {
    craneGame_CameraPointNum = 0;
    craneGame_IsCameraOn = 0;
    craneGame_CameraMode = 2;
    craneGame_PathWait = 0x1E;
    craneGame_PathTimeMax = 0x3C;
}

// Keeps the place of the camera at the start and turns the camera control on.
void craneGame_CameraStart(void) {
    f32 mtx[4][4];
    Vec pos;

    craneGame_IsCameraOn = 1;
    *craneGame_CameraRot = craneGame_HomeRot.x = CRot.x;
    craneGame_HomeRot.y = CRot.y;
    craneGame_CameraRot[1] = CRot.y;
    craneGame_HomeRot.z = CRot.z;
    craneGame_CameraRot[2] = CRot.z;
    *craneGame_CameraCenter = craneGame_HomeCenter.x = Center.x;
    craneGame_HomeCenter.y = Center.y;
    craneGame_CameraCenter[1] = Center.y;
    craneGame_HomeCenter.z = Center.z;
    craneGame_CameraCenter[2] = Center.z;
    craneGame_HomeZoom = CZoom;
    craneGame_CameraZoom = CZoom;
    guTranslateF(mtx, Center.x, Center.y, Center.z);
    MtxRotate(mtx, CRot.x, CRot.y, CRot.z);
    craneGame_MtxVecApply(mtx, 0.0f, 0.0f, CZoom, &pos);
    craneGame_CameraPosStart.x = craneGame_HomePos.x = pos.x;
    craneGame_HomePos.y = pos.y;
    craneGame_CameraPosStart.y = pos.y;
    craneGame_HomePos.z = pos.z;
    craneGame_CameraPosStart.z = pos.z;
    D_80100A64_CraneGame = 0;
    craneGame_PathTime = 0;
}

// Unused in the game: turns the camera control off.
void craneGame_CameraStop(void) {
    craneGame_IsCameraOn = 0;
}

// 0: back to the first place, 1: look at the hole, 2: follow the crane, 3: the move at the start.
void craneGame_CameraModeSet(s32 mode) {
    craneGame_CameraMode = mode;
}

// Starts the move at the start of the game.
void craneGame_CameraPathStart(s32 wait, s32 time) {
    craneGame_CameraModeSet(3);
    D_80100A64_CraneGame = 0;
    craneGame_PathTime = 0;
    craneGame_PathWait = wait;
    craneGame_PathTimeMax = time;
}

// Adds a point that the camera must show in this frame.
void craneGame_CameraPointAdd(f32 x, f32 y, f32 z, f32 radius) {
    if (craneGame_CameraPointNum < 0x10) {
        craneGame_CameraPoints[craneGame_CameraPointNum].x = x;
        craneGame_CameraPoints[craneGame_CameraPointNum].y = y;
        craneGame_CameraPoints[craneGame_CameraPointNum].z = z;
        craneGame_CameraPoints[craneGame_CameraPointNum].radius = radius;
        craneGame_CameraPointNum++;
    }
}

// Moves the camera on a curve through three points.
void craneGame_CameraPathMain(void) {
    Vec dir;
    Vec pos;
    Vec center;
    f32 rate;
    f32 weight1;
    f32 weight2;
    f32 weight3;

    craneGame_CameraPointNum = 0;
    craneGame_PathTime++;
    if (craneGame_PathTime < craneGame_PathWait) {
        rate = 0.0f;
    } else {
        rate = (craneGame_PathTime - craneGame_PathWait) / (f32) craneGame_PathTimeMax;
    }
    if ((craneGame_PathWait + craneGame_PathTimeMax) <= craneGame_PathTime) {
        craneGame_CameraModeSet(0);
    }
    weight1 = (1.0 - rate) * (1.0 - rate);
    weight2 = 2.0 * ((1.0 - rate) * rate);
    weight3 = rate * rate;
    craneGame_PathCenter2X[0] = craneGame_HomeCenter.x;
    craneGame_PathCenter2Y = craneGame_HomeCenter.y;
    craneGame_PathCenter2Z = craneGame_HomeCenter.z;
    center.x = (weight1 * ((Vec *) &craneGame_PathCenter2X)[-2].x) + (weight2 * ((Vec *) &craneGame_PathCenter2X)[-1].x) + (weight3 * craneGame_PathCenter2X[0]);
    center.y = (weight1 * ((Vec *) &craneGame_PathCenter2X)[-2].y) + (weight2 * ((Vec *) &craneGame_PathCenter2X)[-1].y) + (weight3 * craneGame_PathCenter2X[1]);
    center.z = (weight1 * ((Vec *) &craneGame_PathCenter2X)[-2].z) + (weight2 * ((Vec *) &craneGame_PathCenter2X)[-1].z) + (weight3 * craneGame_PathCenter2X[2]);
    craneGame_PathPos2X[0] = craneGame_HomePos.x;
    craneGame_PathPos2Y = craneGame_HomePos.y;
    craneGame_PathPos2Z = craneGame_HomePos.z;
    pos.x = (weight1 * ((Vec *) &craneGame_PathPos2X)[-2].x) + (weight2 * ((Vec *) &craneGame_PathPos2X)[-1].x) + (weight3 * craneGame_PathPos2X[0]);
    pos.y = (weight1 * ((Vec *) &craneGame_PathPos2X)[-2].y) + (weight2 * ((Vec *) &craneGame_PathPos2X)[-1].y) + (weight3 * craneGame_PathPos2X[1]);
    pos.z = (weight1 * ((Vec *) &craneGame_PathPos2X)[-2].z) + (weight2 * ((Vec *) &craneGame_PathPos2X)[-1].z) + (weight3 * craneGame_PathPos2X[2]);
    CZoom = (weight1 * craneGame_PathZooms.zoom1) + (weight2 * craneGame_PathZooms.zoom2) + (weight3 * craneGame_HomeZoom);
    dir.x = pos.x - center.x;
    dir.y = pos.y - center.y;
    dir.z = pos.z - center.z;
    craneGame_DirToAngles(&dir, &CRot.x);
    Center.x = center.x;
    Center.y = center.y;
    Center.z = center.z;
}

// Moves the camera so that it shows all points of this frame.
void craneGame_CameraMain(void) {
    f32 max[3];
    f32 min[3];
    f32 center[3];
    f32 pos[3];
    f32 mtx[4][4];
    f32 dir[3];
    f32 rot[3];
    s16 points[2][3];
    f64 tan;
    f32 zoom;
    f32 rate;
    f32 limit;
    f32 *cur;
    f32 *out;
    f32 y;
    f32 sin;
    s32 i;
    s32 j;
    s32 other;

    if (craneGame_IsCameraOn == 0 || craneGame_CameraPointNum == 0 || craneGame_CameraMode < 0) {
        craneGame_CameraPointNum = 0;
        return;
    }
    {
        if (craneGame_CameraMode == 3) {
            craneGame_CameraPathMain();
            return;
        }
        if (craneGame_CameraMode != 0) {
            for (i = 0; i < 3; i++) {
                max[i] = -2000.0f;
                min[i] = 2000.0f;
            }
            for (i = 0; i < craneGame_CameraPointNum; i++) {
                for (j = 0; j < 3; j++) {
                    f32 *row = (f32 *) &craneGame_CameraPoints[i];

                    if (row[j] > max[j]) {
                        max[j] = row[j];
                    }
                    if (row[j] < min[j]) {
                        min[j] = row[j];
                    }
                }
            }
            for (i = 0; i < 3; i++) {
                center[i] = min[i] + (max[i] - min[i]) * 0.5;
            }
            j = 0;
            if (craneGame_CameraMode == 1) {
                for (i = 0; i < craneGame_CameraPointNum; i++, j++) {
                    points[j][0] = craneGame_CameraPoints[i].x;
                    points[j][2] = craneGame_CameraPoints[i].z;
                }
                if (points[1][2] <= points[0][2]) {
                    j = 1;
                    other = 0;
                } else {
                    j = 0;
                    other = 1;
                }
                dir[0] = points[j][0] - points[other][0];
                dir[2] = points[j][2] - points[other][2];
                rate = sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);
                pos[0] = center[0] + 400.0;
                pos[2] = center[2] + -400.0;
                pos[1] = center[1] - 100.0;
                if (pos[1] < 100.0) {
                    pos[1] = 100.0f;
                }
                if (rate < 400.0) {
                    rate /= 400.0;
                } else {
                    rate = 1.0f;
                }
                pos[0] = rate * pos[0] + craneGame_CameraPosStart.x * (1.0 - rate);
                pos[1] = rate * pos[1] + craneGame_CameraPosStart.y * (1.0 - rate);
                pos[2] = rate * pos[2] + craneGame_CameraPosStart.z * (1.0 - rate);
            } else {
                for (i = 0; i < craneGame_CameraPointNum; i++, j++) {
                    points[j][0] = craneGame_CameraPoints[i].x;
                    points[j][2] = craneGame_CameraPoints[i].z;
                }
                pos[0] = center[0] + 400.0;
                pos[2] = center[2] + -400.0;
                pos[1] = center[1] - 100.0;
            }
            HuGuLookAtF(mtx, pos[0], pos[1], pos[2], center[0], center[1], center[2], 0.0f, 1.0f, 0.0f);
            mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
            zoom = 0.0f;
            limit = 3000.0f;
            tan = sindf(gCameraList->fov * 0.5) / cosdf(gCameraList->fov * 0.5);
            for (i = 0; i < craneGame_CameraPointNum; i++) {
                craneGame_MtxVecApply(mtx, craneGame_CameraPoints[i].x - center[0], craneGame_CameraPoints[i].y - center[1], craneGame_CameraPoints[i].z - center[2], dir);
                max[0] = (dir[0] < 0.0f ? -dir[0] : dir[0]) / tan + dir[2];
                max[1] = (dir[1] < 0.0f ? -dir[1] : dir[1]) / tan + dir[2];
                max[2] = max[0] >= max[1] ? max[0] : max[1];
                if (zoom < max[2]) {
                    zoom = max[2];
                }
            }
            zoom *= 1.1111111111111112;
            if (zoom > 3000.0) {
                zoom = 3000.0f;
            } else if (zoom < 400.0) {
                zoom = 400.0f;
            }
            if (zoom > limit) {
                zoom = limit;
            }
            rate = 0.1f;
        } else {
            center[0] = craneGame_HomeCenter.x;
            center[1] = craneGame_HomeCenter.y;
            center[2] = craneGame_HomeCenter.z;
            pos[0] = craneGame_HomePos.x;
            pos[1] = craneGame_HomePos.y;
            pos[2] = craneGame_HomePos.z;
            zoom = craneGame_HomeZoom;
            rate = 0.05f;
        }
        dir[0] = pos[0] - center[0];
        dir[1] = pos[1] - center[1];
        dir[2] = pos[2] - center[2];
        craneGame_DirToAngles(dir, rot);
        sin = sindf(-rot[0]) * zoom;
        y = sin + center[1];
        if (y < 100.0) {
            y = center[1] - 100.0;
            rot[0] = atan2df(y, sqrtf(zoom * zoom - y * y));
        }
        cur = craneGame_CameraCenter;
        out = &Center.x;
        for (i = 0; i < 3; cur++, i++, out++) {
            *cur = (center[i] - *cur) * rate + *cur;
            *out = *cur;
        }
        cur = craneGame_CameraRot;
        out = &CRot.x;
        for (i = 0; i < 3; cur++, i++, out++) {
            y = rot[i] - *cur;
            if (y >= 180.0) {
                y -= 360.0;
            } else if (y < -180.0) {
                y += 360.0;
            }
            y = y * rate + *cur;
            if (y >= 360.0) {
                y -= 360.0;
            } else if (y < 0.0) {
                y += 360.0;
            }
            *cur = y;
            *out = *cur;
        }
        craneGame_CameraZoom = (zoom - craneGame_CameraZoom) * rate + craneGame_CameraZoom;
        CZoom = craneGame_CameraZoom;
    }
    craneGame_CameraPointNum = 0;
}
