// Deep Sea Divers: camera, work memory, hit checks and effects.

#include "common.h"

typedef struct { omObjData *boat; omObjData *diver; } TeamObj;
typedef struct DiverObjWork {
    s16 unk_00;
    u16 flags;
    char unk_04[0xC];
    Vec pos;
} DiverObjWork;
extern s16 deepSeaDivers_BoatNum[];
extern TeamObj deepSeaDivers_TeamObj[];
extern f32 deepSeaDivers_CameraRate;
extern s16 deepSeaDivers_TreasureNum;
extern DiverObjWork *deepSeaDivers_Work[];
extern omObjData *deepSeaDivers_TreasureObj[];
extern s16 deepSeaDivers_WorkNum;
typedef struct SalvageWork {
               s16 isInit;
               u16 flags;
               s16 unk04[2];
               s16 state;
               s16 workNo;
               s16 team;
    Vec pos;
               Vec unk18;
               Vec unk24;
               char unk30[0xC];
               s16 unk3C[4];
               s16 unk44[4];
               s16 unk4C[4];
               s16 unk54[4];
} SalvageWork;
extern s16 deepSeaDivers_DiverNum[];
typedef struct SalvageEffect {
               s16 flags;
               s16 type;
               s16 group;
               s16 param;
               Vec pos;
               f32 scaleX;
               f32 scaleY;
               s16 work[4];
               s16 unk24[4];
} SalvageEffect;
extern SalvageEffect deepSeaDivers_Effect[64];
extern s16 deepSeaDivers_EffectAnim[];
typedef struct {
    s32 obj;
    char pad_04[4];
} TeamDiverObj;
extern TeamDiverObj deepSeaDivers_TeamDiverObj[];

void deepSeaDivers_CameraInit(void) {
    CZoom = 21000.0f;
    CRot.x = 2.9249f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = -580.0f;
    Center.z = -110.0f;
}

