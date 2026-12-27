// Treasure Divers: camera, work data, the shape of the rocks, collisions, and the list of effects.
#include "common.h"
#include "TreasureDivers.h"

// Sets the camera.
void treasureDivers_CameraInit(void) {
    CZoom = 2194.856f;
    CRot.x = 2.92490005f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 800.0f;
    Center.z = -72.0f;
}

// Gives a diver or a chest its work data.
DiverNewWork *treasureDivers_WorkCreate(omObjData *obj) {
    DiverNewWork *work = ((DiverNewWork **)treasureDivers_Works)[treasureDivers_WorkCount] = HuMemDirectMalloc(sizeof(DiverNewWork));

    obj->work[0] = (u32)work >> 24;
    obj->work[1] = (u32)work >> 16;
    obj->work[2] = (u32)work >> 8;
    obj->work[3] = (u32)work;
    work->attr = 0;
    work->flags = 0;
    work->mode = 0;
    work->workNo = treasureDivers_WorkCount;
    work->pos.x = work->pos.y = work->pos.z = 0.0f;
    work->unk18.x = work->unk18.y = work->unk18.z = 0.0f;
    work->unk24.x = work->unk24.y = work->unk24.z = 0.0f;
    work->unk3C[0] = work->unk3C[1] = work->unk3C[2] = work->unk3C[3] = 0;
    work->unk44[0] = work->unk44[1] = work->unk44[2] = work->unk44[3] = 0;
    work->unk4C[0] = work->unk4C[1] = work->unk4C[2] = work->unk4C[3] = 0;
    work->unk54[0] = work->unk54[1] = work->unk54[2] = work->unk54[3] = 0;
    treasureDivers_WorkCount++;
    return work;
}

// Frees all work data.
void treasureDivers_WorkFree(void) {
    s16 i;

    for (i = 0; i < treasureDivers_WorkCount; i++) {
        if (treasureDivers_Works[i] != 0) {
            HuMemDirectFree((void *)treasureDivers_Works[i]);
        }
    }
}

// Returns the work data of an object. The pointer is kept in the four work bytes.
DiverWorkData *treasureDivers_WorkGet(omObjData *obj) {
    return (DiverWorkData *)((obj->work[0] << 24) | (obj->work[1] << 16) | (obj->work[2] << 8) | obj->work[3]);
}

// Returns a random number from 0 to 65535.
u32 treasureDivers_Rand16(void) {
    return rand16();
}

// Inverts a matrix in its own place.
void treasureDivers_MtxInvert(f32 (*m)[4]) {
    f32 pivot;
    f32 factor;
    s32 i;
    s32 j;
    s32 k;

    for (k = 0; k < 4; k++) {
        pivot = m[k][k];
        for (j = 0; j < 4; j++) {
            if (pivot != 0.0f) {
                m[k][j] /= pivot;
            } else {
                m[k][j] = 0.0f;
            }
        }
        if (pivot != 0.0f) {
            m[k][k] = 1.0f / pivot;
        } else {
            m[k][k] = 0.0f;
        }
        for (i = 0; i < 4; i++) {
            if (i != k) {
                factor = m[i][k];
                for (j = 0; j < 4; j++) {
                    if (j != k) {
                        m[i][j] -= factor * m[k][j];
                    } else if (pivot != 0.0f) {
                        m[i][j] = -factor / pivot;
                    } else {
                        m[i][j] = 0.0f;
                    }
                }
            }
        }
    }
}

// Turns a place in the world into a place on the screen.
void treasureDivers_ScreenPosGet(Vec *pos, Vec2f *out) {
    f32 mf[4][4];
    f32 w;
    f32 z;

    guTranslateF(mf, pos->x, pos->y, pos->z);
    guMtxCatF(mf, treasureDivers_ViewMtx, mf);
    w = mf[3][2] * treasureDivers_ViewTan;
    z = __builtin_fabsf(w);
    if (z != 0.0) {
        out->x = mf[3][0] * 160.0f / z / 1.3333334f;
        out->y = -mf[3][1] * 120.0f / z;
    }
}

