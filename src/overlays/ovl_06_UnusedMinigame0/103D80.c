// The unused minigame with the colored blocks: the camera, the walls and the collision with blocks, doors and the chest.
#include "common.h"
#include "UnusedMinigame0.h"

// Object function: places the camera at the start.
void unusedMinigame0_CameraInit(omObjData *obj) {
    obj->func_ptr = unusedMinigame0_CameraMain;
    CZoom = 300.0f;
    CRot.x = -10.0f;
    CRot.y = 180.0f;
    CRot.z = 0.0f;
    Center.x = 300.0f;
    Center.y = 80.0f;
    Center.z = -400.0f;
    unusedMinigame0_CameraPointNum = 0;
    unusedMinigame0_CameraTimeMax = -1;
    unusedMinigame0_CameraTime = 0;
}

// Sets zoom, rotation and centre of the camera.
void unusedMinigame0_CameraSet(f32 zoom, f32 centerX, f32 centerY, f32 centerZ, f32 angleX, f32 angleY, f32 angleZ) {
    CZoom = zoom;
    Center.x = centerX;
    Center.y = centerY;
    Center.z = centerZ;
    CRot.x = angleX;
    CRot.y = angleY;
    CRot.z = angleZ;
}

// Adds a point to the way of the camera; the first one also adds the place where it is now.
void unusedMinigame0_CameraPointAdd(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, u16 time) {
    if (unusedMinigame0_CameraPointNum == 0) {
        unusedMinigame0_CameraZooms[unusedMinigame0_CameraPointNum] = CZoom;
        unusedMinigame0_CameraCenters[unusedMinigame0_CameraPointNum].x = Center.x;
        unusedMinigame0_CameraCenters[unusedMinigame0_CameraPointNum].y = Center.y;
        unusedMinigame0_CameraCenters[unusedMinigame0_CameraPointNum].z = Center.z;
        unusedMinigame0_CameraRots[unusedMinigame0_CameraPointNum].x = CRot.x;
        unusedMinigame0_CameraRots[unusedMinigame0_CameraPointNum].y = CRot.y;
        unusedMinigame0_CameraRots[unusedMinigame0_CameraPointNum].z = CRot.z;
        unusedMinigame0_CameraPointNum++;
    }
    unusedMinigame0_CameraZooms[unusedMinigame0_CameraPointNum] = zoom;
    unusedMinigame0_CameraCenters[unusedMinigame0_CameraPointNum].x = x;
    unusedMinigame0_CameraCenters[unusedMinigame0_CameraPointNum].y = y;
    unusedMinigame0_CameraCenters[unusedMinigame0_CameraPointNum].z = z;
    rotX = ((f64 (*)(f64, f64)) fmod)(rotX, 360.0);
    rotY = ((f64 (*)(f64, f64)) fmod)(rotY, 360.0);
    rotZ = ((f64 (*)(f64, f64)) fmod)(rotZ, 360.0);
    if (rotX - unusedMinigame0_CameraRots[unusedMinigame0_CameraPointNum - 1].x > 180.0) {
        rotX = -(360.0 - rotX);
    }
    if (rotY - unusedMinigame0_CameraRots[unusedMinigame0_CameraPointNum - 1].y > 180.0) {
        rotY = -(360.0 - rotY);
    }
    if (rotZ - unusedMinigame0_CameraRots[unusedMinigame0_CameraPointNum - 1].z > 180.0) {
        rotZ = -(360.0 - rotZ);
    }
    unusedMinigame0_CameraRots[unusedMinigame0_CameraPointNum].x = rotX;
    unusedMinigame0_CameraRots[unusedMinigame0_CameraPointNum].y = rotY;
    unusedMinigame0_CameraRots[unusedMinigame0_CameraPointNum].z = rotZ;
    if (unusedMinigame0_CameraTimeMax < 0) {
        unusedMinigame0_CameraTimeMax = time;
    }
    unusedMinigame0_CameraPointNum++;
}