void deepSeaDivers_MtxVecMul(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

// Set, but never read.
extern s16 deepSeaDivers_CameraF;
// Set, but never read.
extern s16 deepSeaDivers_UnusedValue6;
extern s16 deepSeaDivers_CameraPointNum;

void deepSeaDivers_CameraWorkInit(void) {
    deepSeaDivers_CameraPointNum = 0;
    deepSeaDivers_CameraF = 0;
    deepSeaDivers_UnusedValue6 = -1;
}

extern Vec deepSeaDivers_CameraAt;
extern Vec deepSeaDivers_CameraRot;
extern f32 deepSeaDivers_CameraZoom;
extern Vec deepSeaDivers_CameraPos;
extern Vec deepSeaDivers_CameraAt2;
extern Vec deepSeaDivers_CameraRot2;
extern f32 deepSeaDivers_CameraZoom2;
extern Vec deepSeaDivers_CameraPos2;
void guTranslateF(float mf[4][4], float x, float y, float z);

// Keeps the first camera values.
void deepSeaDivers_CameraWorkSet(void) {
    f32 mtx[4][4];
    Vec pos;

    deepSeaDivers_CameraF = 1;
    deepSeaDivers_CameraRot.x = deepSeaDivers_CameraRot2.x = CRot.x;
    deepSeaDivers_CameraRot.y = deepSeaDivers_CameraRot2.y = CRot.y;
    deepSeaDivers_CameraRot.z = deepSeaDivers_CameraRot2.z = CRot.z;
    deepSeaDivers_CameraAt.x = deepSeaDivers_CameraAt2.x = Center.x;
    deepSeaDivers_CameraAt.y = deepSeaDivers_CameraAt2.y = Center.y;
    deepSeaDivers_CameraAt.z = deepSeaDivers_CameraAt2.z = Center.z;
    deepSeaDivers_CameraZoom = deepSeaDivers_CameraZoom2 = CZoom;
    guTranslateF(mtx, Center.x, Center.y, Center.z);
    MtxRotate(mtx, CRot.x, CRot.y, CRot.z);
    deepSeaDivers_MtxVecMul(mtx, 0.0f, 0.0f, CZoom, &pos);
    deepSeaDivers_CameraPos.x = deepSeaDivers_CameraPos2.x = pos.x;
    deepSeaDivers_CameraPos.y = deepSeaDivers_CameraPos2.y = pos.y;
    deepSeaDivers_CameraPos.z = deepSeaDivers_CameraPos2.z = pos.z;
}

// Unused in the game.
void deepSeaDivers_CameraWorkStop(void) {
    deepSeaDivers_CameraF = 0;
}

typedef struct { f32 x; f32 y; f32 z; f32 radius; } CameraPoint;
extern CameraPoint deepSeaDivers_CameraPoint[];

// Adds a point that must be in the picture. The radius is not used.
void deepSeaDivers_CameraPointAdd(f32 x, f32 y, f32 z, f32 radius) {
    if (deepSeaDivers_CameraPointNum < 16) {
        deepSeaDivers_CameraPoint[deepSeaDivers_CameraPointNum].x = x;
        deepSeaDivers_CameraPoint[deepSeaDivers_CameraPointNum].y = y;
        deepSeaDivers_CameraPoint[deepSeaDivers_CameraPointNum].z = z;
        deepSeaDivers_CameraPoint[deepSeaDivers_CameraPointNum].radius = radius;
        deepSeaDivers_CameraPointNum++;
    }
}

// Moves the camera so that all points are in the picture.
void deepSeaDivers_CameraMain(void) {
    f32 v[4][4];
    Matrix4f mtx;
    f32 out[4];
    f32 *point;
    f32 zoom;
    f32 slope;
    f32 ratio;
    f32 limit;
    s16 i;
    s16 j;

    for (i = 0; i < 3; i++) {
        v[0][i] = -2000.0f;
        v[1][i] = 2000.0f;
    }
    for (i = 0; i < deepSeaDivers_CameraPointNum; i++) {
        for (j = 0; j < 3; j++) {
            point = &deepSeaDivers_CameraPoint[i].x;
            if (point[j] > v[0][j]) {
                v[0][j] = point[j];
            }
            if (point[j] < v[1][j]) {
                v[1][j] = point[j];
            }
        }
    }
    for (i = 0; i < 3; i++) {
        v[2][i] = v[1][i] + (v[0][i] - v[1][i]) * 0.5;
    }
    v[3][0] = deepSeaDivers_CameraPos.x;
    v[3][1] = deepSeaDivers_CameraPos.y;
    v[3][2] = deepSeaDivers_CameraPos.z;
    HuGuLookAtF(mtx, v[3][0], v[3][1], v[3][2], v[2][0], v[2][1], v[2][2], 0.0f, 1.0f, 0.0f);
    zoom = mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
    slope = sindf(gCameraList->fov * 0.5) / cosdf(gCameraList->fov * 0.5);
    for (i = 0; i < deepSeaDivers_CameraPointNum; i++) {
        deepSeaDivers_MtxVecMul(mtx, deepSeaDivers_CameraPoint[i].x - v[2][0], deepSeaDivers_CameraPoint[i].y - v[2][1], deepSeaDivers_CameraPoint[i].z - v[2][2], out);
        v[0][0] = (out[0] < 0.0f ? -out[0] : out[0]) / slope + out[2];
        v[0][1] = ((out[1] < 0.0f ? -out[1] : out[1]) / slope + out[2]) * (4.0f / 3.0f);
        v[0][2] = v[0][0] >= v[0][1] ? v[0][0] : v[0][1];
        if (zoom < v[0][2]) {
            zoom = v[0][2];
        }
    }
    zoom *= 1.1111111111111112;
    if (zoom > 22000.0) {
        zoom = 22000.0f;
    }
    if (zoom < 7000.0) {
        zoom = 7000.0f;
    }
    CZoom = (zoom - CZoom) * deepSeaDivers_CameraRate + CZoom;
    deepSeaDivers_CameraPointNum = 0;
    Center.x = (v[2][0] - Center.x) * deepSeaDivers_CameraRate + Center.x;
    Center.y = (v[2][1] - Center.y) * deepSeaDivers_CameraRate + Center.y;
    Center.z = (v[2][2] - Center.z) * deepSeaDivers_CameraRate + Center.z;
    ratio = (CZoom - 11000.0) / 11000.0;
    if (ratio < 0.0) {
        ratio = 0.0f;
    }
    limit = 1860.0 - ratio * 1160.0;
    if (Center.x < -limit) {
        Center.x = -limit;
    }
    if (Center.x > limit) {
        Center.x = limit;
    }
}

// Gets work memory for an object. Its address is kept in the four bytes of work.
SalvageWork *deepSeaDivers_WorkInit(omObjData *obj) {
    SalvageWork *work = deepSeaDivers_Work[deepSeaDivers_WorkNum] = HuMemDirectMalloc(sizeof(SalvageWork));

    obj->work[0] = (u32)work >> 24;
    obj->work[1] = (u32)work >> 16;
    obj->work[2] = (u32)work >> 8;
    obj->work[3] = (u32)work;
    work->isInit = 0;
    work->flags = 0;
    work->state = 0;
    work->workNo = deepSeaDivers_WorkNum;
    work->team = 0;
    work->pos.x = work->pos.y = work->pos.z = 0.0f;
    work->unk18.x = work->unk18.y = work->unk18.z = 0.0f;
    work->unk24.x = work->unk24.y = work->unk24.z = 0.0f;
    work->unk3C[0] = work->unk3C[1] = work->unk3C[2] = work->unk3C[3] = 0;
    work->unk44[0] = work->unk44[1] = work->unk44[2] = work->unk44[3] = 0;
    work->unk4C[0] = work->unk4C[1] = work->unk4C[2] = work->unk4C[3] = 0;
    work->unk54[0] = work->unk54[1] = work->unk54[2] = work->unk54[3] = 0;
    deepSeaDivers_WorkNum++;
    return work;
}

void deepSeaDivers_WorkFree(void) {
    s16 i;

    for (i = 0; i < deepSeaDivers_WorkNum; i++) {
        if (deepSeaDivers_Work[i] != NULL) {
            HuMemDirectFree(deepSeaDivers_Work[i]);
        }
    }
}

void* deepSeaDivers_WorkGet(omObjData* obj) {
    return (void* ) ((obj->work[0] << 0x18) | (obj->work[1] << 0x10) | (obj->work[2] << 8) | obj->work[3]);
}

s32 deepSeaDivers_Rand(void) {
    u8 temp_s0;

    temp_s0 = rand8();
    return ((temp_s0 & 0xFF) << 8) | (rand8() & 0xFF);
}

// mode is not used.
void deepSeaDivers_LimitPos(s32 mode, f32 *x, f32 *y) {
    if ((f64) *x < -2000.0) {
        *x = -2000.0f;
    }
    if ((f64) *x > 2000.0) {
        *x = 2000.0f;
    }
    if ((f64) *y > 625.0) {
        *y = 625.0f;
    }
    if ((f64) *y < -2000.0) {
        *y = -2000.0f;
    }
}

// Pushes a circle out of the points where it touches a rock.
void deepSeaDivers_PushOut(f32 *x, f32 *y, f32 radius, Vec2f *hit, s16 hitNum, s16 isFloor, f32 *pushX, f32 *pushY) {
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
        normalX = -(hit[i + 1].y - prevY);
        normalY = hit[i + 1].x - prevX;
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
    if (isFloor && sumY < 0.0) {
        sumX = sumX * 2.0;
        dist = sqrtf(sumX * sumX + sumY * sumY);
        sumX /= dist;
        sumY /= dist;
    }
    *pushX = sumX;
    *pushY = sumY;
    dist = sqrtf(sumX * sumX + sumY * sumY);
    if (dist != 0.0) {
        sumX /= dist;
        sumY /= dist;
        *x = centerX + sumX * radius;
        *y = centerY + sumY * radius;
    }
}

extern Vec *deepSeaDivers_RockPoints[];
extern s16 deepSeaDivers_RockPointNum[];

// Checks a circle against all rocks and pushes it out.
s16 deepSeaDivers_HitRocks(f32 *x, f32 *y, s16 radius, s16 isFloor, f32 *pushX, f32 *pushY) {
    Vec2f hit[256];
    s16 hitNum = 0;
    s16 hitTotal = 0;
    f32 centerX = *x;
    f32 centerY = *y;
    s16 i = 0; /* set to 0 twice: the ROM copies the second 0 from hitTotal */
    s16 j;
    s8 cur;
    s8 next;
    Vec *point;
    f32 lineX;
    f32 lineY;
    f32 startX;
    f32 startY;
    f32 a;
    f32 b;
    f32 c;
    f32 disc;
    f32 near;
    f32 far;

    for (i = 0; (u16)i < 9; i++) {
        point = deepSeaDivers_RockPoints[i];
        for (j = 0; j < deepSeaDivers_RockPointNum[i]; j++) {
            cur = j;
            next = cur + 1;
            if (next >= deepSeaDivers_RockPointNum[i]) {
                next = 0;
            }
            lineX = (point[next].x - point[cur].x) * 5.0;
            lineY = (point[next].y - point[cur].y) * 5.0;
            startX = point[cur].x * 5.0 - centerX;
            startY = point[cur].y * 5.0 - centerY;
            a = lineX * lineX + lineY * lineY;
            b = 2.0f * (lineX * startX + lineY * startY);
            c = -(radius * radius) + startX * startX + startY * startY;
            disc = b * b - a * 4.0 * c;
            if (disc > 0.0f) {
                disc = sqrtf(disc);
                near = (-b - disc) / (2.0f * a);
                far = (-b + disc) / (2.0f * a);
                if (near >= 0.0 && near <= 1.0) {
                    hit[hitNum].x = point[cur].x * 5.0 + near * lineX;
                    hit[hitNum].y = point[cur].y * 5.0 + near * lineY;
                    hitNum++;
                    hitTotal++;
                }
                if (far >= 0.0 && far <= 1.0) {
                    hit[hitNum].x = point[cur].x * 5.0 + far * lineX;
                    hit[hitNum].y = point[cur].y * 5.0 + far * lineY;
                    hitNum++;
                    hitTotal++;
                }
            }
        }
        if (hitNum >= 2) {
            deepSeaDivers_PushOut(x, y, radius, hit, hitNum, isFloor, pushX, pushY);
            hitNum -= 2;
        }
    }
    return hitTotal;
}

// Height of the rock or the ground below a position.
f32 deepSeaDivers_FloorHeight(f32 x, f32 y) {
    s16 found = 0;
    f32 best = -9999.0f;
    s16 i;
    s16 j;
    s8 cur;
    s8 next;
    Vec *points;
    f32 dx;
    f32 ratio;
    f32 height;

    for (i = 0; (u16) i < 9; i++) {
        points = deepSeaDivers_RockPoints[i];
        for (j = 0; j < deepSeaDivers_RockPointNum[i]; j++) {
            cur = j;
            next = cur + 1;
            next = next < deepSeaDivers_RockPointNum[i] ? next : 0;
            if ((points[cur].x * 5.0 <= x && x < points[next].x * 5.0) || (x < points[cur].x * 5.0 && points[next].x * 5.0 <= x)) {
                dx = points[next].x - points[cur].x;
                if (dx != 0.0) {
                    ratio = (x - points[cur].x * 5.0) / (points[next].x - points[cur].x * 5.0);
                    height = points[cur].y * 5.0 + ratio * (points[next].y - points[cur].y) * 5.0;
                    if (dx >= 0.0f && height <= y) {
                        if (best < height) {
                            best = height;
                            found = 1;
                        }
                    }
                }
            }
        }
    }
    if (found != 0) {
        return best;
    }
    return -2000.0f;
}

typedef struct { s8 unk_00; s8 stat; char pad_02[2]; s16 radiusX; s16 radiusY; char pad_08[0x56]; s16 team; } TreasureHitWork;

// Number of the nearest free chest near a position, or -1.
s16 deepSeaDivers_TreasureFind(f32 x, f32 y, f32 width, f32 height) {
    s16 result = -1;
    f32 best = 999.0f;
    f64 dx;
    f64 dy;
    f32 dist;
    TreasureHitWork *work;
    omObjData *obj;
    s16 i;

    for (i = 0; i < deepSeaDivers_TreasureNum; i++) {
        obj = deepSeaDivers_TreasureObj[i];
        work = deepSeaDivers_WorkGet(deepSeaDivers_TreasureObj[i]);
        if (work->stat < 0 && work->team < 0) {
            dx = fabs(obj->trans.x - x);
            if (dx < work->radiusX + width) {
                dy = fabs(obj->trans.y - y);
                if (dy < work->radiusY + height) {
                    dist = dx + dy;
                    if (dist < best) {
                        best = dist;
                        result = i;
                    }
                }
            }
        }
    }
    return result;
}

typedef struct { char pad_00[4]; s16 radiusX; s16 radiusY; s16 state; } DiverPushWork;
typedef struct { omObjData *obj; s32 unk_04; } Entry_800FCF54;

// Pushes a diver out of the others.
void deepSeaDivers_DiverPush(omObjData *diverObj, f32 moveX, f32 moveY) {
    DiverPushWork *work;
    DiverPushWork *other;
    omObjData *otherObj;
    f32 radius;
    f32 otherRadius;
    f32 dx;
    f32 dy;
    f32 slideX;
    f32 slideY;
    f32 dist;
    f32 push;
    f32 x;
    f32 y;
    s16 i;

    slideX = slideY = 0.0f;
    work = (DiverPushWork *) deepSeaDivers_WorkGet(diverObj);
    if (work->radiusX > work->radiusY) {
        radius = work->radiusX;
    } else {
        radius = work->radiusY;
    }
    for (i = 0; i < *(s16 *) &deepSeaDivers_DiverNum; i++) {
        otherObj = (omObjData *) deepSeaDivers_TeamDiverObj[i].obj;
        other = (DiverPushWork *) deepSeaDivers_WorkGet(otherObj);
        if (diverObj != otherObj && other->state >= 0) {
            dx = otherObj->trans.x - diverObj->trans.x;
            dy = otherObj->trans.y - diverObj->trans.y;
            if (other->radiusX > other->radiusY) {
                otherRadius = other->radiusX;
            } else {
                otherRadius = other->radiusY;
            }
            dist = sqrtf(dx * dx + dy * dy);
            if (dist < radius + otherRadius) {
                if (dist != 0.0) {
                    dx /= dist;
                    dy /= dist;
                }
                push = radius + otherRadius - dist;
                x = diverObj->trans.x - dx * push;
                y = diverObj->trans.y - dy * push;
                if (dx == 0.0 || dy == 0.0) {
                    if (dx == 0.0) {
                        slideX = 0.0f;
                        slideY = -dy;
                    }
                    if (dy == 0.0) {
                        slideX = -dx;
                        slideY = 0.0f;
                    }
                } else {
                    slideX = dy;
                    slideY = -dx;
                    if (slideX * moveX + slideY * moveY < 0.0f) {
                        slideX = -slideX;
                        slideY = dx;
                    }
                }
                x += slideX * push * 0.5;
                y += slideY * push * 0.5;
                diverObj->trans.x = x;
                diverObj->trans.y = y;
            }
        }
    }
}

// Pushes the other boat away. Returns 1 when they touch.
s32 deepSeaDivers_BoatPush(omObjData *boatObj) {
    omObjData *other;
    s16 pushed;
    s16 i;
    f32 dist;

    pushed = 0;
    for (i = 0; i < deepSeaDivers_BoatNum[0]; i++) {
        other = deepSeaDivers_TeamObj[i].boat;
        if (boatObj != other) {
            dist = fabsf(other->trans.x - boatObj->trans.x);
            if (dist < 270.0) {
                if (other->trans.x < boatObj->trans.x) {
                    other->trans.x = other->trans.x - (270.0 - dist);
                    pushed = 1;
                    if (other->trans.x < -2000.0) {
                        other->trans.x = -2000.0f;
                        boatObj->trans.x = -1730.0f;
                    }
                } else {
                    other->trans.x = other->trans.x + (270.0 - dist);
                    pushed = 1;
                    if (other->trans.x > 2000.0) {
                        other->trans.x = 2000.0f;
                        boatObj->trans.x = 1730.0f;
                    }
                }
            }
        }
    }
    if (boatObj->trans.x < -2000.0) {
        boatObj->trans.x = -2000.0f;
    }
    if (boatObj->trans.x > 2000.0) {
        boatObj->trans.x = 2000.0f;
    }
    return pushed;
}

s32 deepSeaDivers_SprAnimLoad(s32 file) {
    s16 animNo;
    void *data;

    data = DataRead(file);
    animNo = SprAnimRead(data);
    DataClose(data);
    return animNo & 0xFF;
}

extern s16 deepSeaDivers_SurfaceAnim;
extern s16 deepSeaDivers_SurfaceSpr;

// Creates the sprites of the effects and of the water surface.
void deepSeaDivers_EffectInit(void) {
    s16 i;

    deepSeaDivers_EffectAnim[0] = deepSeaDivers_SprAnimLoad(0x160010);
    deepSeaDivers_EffectAnim[1] = deepSeaDivers_SprAnimLoad(33);
    deepSeaDivers_EffectAnim[2] = deepSeaDivers_SprAnimLoad(0x440008);
    deepSeaDivers_SurfaceAnim = deepSeaDivers_SprAnimLoad(0x440006);
    deepSeaDivers_SurfaceSpr = SprCreate(1, 0);
    SprAnimSet(deepSeaDivers_SurfaceSpr, 0, deepSeaDivers_SurfaceAnim, 0);
    SprAttrSet(deepSeaDivers_SurfaceSpr, 0, 0x4000);
    SprPosSet(deepSeaDivers_SurfaceSpr, 0, 160, 64);
    SprScaleSet(deepSeaDivers_SurfaceSpr, 0, 2.0f, 1.0f);
    for (i = 0; i < 64; i++) {
        deepSeaDivers_Effect[i].flags = 0;
        deepSeaDivers_Effect[i].type = 0;
        deepSeaDivers_Effect[i].group = SprCreate(1, 0);
        SprAttrReset(deepSeaDivers_Effect[i].group, 0, -1);
        SprAttrSet(deepSeaDivers_Effect[i].group, 0, 0xC000);
        deepSeaDivers_Effect[i].param = 0;
        deepSeaDivers_Effect[i].pos.x = 0.0f;
        deepSeaDivers_Effect[i].pos.y = 0.0f;
        deepSeaDivers_Effect[i].pos.z = 0.0f;
        deepSeaDivers_Effect[i].work[0] = deepSeaDivers_Effect[i].work[1] = deepSeaDivers_Effect[i].work[2] = deepSeaDivers_Effect[i].work[3] = 0;
        deepSeaDivers_Effect[i].unk24[0] = deepSeaDivers_Effect[i].unk24[1] = deepSeaDivers_Effect[i].unk24[2] = deepSeaDivers_Effect[i].unk24[3] = 0;
    }
}

// Starts an effect: 0 = bubble, 1 = splash, 2 = countdown, 3 = coin, 4 = diver can swim again.
s16 deepSeaDivers_EffectAdd(s16 type, f32 x, f32 y, f32 z, s16 param) {
    s16 i;

    for (i = 0; i < 64; i++) {
        if (deepSeaDivers_Effect[i].flags == 0) {
            deepSeaDivers_Effect[i].flags = 1;
            deepSeaDivers_Effect[i].type = type;
            deepSeaDivers_Effect[i].param = param;
            deepSeaDivers_Effect[i].pos.x = x;
            deepSeaDivers_Effect[i].pos.y = y;
            deepSeaDivers_Effect[i].pos.z = z;
            deepSeaDivers_Effect[i].scaleX = 1.0f;
            deepSeaDivers_Effect[i].scaleY = 1.0f;
            if (deepSeaDivers_Effect[i].group >= 0) {
                HuSprAlphaSet(deepSeaDivers_Effect[i].group, 0, 0x100);
                SprAttrReset(deepSeaDivers_Effect[i].group, 0, 0xFFFF);
                SprAttrSet(deepSeaDivers_Effect[i].group, 0, 0x1000);
                SprScaleSet(deepSeaDivers_Effect[i].group, 0, 1.0f, 1.0f);
                HuSprAnmModeSet(deepSeaDivers_Effect[i].group, 0, 1);
                SprPrioSet(deepSeaDivers_Effect[i].group, 0, 0x8000);
            }
            deepSeaDivers_Effect[i].work[0] = deepSeaDivers_Effect[i].work[1] = deepSeaDivers_Effect[i].work[2] = deepSeaDivers_Effect[i].work[3] = 0;
            deepSeaDivers_Effect[i].unk24[0] = deepSeaDivers_Effect[i].unk24[1] = deepSeaDivers_Effect[i].unk24[2] = deepSeaDivers_Effect[i].unk24[3] = 0;
            return i;
        }
    }
    return -1;
}

void deepSeaDivers_EffectEnd(s16 no) {
    deepSeaDivers_Effect[no].flags = 0;
    if (deepSeaDivers_Effect[no].group >= 0) {
        SprAttrSet(deepSeaDivers_Effect[no].group, 0, 0x8000);
    }
}

typedef struct { char pad_00[0x14]; f32 scaleX; f32 scaleY; char pad_1C[0x26]; s16 y; } SprData;
void *HuSprGet(s16, s32);
void SprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);
void SprPosPerspectiveSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);
void deepSeaDivers_EffectBubble(s16 arg0);
void deepSeaDivers_EffectSplash(s16 arg0);
void deepSeaDivers_EffectCount(s16 arg0);
void deepSeaDivers_EffectCoin(s16 arg0);
void deepSeaDivers_EffectRevive(s16 arg0);
// Runs all effects.
void deepSeaDivers_EffectMain(void) {
    Vec pos;
    Vec2f screen;
    SprData *spr;
    s16 i;

    omOutView(NULL);
    for (i = 0; i < 64; i++) {
        if (deepSeaDivers_Effect[i].flags == 0) {
            continue;
        }
        switch (deepSeaDivers_Effect[i].type) {
            case 0:
                deepSeaDivers_EffectBubble(i);
                break;
            case 1:
                deepSeaDivers_EffectSplash(i);
                break;
            case 2:
                deepSeaDivers_EffectCount(i);
                break;
            case 3:
                deepSeaDivers_EffectCoin(i);
                break;
            case 4:
                deepSeaDivers_EffectRevive(i);
                break;
        }
        if (deepSeaDivers_Effect[i].flags == 0) {
            continue;
        }
        if (deepSeaDivers_Effect[i].group < 0) {
            continue;
        }
        spr = HuSprGet(deepSeaDivers_Effect[i].group, 0);
        if ((s8) deepSeaDivers_Effect[i].flags < 0) {
            SprPos3DSet(deepSeaDivers_Effect[i].group, 0, 0, deepSeaDivers_Effect[i].pos.x, deepSeaDivers_Effect[i].pos.y, deepSeaDivers_Effect[i].pos.z);
        } else {
            SprPosPerspectiveSet(deepSeaDivers_Effect[i].group, 0, 0, deepSeaDivers_Effect[i].pos.x, deepSeaDivers_Effect[i].pos.y, deepSeaDivers_Effect[i].pos.z);
            spr->scaleX *= deepSeaDivers_Effect[i].scaleX * 4.0;
            spr->scaleY *= deepSeaDivers_Effect[i].scaleY * 4.0;
        }
    }
    spr = HuSprGet(deepSeaDivers_SurfaceSpr, 0);
    pos.x = 0.0f;
    pos.y = 625.0f;
    pos.z = 0.0f;
    Convert3DTo2D(0, &pos, &screen);
    spr->y = screen.y;
}