// Turns a place on the screen, counted from the middle, into a place in the world.
void treasureDivers_WorldPosGet(f32 x, f32 y, f32 z, Vec *out) {
    f32 mtx[4][4];
    f32 d;
    f32 s;

    d = z + treasureDivers_ViewMtxZ;
    s = __builtin_fabsf(d * treasureDivers_ViewTan);
    x = 2.0f * x * s * 1.3333334f;
    guTranslateF(mtx, x / 320.0f, -(2.0f * y * s / 240.0f), d);
    guMtxCatF(mtx, treasureDivers_ViewMtxInv, mtx);
    out->x = mtx[3][0];
    out->y = mtx[3][1];
    out->z = mtx[3][2];
}

// Keeps a position in the picture.
void treasureDivers_PosLimit(s32 unused, f32 *x, f32 *y, f32 *z) {
    if (*x < -144.0f) {
        *x = -144.0f;
    }
    if (*x > 144.0f) {
        *x = 144.0f;
    }
    if (*y < -48.0) {
        *y = -48.0f;
    }
    if (*y > 104.0) {
        *y = 104.0f;
    }
}

// Reads the points and the lines of the rocks from a file.
void treasureDivers_RockInit(RockFile *file) {
    u8 *data = (u8 *) file;
    u8 *p;
    s16 *point;
    u8 *line;
    s32 pointOfs;
    s32 lineOfs;
    s16 i;

    pointOfs = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
    lineOfs = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
    p = data + pointOfs;
    treasureDivers_RockPointNum = (p[0] << 8) + p[1];
    p += 2;
    treasureDivers_RockPoints = HuMemDirectMalloc(treasureDivers_RockPointNum * 4);
    point = (s16 *) treasureDivers_RockPoints;
    for (i = 0; i < treasureDivers_RockPointNum; i++, point += 2) {
        point[0] = (p[0] << 8) + p[1] - 0xA0;
        p += 2;
        point[1] = (p[0] << 8) + p[1] - 0x78;
        p += 2;
    }
    p = data + lineOfs;
    treasureDivers_RockLineNum = (p[0] << 8) + p[1];
    p += 2;
    line = HuMemDirectMalloc(treasureDivers_RockLineNum);
    treasureDivers_RockLines = (void *) line;
    for (i = 0; i < treasureDivers_RockLineNum; i++) {
        *line++ = *p++;
    }
}

// Frees the points and the lines of the rocks.
void treasureDivers_RockFree(void) {
    HuMemDirectFree(treasureDivers_RockPoints);
    HuMemDirectFree(treasureDivers_RockLines);
}