// Places the camera on the curve through three points.
void unusedMinigame0_CameraCurveSet(s32 no, f32 rate) {
    s32 pad[4];
    f32 rate1;
    f32 rate0;
    f32 rate2;
    f64 t;
    f64 rest;

    t = rate;
    rest = 1.0 - t;
    rate0 = rest * rest;
    rate1 = 2.0 * rest * t;
    rate2 = rate * rate;
    CZoom = (rate0 * unusedMinigame0_CameraZooms[no]) + (rate1 * unusedMinigame0_CameraZoomNext[no]) + (rate2 * unusedMinigame0_CameraZoomNext2[no]);
    CRot.x = (rate0 * unusedMinigame0_CameraRots[no].x) + (rate1 * unusedMinigame0_CameraRots[(no + 1)].x) + (rate2 * unusedMinigame0_CameraRots[(no + 2)].x);
    CRot.y = (rate0 * unusedMinigame0_CameraRots[no].y) + (rate1 * unusedMinigame0_CameraRots[(no + 1)].y) + (rate2 * unusedMinigame0_CameraRots[(no + 2)].y);
    CRot.z = (rate0 * unusedMinigame0_CameraRots[no].z) + (rate1 * unusedMinigame0_CameraRots[(no + 1)].z) + (rate2 * unusedMinigame0_CameraRots[(no + 2)].z);
    Center.x = (rate0 * unusedMinigame0_CameraCenters[no].x) + (rate1 * unusedMinigame0_CameraCenters[(no + 1)].x) + (rate2 * unusedMinigame0_CameraCenters[(no + 2)].x);
    Center.y = (rate0 * unusedMinigame0_CameraCenters[no].y) + (rate1 * unusedMinigame0_CameraCenters[(no + 1)].y) + (rate2 * unusedMinigame0_CameraCenters[(no + 2)].y);
    Center.z = (rate0 * unusedMinigame0_CameraCenters[no].z) + (rate1 * unusedMinigame0_CameraCenters[(no + 1)].z) + (rate2 * unusedMinigame0_CameraCenters[(no + 2)].z);
}

// Moves the camera when points were added; missing points are copies of the last one.
void unusedMinigame0_CameraMain(omObjData *obj) {
    s16 i;
    s32 no;
    f32 rate;

    if (unusedMinigame0_CameraPointNum != 0) {
        i = unusedMinigame0_CameraPointNum;
        if (unusedMinigame0_CameraPointNum < 3) {
            do {
                no = i;
                unusedMinigame0_CameraZooms[no] = unusedMinigame0_CameraZoomPrev[unusedMinigame0_CameraPointNum];
                unusedMinigame0_CameraRots[no].x = unusedMinigame0_CameraRots[(unusedMinigame0_CameraPointNum - 1)].x;
                unusedMinigame0_CameraRots[no].y = unusedMinigame0_CameraRots[(unusedMinigame0_CameraPointNum - 1)].y;
                unusedMinigame0_CameraRots[no].z = unusedMinigame0_CameraRots[(unusedMinigame0_CameraPointNum - 1)].z;
                unusedMinigame0_CameraCenters[no].x = unusedMinigame0_CameraCenters[(unusedMinigame0_CameraPointNum - 1)].x;
                unusedMinigame0_CameraCenters[no].y = unusedMinigame0_CameraCenters[(unusedMinigame0_CameraPointNum - 1)].y;
                unusedMinigame0_CameraCenters[no].z = unusedMinigame0_CameraCenters[(unusedMinigame0_CameraPointNum - 1)].z;
                i++;
            } while (i < 3);
        }
        rate = unusedMinigame0_CameraTime;
        rate /= unusedMinigame0_CameraTimeMax;
        unusedMinigame0_CameraCurveSet(0, rate);
        unusedMinigame0_CameraTime++;
        if (unusedMinigame0_CameraTime > unusedMinigame0_CameraTimeMax) {
            unusedMinigame0_CameraPointNum = 0;
            unusedMinigame0_CameraTime = 0;
            unusedMinigame0_CameraTimeMax = -1;
        }
    }
}

// Gives an object its work data.
CraneObjWork *unusedMinigame0_WorkCreate(omObjData *obj) {
    CraneObjWork *work = unusedMinigame0_Works[unusedMinigame0_WorkNum++] = HuMemDirectMalloc(sizeof(CraneObjWork));

    obj->work[0] = (u32)work >> 24;
    obj->work[1] = (u32)work >> 16;
    obj->work[2] = (u32)work >> 8;
    obj->work[3] = (u32)work;
    work->isInit = 0;
    work->flags = 0;
    work->state = 0;
    work->obj = obj;
    work->pos.x = work->pos.y = work->pos.z = 0.0f;
    work->unk1C.x = work->unk1C.y = work->unk1C.z = 0.0f;
    work->unk28.x = work->unk28.y = work->unk28.z = 0.0f;
    work->unk40[0] = work->unk40[1] = work->unk40[2] = work->unk40[3] = 0;
    work->unk48[0] = work->unk48[1] = work->unk48[2] = work->unk48[3] = 0;
    work->unk50[0] = work->unk50[1] = work->unk50[2] = work->unk50[3] = 0;
    work->unk58[0] = work->unk58[1] = work->unk58[2] = work->unk58[3] = 0;
    return work;
}

// Frees all work data.
void unusedMinigame0_WorkKill(void) {
    s16 i;

    for (i = 0; i < unusedMinigame0_WorkNum; i++) {
        if (unusedMinigame0_Works[i] != NULL) {
            HuMemDirectFree(unusedMinigame0_Works[i]);
        }
    }
}

// Returns the pointer that is kept in the work bytes.
SlotCarSign *unusedMinigame0_WorkPtrGet(omObjData *obj) {
    return (SlotCarSign *)((obj->work[0] << 24) | (obj->work[1] << 16) | (obj->work[2] << 8) | obj->work[3]);
}

// Random number.
u32 unusedMinigame0_Rand(void) {
    return rand16();
}

// Keeps the player inside the walls; returns a bit for each wall that was touched.
u8 unusedMinigame0_WallPosFix(omObjData *obj) {
    s32 walls;

    walls = 0;
    if (obj->trans.x < -350.0) {
        obj->trans.x = -350.0f;
        walls = 1;
    }
    if (obj->trans.x > 350.0) {
        obj->trans.x = 350.0f;
        walls |= 2;
    }
    if (obj->trans.z < -250.0) {
        obj->trans.z = -250.0f;
        walls |= 4;
    }
    if (obj->trans.z > 250.0) {
        obj->trans.z = 250.0f;
        walls |= 8;
    }
    return walls;
}

// Finds the door near a point of the touched walls, or -1.
s16 unusedMinigame0_DoorFind(f32 x, f32 z, u8 walls) {
    s16 i;

    for (i = 0; i < 5; i++) {
        if (walls & unusedMinigame0_DoorWalls[i]) {
            if (!(unusedMinigame0_DoorWalls[i] & 3)) {
                if (fabs((unusedMinigame0_DoorPoints[i].x * 10.0) - x) < 25.0) {
                    return i;
                }
            } else if (fabs((unusedMinigame0_DoorPoints[i].z * 10.0) - z) < 25.0) {
                return i;
            }
        }
    }
    return -1;
}

// Chooses a door, or the chest, that no block covers; the chest comes first. Returns its number or -1.
s32 unusedMinigame0_ComExitGet(s16 *goalX, s16 *goalZ) {
    struct {
        s16 list[4];
        u8 map[8][6];
    } w;
    u8 a;
    u8 b;
    s16 n;
    s16 i;

    n = 0;
    unusedMinigame0_MapGet((MapColumn *) w.map);
    for (i = 0; i < 4; i++) {
        a = w.map[unusedMinigame0_ComExitCells[i][0]][unusedMinigame0_ComExitCells[i][1]];
        b = w.map[unusedMinigame0_ComExitCells[i][2]][unusedMinigame0_ComExitCells[i][3]];
        if ((a == 0) & (b == 0)) {
            w.list[n++] = i;
        }
    }
    if (n != 0) {
        if (w.list[0] == 0) {
            i = 0;
        } else {
            i = w.list[(unusedMinigame0_Rand() * n) >> 0x10];
        }
        *goalX = unusedMinigame0_ComExitPoints[i].x * 10.0;
        *goalZ = unusedMinigame0_ComExitPoints[i].z * 10.0;
        return i;
    } else {
        *goalX = 0;
        *goalZ = 0;
        return -1;
    }
}

// 1 if no block is at this place; 0 outside of the field.
s32 unusedMinigame0_IsCellEmpty(s16 x, s16 z) {
    if (x < 0 || x >= 8 || z < 0 || z >= 6) {
        return 0;
    }
    return unusedMinigame0_BlockTbl[x][z] == NULL;
}