// Pushes a circle out of the rocks.
s32 treasureDivers_RockPush(f32 *posX, f32 *posY, s16 radius) {
    Vec2f hits[256];
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 ex;
    f32 ey;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 t0;
    f32 t1;
    f32 px;
    f32 py;
    f32 len;
    s16 i;
    s16 hitNum;
    s8 prev;
    s8 cur;

    hitNum = 0;
    x = *posX;
    y = *posY;
    i = 0;
    prev = ((s8 *) treasureDivers_RockLines)[i++];
    while (i < treasureDivers_RockLineNum) {
        cur = ((s8 *) treasureDivers_RockLines)[i++];
        if ((prev >= 0) & (cur >= 0)) {
            dx = ((s16 (*)[2]) treasureDivers_RockPoints)[cur][0] - ((s16 (*)[2]) treasureDivers_RockPoints)[prev][0];
            dy = ((s16 (*)[2]) treasureDivers_RockPoints)[cur][1] - ((s16 (*)[2]) treasureDivers_RockPoints)[prev][1];
            ex = ((s16 (*)[2]) treasureDivers_RockPoints)[prev][0] - x;
            ey = ((s16 (*)[2]) treasureDivers_RockPoints)[prev][1] - y;
            a = dx * dx + dy * dy;
            b = 2.0f * (dx * ex + dy * ey);
            c = -(radius * radius) + ex * ex + ey * ey;
            d = b * b - 4.0 * a * c;
            if (d > 0.0f) {
                d = sqrtf(d);
                t0 = (-b - d) / (2.0f * a);
                t1 = (-b + d) / (2.0f * a);
                if (t0 >= 0.0 && t0 <= 1.0) {
                    hits[hitNum].x = ((s16 (*)[2]) treasureDivers_RockPoints)[prev][0] + t0 * dx;
                    hits[hitNum].y = ((s16 (*)[2]) treasureDivers_RockPoints)[prev][1] + t0 * dy;
                    hitNum++;
                }
                if (t1 >= 0.0 && t1 <= 1.0) {
                    hits[hitNum].x = ((s16 (*)[2]) treasureDivers_RockPoints)[prev][0] + t1 * dx;
                    hits[hitNum].y = ((s16 (*)[2]) treasureDivers_RockPoints)[prev][1] + t1 * dy;
                    hitNum++;
                }
            }
        }
        prev = cur;
    }
    if (hitNum >= 2) {
        dx = dy = 0.0f;
        for (i = 0; i < hitNum; i++) {
            dx += hits[i].x;
            dy += hits[i].y;
        }
        dx /= hitNum;
        dy /= hitNum;
        px = hits[0].x;
        py = hits[0].y;
        a = b = 0.0f;
        for (i = 0; i < hitNum - 1; i++) {
            ex = hits[i + 1].y - py;
            ey = -(hits[i + 1].x - px);
            len = sqrtf(ex * ex + ey * ey);
            if (len != 0.0) {
                ex /= len;
                ey /= len;
                a += ex;
                b += ey;
            }
            px = hits[i + 1].x;
            py = hits[i + 1].y;
        }
        len = sqrtf(a * a + b * b);
        if (len != 0.0) {
            a /= len;
            b /= len;
            *posX = dx + a * radius;
            *posY = dy + b * radius;
        }
    }
    return 0;
}

// Returns the height of the bottom at a place.
s32 treasureDivers_FloorHeightGet(f32 x) {
    s16 *nextPoint;
    s16 *point;
    s8 cur;
    s8 next;
    s16 i;
    s32 n;
    f32 t;

    n = 1;
    cur = ((s8 *) treasureDivers_RockLines)[0];
    for (i = n; i < treasureDivers_RockLineNum;) {
        next = ((s8 *) treasureDivers_RockLines)[i++];
        if (cur >= 0 && next >= 0) {
            if ((((s16 (*)[2]) treasureDivers_RockPoints)[cur][0] <= x && x < ((s16 (*)[2]) treasureDivers_RockPoints)[next][0]) || (x < ((s16 (*)[2]) treasureDivers_RockPoints)[cur][0] && ((s16 (*)[2]) treasureDivers_RockPoints)[next][0] <= x)) {
                nextPoint = ((s16 (*)[2]) treasureDivers_RockPoints)[next];
                point = ((s16 (*)[2]) treasureDivers_RockPoints)[cur];
                if (nextPoint[0] != point[0]) {
                    t = (x - point[0]) / (nextPoint[0] - point[0]);
                    return (s16) (point[1] + t * (nextPoint[1] - point[1]));
                }
            }
        }
        cur = next;
    }
    return 0x68;
}

// Returns the number of the nearest free chest that is touched, or -1.
s32 treasureDivers_ChestFind(f32 x, f32 y, f32 width, f32 height) {
    s16 *chest;
    f32 best;
    f32 d;
    f64 dx;
    f64 dy;
    s16 i;
    s16 no;

    no = -1;
    best = 999.0f;
    for (i = 0; i < treasureDivers_ChestNum; i++) {
        chest = (s16 *) treasureDivers_WorkGet(treasureDivers_ChestObjs[i]);
        if (((s8 *) chest)[1] < 0) {
            if (((DiverWorkData *) chest)->work[3][1] < 0) {
                dx = fabs(((f32 *) chest)[3] - x);
                if (dx < chest[2] + width) {
                    dy = fabs(((f32 *) chest)[4] - y);
                    if (dy < chest[3] + height) {
                        d = dx + dy;
                        if (d < best) {
                            best = d;
                            no = i;
                        }
                    }
                }
            }
        }
    }
    return no;
}