// Collects the edges of the blocks around a point for the collision.
void unusedMinigame0_BlockEdgesSet(f32 x, f32 z) {
    s16 gx;
    s16 gy;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 i;
    s16 j;
    s16 n;

    n = 0;
    unusedMinigame0_EdgePointEnd = (s16 *) unusedMinigame0_EdgePoints;
    unusedMinigame0_EdgeLineEnd = unusedMinigame0_EdgeLines;
    unusedMinigame0_EdgePointNum = 0;
    unusedMinigame0_EdgeLineNum = 0;
    gx = (x / 10.0f) + 4.0f;
    gy = (z / 10.0f) + 3.0f;
    if ((gx < 0) || (gx >= 8) || (gy < 0) || (gy >= 6)) {
        return;
    }
    x0 = gx - 1;
    if (x0 < 0) {
        x0 = 0;
    }
    y0 = gy - 1;
    if (y0 < 0) {
        y0 = 0;
    }
    x1 = gx + 1;
    if (x1 >= 8) {
        x1 = 7;
    }
    y1 = gy + 1;
    if (y1 >= 6) {
        y1 = 5;
    }
    for (j = y0; j <= y1; j++) {
        for (i = x0; i <= x1; i++) {
            if (unusedMinigame0_BlockTbl[i][j] != 0) {
                    unusedMinigame0_EdgePointEnd[0] = (i - 4) * 10;
                    unusedMinigame0_EdgePointEnd[1] = (j - 3) * 10;
                    unusedMinigame0_EdgePointEnd += 2;
                    unusedMinigame0_EdgePointEnd[0] = (i - 4) * 10 + 10;
                    unusedMinigame0_EdgePointEnd[1] = (j - 3) * 10;
                    unusedMinigame0_EdgePointEnd += 2;
                    unusedMinigame0_EdgePointEnd[0] = (i - 4) * 10 + 10;
                    unusedMinigame0_EdgePointEnd[1] = (j - 3) * 10 + 10;
                    unusedMinigame0_EdgePointEnd += 2;
                    unusedMinigame0_EdgePointEnd[0] = (i - 4) * 10;
                    unusedMinigame0_EdgePointEnd[1] = (j - 3) * 10 + 10;
                    unusedMinigame0_EdgePointEnd += 2;
                    if ((s16) unusedMinigame0_IsCellEmpty(i, j - 1) != 0) {
                        *unusedMinigame0_EdgeLineEnd++ = n;
                        *unusedMinigame0_EdgeLineEnd++ = n + 1;
                        *unusedMinigame0_EdgeLineEnd++ = 0xFF;
                        unusedMinigame0_EdgeLineNum += 3;
                    }
                    if ((s16) unusedMinigame0_IsCellEmpty(i + 1, j) != 0) {
                        *unusedMinigame0_EdgeLineEnd++ = n + 1;
                        *unusedMinigame0_EdgeLineEnd++ = n + 2;
                        *unusedMinigame0_EdgeLineEnd++ = 0xFF;
                        unusedMinigame0_EdgeLineNum += 3;
                    }
                    if ((s16) unusedMinigame0_IsCellEmpty(i, j + 1) != 0) {
                        *unusedMinigame0_EdgeLineEnd++ = n + 2;
                        *unusedMinigame0_EdgeLineEnd++ = n + 3;
                        *unusedMinigame0_EdgeLineEnd++ = 0xFF;
                        unusedMinigame0_EdgeLineNum += 3;
                    }
                    if ((s16) unusedMinigame0_IsCellEmpty(i - 1, j) != 0) {
                        *unusedMinigame0_EdgeLineEnd++ = n + 3;
                        *unusedMinigame0_EdgeLineEnd++ = n;
                        *unusedMinigame0_EdgeLineEnd++ = 0xFF;
                        unusedMinigame0_EdgeLineNum += 3;
                    }
                n += 4;
            }
        }
    }
    unusedMinigame0_EdgePointNum = n;
}

// Collects the edges of the open doors for the collision.
void unusedMinigame0_DoorEdgesSet(omObjData *obj) {
    f32 rot[4][4];
    f32 mtx[4][4];
    HmfNodeData *node;
    s16 i;
    s16 j;

    unusedMinigame0_EdgePointEnd = (s16 *) unusedMinigame0_EdgePoints;
    unusedMinigame0_EdgeLineEnd = unusedMinigame0_EdgeLines;
    unusedMinigame0_EdgePointNum = 0;
    unusedMinigame0_EdgeLineNum = 0;
    for (i = 0; i < 5; i++) {
        if ((i == 0) | (i == 3)) {
            continue;
        }
        if (unusedMinigame0_IsDoorOpen[i] == 0) {
            continue;
        }
        node = HmfModelData[obj->model[i + 1]].hmf->nodes;
        guTranslateF((s32) rot, node->basePos.x / 10.0, node->basePos.y / 10.0, node->basePos.z / 10.0);
        MtxRotate(rot, 0.0f, node->rot.y, 0.0f);
        for (j = 0; j < 4; j++) {
            guTranslateF((s32) mtx, unusedMinigame0_DoorCorners[i][j].x / 2.0, 0.0f, unusedMinigame0_DoorCorners[i][j].z / 2.0);
            guMtxCatF((s32) mtx, (s32) rot, (s32) mtx);
            unusedMinigame0_EdgePointEnd[0] = mtx[3][0];
            unusedMinigame0_EdgePointEnd[1] = mtx[3][2];
            unusedMinigame0_EdgePointEnd += 2;
            *unusedMinigame0_EdgeLineEnd++ = unusedMinigame0_EdgePointNum++;
        }
        *unusedMinigame0_EdgeLineEnd++ = 0xFF;
        unusedMinigame0_EdgeLineNum += 5;
    }
}

// Pushes a circle out of the points that it touches.
void unusedMinigame0_CircleHitFix(f32 *x, f32 *y, f32 radius, Vec2f *hit, s16 hitNum) {
    s16 i;
    f32 centerX;
    f32 centerY;
    f32 prevX;
    f32 prevY;
    f32 normalX;
    f32 normalY;
    f32 sumX;
    f32 sumY;
    f32 dist;

    if (hitNum < 2) {
        return;
    }
    centerX = centerY = 0.0f;
    for (i = 0; i < hitNum; i++) {
        centerX += hit[i].x;
        centerY += hit[i].y;
    }
    centerX /= hitNum;
    centerY /= hitNum;
    prevX = hit[0].x;
    prevY = hit[0].y;
    sumX = sumY = 0.0f;
    for (i = 0; i < hitNum - 1; i++) {
        normalX = hit[i + 1].y - prevY;
        normalY = -(hit[i + 1].x - prevX);
        if (normalX * (*x - centerX) + normalY * (*y - centerY) < 0.0) {
            normalX = -normalX;
            normalY = -normalY;
        }
        dist = sqrtf(normalX * normalX + normalY * normalY);
        if (dist != 0.0) {
            normalX /= dist;
            normalY /= dist;
            sumX += normalX;
            sumY += normalY;
        }
        prevX = hit[i + 1].x;
        prevY = hit[i + 1].y;
    }
    dist = sqrtf(sumX * sumX + sumY * sumY);
    if (dist != 0.0) {
        sumX /= dist;
        sumY /= dist;
        *x = centerX + sumX * radius;
        *y = centerY + sumY * radius;
    }
}

// Moves a circle out of the collected edges; returns the number of points that it touched.
s32 unusedMinigame0_CircleHitCheck(f32 *x, f32 *y, f32 radius) {
    Vec2f buf[256];
    f32 dx;
    f32 dy;
    f32 fx;
    f32 fy;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 t1;
    f32 t2;
    s16 i;
    s16 num;
    s16 total;
    s8 prev;
    s8 cur;

    num = 0;
    total = 0;
    i = 0;
    prev = unusedMinigame0_EdgeLines[i++];
    while (i < unusedMinigame0_EdgeLineNum) {
        cur = unusedMinigame0_EdgeLines[i++];
        if ((prev >= 0) & (cur >= 0)) {
            dx = unusedMinigame0_EdgePoints[cur].x - unusedMinigame0_EdgePoints[prev].x;
            dy = unusedMinigame0_EdgePoints[cur].y - unusedMinigame0_EdgePoints[prev].y;
            fx = unusedMinigame0_EdgePoints[prev].x - *x;
            fy = unusedMinigame0_EdgePoints[prev].y - *y;
            a = dx * dx + dy * dy;
            b = 2.0f * (dx * fx + dy * fy);
            c = -(radius * radius) + fx * fx + fy * fy;
            d = b * b - a * 4.0 * c;
            if (d > 0.0f) {
                d = sqrtf(d);
                t1 = (-b - d) / (2.0f * a);
                t2 = (-b + d) / (2.0f * a);
                if (t1 >= 0.0 && t1 <= 1.0) {
                    buf[num].x = unusedMinigame0_EdgePoints[prev].x + t1 * dx;
                    buf[num].y = unusedMinigame0_EdgePoints[prev].y + t1 * dy;
                    num++;
                    total++;
                }
                if (t2 >= 0.0 && t2 <= 1.0) {
                    buf[num].x = unusedMinigame0_EdgePoints[prev].x + t2 * dx;
                    buf[num].y = unusedMinigame0_EdgePoints[prev].y + t2 * dy;
                    num++;
                    total++;
                }
            }
            if (num >= 2) {
                unusedMinigame0_CircleHitFix(x, y, radius, buf, num);
                num -= 2;
            }
        }
        prev = cur;
    }
    return total;
}