// Returns the number and the type of the thing that hurts the diver, or -1.
s32 treasureDivers_DiverHurtCheck(DiverWork *diver) {
    s16 i;

    for (i = 0; i < 3; i++) {
        if (((s8 *) diver)[1] < 0 && fabs(treasureDivers_Hazards[i].screenX - diver->x) < diver->width + treasureDivers_Hazards[i].width && fabs(treasureDivers_Hazards[i].screenY - diver->y) < diver->height + treasureDivers_Hazards[i].height) {
            return (s16) (i | (treasureDivers_Hazards[i].type << 8));
        }
    }
    return -1;
}

// A chest that sinks onto one of the dangerous things slides off to a side. Returns -1 if it touches nothing.
s32 treasureDivers_ChestSlide(DiverWork *chest, f32 stepY) {
    s16 i;

    for (i = 0; i < 3; i++) {
        if (((s8 *) chest)[1] < 0 && fabs(treasureDivers_Hazards[i].screenX - chest->x) < chest->width + treasureDivers_Hazards[i].width && chest->y - stepY <= treasureDivers_Hazards[i].oldScreenY - treasureDivers_Hazards[i].height && treasureDivers_Hazards[i].screenY - treasureDivers_Hazards[i].height < chest->y) {
            chest->y = treasureDivers_Hazards[i].screenY - treasureDivers_Hazards[i].height;
            if (chest->velX == 0.0) {
                if (chest->velX < treasureDivers_Hazards[i].screenX) {
                    chest->velX = -1.0f;
                } else {
                    chest->velX = 1.0f;
                }
            }
            return (s16) (i | (treasureDivers_Hazards[i].type << 8));
        }
    }
    return -1;
}

// Pushes a diver away from the other divers.
void treasureDivers_DiverPush(DiverWork *diver, f32 stepX, f32 stepY) {
    DiverWork *other;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 d;
    f32 vx;
    f32 vz;
    f32 x;
    f32 z;
    f32 r;
    f32 otherR;
    s16 i;

    vz = 0.0f;
    vx = 0.0f;
    if (diver->width > diver->height) {
                r = diver->width;
            } else {
                r = diver->height;
            }
    for (i = 0; i < MgPlayerNum; i++) {
        other = (DiverWork *) treasureDivers_WorkGet(MgPlayerObjs[i]);
        if ((other != diver) && (other->mode >= 0)) {
            dx = other->x - diver->x;
            dz = other->y - diver->y;
            if (other->width > other->height) {
                otherR = other->width;
            } else {
                otherR = other->height;
            }
            dist = sqrtf((dx * dx) + (dz * dz));
            if (dist < (r + otherR)) {
                if (dist != 0.0) {
                    dx /= dist;
                    dz /= dist;
                }
                d = (r + otherR) - dist;
                x = diver->x - (dx * d);
                z = diver->y - (dz * d);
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
                    if (((vx * stepX) + (vz * stepY)) < 0.0f) {
                        vx = -vx;
                        vz = -vz;
                    }
                }
                x += (vx * d) * 0.5;
                z += (vz * d) * 0.5;
                diver->x = x;
                diver->y = z;
            }
        }
    }
}

// Loads a picture file.
s16 treasureDivers_SprAnimLoad(s32 dirAndFile) {
    void *data = DataRead(dirAndFile);
    u8 anim = SprAnimRead(data);

    DataClose(data);
    return anim;
}