// Height of the ground at a point: a block that is still a drop grows up to 10.
f32 unusedMinigame0_BlockHeightGet(f32 posX, f32 posZ) {
    f32 ret;
    s16 x;
    s16 y;
    void **p;

    ret = 0.0f;
    x = (posX / 10.0f) + 4.0f;
    y = (posZ / 10.0f) + 3.0f;
    if (x >= 0 && x < 8 && y >= 0 && y < 6) {
        p = (void **) ((BlockRow *) unusedMinigame0_BlockTbl + x)->cell[y];
        if (p != NULL) {
            if (((s32 *) *p)[2] >= 8) {
                ret = ((((s32 *) *p)[4] / 8.0) * 10.0);
                if (ret > 10.0) {
                    ret = 10.0f;
                }
            }
        }
    }
    return ret;
}

// Keeps the player out of the chests; returns the number of the one that was touched, or -1.
s16 unusedMinigame0_ChestHitCheck(omObjData *self, f32 moveX, f32 moveZ, f32 radius) {
    f32 dx;
    f32 dz;
    f32 dist;
    f32 r;
    f32 d;
    f32 vx;
    f32 vz;
    f32 x;
    f32 z;
    omObjData *obj;
    s16 i;

    vz = 0.0f;
    vx = 0.0f;
    for (i = 0; i < unusedMinigame0_ChestNum; i++) {
        obj = unusedMinigame0_ChestObjs[i];
        if ((((s8 *) obj)[0x4C] >= 0) && (unusedMinigame0_BlockHeightGet(obj->trans.x / 10.0, obj->trans.z / 10.0) == 0.0)) {
            dx = obj->trans.x - self->trans.x;
            dz = obj->trans.z - self->trans.z;
            r = 40.0f;
            dist = sqrtf((dx * dx) + (dz * dz));
            if (dist < (radius + r)) {
                if (dist != 0.0) {
                    dx /= dist;
                    dz /= dist;
                }
                d = (radius + r) - dist;
                x = self->trans.x - (dx * d);
                z = self->trans.z - (dz * d);
                if ((dx == 0.0) || (dz == 0.0)) {
                    if (dx == 0.0) {
                        vx = 0.0f;
                        vz = -dz;
                    }
                    if (dz == 0.0) {
                        vz = 0.0f;
                        vx = -dx;
                    }
                } else {
                    vx = dz;
                    vz = -dx;
                    if (((vx * moveX) + (vz * moveZ)) < 0.0f) {
                        vx = -vx;
                        vz = -vz;
                    }
                }
                x += (vx * d) * 0.5;
                z += (vz * d) * 0.5;
                self->trans.x = x;
                self->trans.z = z;
                return i;
            }
        }
    }
    return -1;
}

// Unused in the game: sets camera 0 from CZoom, CRot and Center.
void unusedMinigame0_OutView(omObjData *obj) {
    Vec pos, vec, up;
    f32 rotX = CRot.x;
    f32 rotY = CRot.y;

    pos.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    pos.y = Center.y + -sindf(rotX) * CZoom;
    pos.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    vec.x = Center.x;
    vec.y = Center.y;
    vec.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    omOutViewDataSingle.x = pos.x;
    omOutViewDataSingle.z = pos.z;
    omOutViewDataSingle.rot = CRot.y;
    omOutViewDataSingle.fov = gCameraList->fov;
    omOutViewDataSingle.len = 20000.0f;
    omOutViewDataSingle.dist = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &pos, &vec, &up);
    Hu3DCamUpdateMtx(0);
}