// Loads the pictures, and creates the sprites of the effects and of the front picture.
void treasureDivers_EffectInit(void) {
    s16 i;
    s16 frontAnim;
    s16 group;
    void **animData;
    s16 *image;

    treasureDivers_EffectAnims[0] = treasureDivers_SprAnimLoad(0x160010);
    treasureDivers_EffectAnims[1] = treasureDivers_SprAnimLoad(0x21);
    treasureDivers_EffectAnims[2] = treasureDivers_SprAnimLoad(0x440008);
    animData = (void **) SprAnimGet(treasureDivers_EffectAnims[1]);
    image = animData[0];
    for (i = 0; i < ((u16 *) animData)[8]; i++, image += 6) {
        image[4] = image[5] = 0x10;
    }
    frontAnim = treasureDivers_SprAnimLoad(0x160011);
    group = SprCreate(1, 0);
    SprAnimSet(group, 0, frontAnim, 0);
    SprAttrSet(group, 0, 0x4000);
    SprPosSet(group, 0, 0xA0, 0x78);
    SprScaleSet(group, 0, 2.0f, 1.0f);
    for (i = 0; i < 0x40; i++) {
        treasureDivers_Effects[i].flags = 0;
        treasureDivers_Effects[i].type = 0;
        treasureDivers_Effects[i].group = SprCreate(1, 0);
        SprAttrReset(treasureDivers_Effects[i].group, 0, -1);
        SprAttrSet(treasureDivers_Effects[i].group, 0, 0xC000);
        treasureDivers_Effects[i].unk06 = 0;
        treasureDivers_Effects[i].pos.x = 0.0f;
        treasureDivers_Effects[i].pos.y = 0.0f;
        treasureDivers_Effects[i].work[0] = treasureDivers_Effects[i].work[1] = treasureDivers_Effects[i].work[2] = treasureDivers_Effects[i].work[3] = 0;
        treasureDivers_Effects[i].unk18[0] = treasureDivers_Effects[i].unk18[1] = treasureDivers_Effects[i].unk18[2] = treasureDivers_Effects[i].unk18[3] = 0;
    }
}

// Starts an effect. Returns its number, or -1 if none is free.
s32 treasureDivers_EffectAdd(s32 type, f32 x, f32 y, s32 param) {
    s16 i;

    for (i = 0; i < 0x40; i++) {
        if (treasureDivers_Effects[i].flags == 0) {
            treasureDivers_Effects[i].flags = 1;
            treasureDivers_Effects[i].type = type;
            treasureDivers_Effects[i].unk06 = param;
            treasureDivers_Effects[i].pos.x = x;
            treasureDivers_Effects[i].pos.y = y;
            if (treasureDivers_Effects[i].group >= 0) {
                HuSprAlphaSet(treasureDivers_Effects[i].group, 0, 0x100);
                SprAttrReset(treasureDivers_Effects[i].group, 0, 0xFFFF);
                SprAttrSet(treasureDivers_Effects[i].group, 0, 0x1000);
                SprScaleSet(treasureDivers_Effects[i].group, 0, 1.0f, 1.0f);
                HuSprAnmModeSet(treasureDivers_Effects[i].group, 0, 1);
            }
            treasureDivers_Effects[i].work[0] = treasureDivers_Effects[i].work[1] = treasureDivers_Effects[i].work[2] = treasureDivers_Effects[i].work[3] = 0;
            treasureDivers_Effects[i].unk18[0] = treasureDivers_Effects[i].unk18[1] = treasureDivers_Effects[i].unk18[2] = treasureDivers_Effects[i].unk18[3] = 0;
            return i;
        }
    }
    return -1;
}

// Ends an effect.
void treasureDivers_EffectEnd(s16 no) {
    s16 group;

    treasureDivers_Effects[no].flags = 0;
    group = treasureDivers_Effects[no].group;
    if (group >= 0) {
        SprAttrSet(group, 0, 0x8000);
    }
}

// Runs all effects.
void treasureDivers_EffectMain(void) {
    s16 i;

    for (i = 0; i < 0x40; i++) {
        if (treasureDivers_Effects[i].flags != 0) {
            switch (treasureDivers_Effects[i].type) {
            case 0:
                treasureDivers_EffectBubble(i);
                break;
            case 1:
                treasureDivers_EffectSplash(i);
                break;
            case 2:
                treasureDivers_EffectPicture(i);
                break;
            case 3:
                treasureDivers_EffectCountdown(i);
                break;
            case 4:
                treasureDivers_EffectCoin(i);
                break;
            case 5:
                treasureDivers_EffectRecover(i);
                break;
            }
            if (treasureDivers_Effects[i].flags != 0 && treasureDivers_Effects[i].group >= 0) {
                SprPosSet(treasureDivers_Effects[i].group, 0, treasureDivers_Effects[i].pos.x + 160.0, treasureDivers_Effects[i].pos.y + 120.0);
            }
        }
    }
}
