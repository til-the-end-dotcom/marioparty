// Handcar Havoc: cameras, positions on the cars, the turning background and the sparks.
#include "common.h"
#include "HandcarHavoc.h"

// Has no effect: a loop over the controllers without anything in it.
void handcarHavoc_PadUnused(omObjData *obj) {
    s32 i;

    for (i = 0; i < gNumOfControllers; i++) {
    }
}

// Leaves the minigame.
void handcarHavoc_GameExit(void) {
    omOvlReturnEx(1);
}

// Works out both cameras from their angles and passes them on.
void handcarHavoc_CameraMain(omObjData *obj) {
    Vec3f eye;
    Vec3f center;
    Vec3f up;
    f32 rotX;
    f32 rotY;
    s32 i;

    for (i = 0; i < 2; i++) {
        rotX = CRotM[i].x;
        rotY = CRotM[i].y;
        eye.x = (sindf(rotY) * cosdf(rotX) * CZoomM[i]) + CenterM[i].x;
        eye.y = (-sindf(rotX) * CZoomM[i]) + CenterM[i].y;
        eye.z = (cosdf(rotY) * cosdf(rotX) * CZoomM[i]) + CenterM[i].z;
        center.x = CenterM[i].x;
        center.y = CenterM[i].y;
        center.z = CenterM[i].z;
        up.x = sindf(rotY) * sindf(rotX);
        up.y = cosdf(rotX);
        up.z = cosdf(rotY) * sindf(rotX);
        omOutViewData[i].x = eye.x;
        omOutViewData[i].z = eye.z;
        omOutViewData[i].angle = CRotM[i].y;
        omOutViewData[i].fov = gCameraList[i].fov;
        omOutViewData[i].far = 10000.0f;
        omOutViewData[i].near = 2000.0f;
        Hu3DCamSetPositionOrientation(i, &eye, &center, &up);
        Hu3DCamUpdateMtx(i);
    }
}

// Unused in the game: height of a face of the stage at a position.
f32 handcarHavoc_FaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face) {
    Vec n;
    Vec p;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 height;
    s16 *v = verts[face[1]];

    p.x = v[0];
    p.y = v[1];
    p.z = v[2];
    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &n);
    nx = n.x;
    ny = n.y;
    nz = n.z;
    if (ny != 0.0f) {
        height = y + (nx * (p.x - x) + ny * (p.y - y) + nz * (p.z - z)) / ny;
    } else {
        height = -100000.0f;
    }
    return height;
}

// Position of a player on a car.
void handcarHavoc_RiderPosGet(omObjData *obj, u16 side, Vec *out) {
    f32 mtx[4][4];
    f32 pos[4];
    f32 temp[4];
    HandcarWork *car = obj->data;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    f32 sinY;
    f32 cosY;
    s32 i;
    s32 j;

    pos[0] = 0.0f;
    pos[1] = 162.5f;
    pos[2] = car->riderOfs[side];
    pos[3] = 1.0f;
    sinY = sindf(car->rot[1]);
    cosY = cosdf(car->rot[1]);
    rotX = car->rot[0] + sinY * car->lean + sinY * car->tilt;
    rotY = car->rot[1];
    rotZ = car->rot[2] + cosY * car->lean + cosY * car->tilt;
    WRAP_ANGLE(rotX);
    WRAP_ANGLE(rotY);
    WRAP_ANGLE(rotZ);
    guMtxIdentF(mtx);
    MtxRotate(mtx, 0.0f, rotY, 0.0f);
    for (i = 0; i < 4; i++) {
        temp[i] = 0.0f;
        for (j = 0; j < 4; j++) {
            temp[i] += pos[j] * mtx[j][i];
        }
    }
    guMtxIdentF(mtx);
    MtxRotate(mtx, rotX, 0.0f, rotZ);
    for (i = 0; i < 4; i++) {
        pos[i] = 0.0f;
        for (j = 0; j < 4; j++) {
            pos[i] += temp[j] * mtx[j][i];
        }
    }
    out->x = obj->trans.x + pos[0];
    out->y = obj->trans.y + pos[1];
    out->z = obj->trans.z + pos[2];
}

// Positions of the wheels on one side.
void handcarHavoc_WheelPosGet(omObjData *obj, u16 side, Vec *out) {
    f32 mtx[4][4];
    f32 pos[4];
    f32 temp[4];
    // Unused in the game: written but never read. The ROM still has the stores.
    f32 wheelPos[2 * 3];
    HandcarWork *car = obj->data;
    f32 rotX = sindf(car->rot[1]) + car->rot[0];
    f32 rotY = car->rot[1];
    f32 rotZ = cosdf(rotY) + car->rot[2];
    s32 i;
    s32 j;
    s32 k;

    WRAP_ANGLE(rotX);
    WRAP_ANGLE(rotY);
    WRAP_ANGLE(rotZ);
    for (k = 0; k < 2; k++) {
        pos[0] = handcarHavoc_WheelPos[side * 2 + k].x;
        pos[1] = handcarHavoc_WheelPos[side * 2 + k].y;
        pos[2] = handcarHavoc_WheelPos[side * 2 + k].z;
        pos[3] = 1.0f;
        guMtxIdentF(mtx);
        MtxRotate(mtx, 0.0f, rotY, 0.0f);
        for (i = 0; i < 4; i++) {
            temp[i] = 0.0f;
            for (j = 0; j < 4; j++) {
                temp[i] += pos[j] * mtx[j][i];
            }
        }
        guMtxIdentF(mtx);
        MtxRotate(mtx, rotX, 0.0f, rotZ);
        for (i = 0; i < 4; i++) {
            pos[i] = 0.0f;
            for (j = 0; j < 4; j++) {
                pos[i] += temp[j] * mtx[j][i];
            }
        }
        wheelPos[k * 3] = out[k].x = obj->trans.x + pos[0];
        wheelPos[k * 3 + 1] = out[k].y = obj->trans.y + pos[1];
        wheelPos[k * 3 + 2] = out[k].z = obj->trans.z + pos[2];
    }
}

// Moves the wheels and the lever of a car, and the players with it.
void handcarHavoc_CarMotionMain(omObjData *obj) {
    HandcarWork *car = obj->data;
    f32 step;
    s16 lever;
    u16 value;

    step = __builtin_fabs(car->speed) / 20.0;
    handcarHavoc_MotionSwing(obj->model[0], car->motionDir[0], step);
    step = car->pump;
    value = obj->model[1];
    lever = value;
    value = handcarHavoc_MotionSwing(lever, car->motionDir[1], step);
    car->motionDir[1] = value;
    car->motionDir[2] = handcarHavoc_MotionSwing(obj->model[2], car->motionDir[2], step);
    HmfModelData[obj->model[3]].motionTime = 18.0f - HmfModelData[lever].motionTime;
    HmfModelData[obj->model[4]].motionTime = HmfModelData[lever].motionTime;
}

// Lets a motion run forwards and backwards.
u16 handcarHavoc_MotionSwing(s16 model, u16 dir, f32 step) {
    f32 end = Hu3DModelMotionMaxTimeGet(model);

    if (dir) {
        HmfModelData[model].motionTime -= step;
        if (Hu3DMotionTimeGet(model) <= 0.0f) {
            dir = 0;
            HmfModelData[model].motionTime = __builtin_fabsf(Hu3DMotionTimeGet(model));
        }
    } else {
        HmfModelData[model].motionTime += step;
        if (Hu3DMotionTimeGet(model) >= end) {
            dir = 1;
            HmfModelData[model].motionTime = end + (end - Hu3DMotionTimeGet(model));
        }
    }
    return dir;
}

// Gets the memory for drawing the background.
void handcarHavoc_BgInit(void) {
    s32 i;

    for (i = 0; i < Hu3DBufNum; i++) {
        handcarHavoc_BgGfx[i] = HuMemAllocTag(0x1F40, 0x7918);
    }
    handcarHavoc_BgModel = Hu3DDisplayListModelCreate(0x680, (s32) handcarHavoc_BgGfx[Hu3DBufNo], 0);
}

// Sets a background layer to a sprite: its size and the number of its 40 by 40 pieces.
void handcarHavoc_BgLayerInit(u16 sprNo, BgLayer *layer, f32 x, f32 y) {
    s32 spr;

    spr = HuSprGet((s16) sprNo, 0);
    layer->sprNo = sprNo;
    layer->scaleX = 0x400;
    layer->scaleY = 0x400;
    layer->width = ((u16 *) ((void **) spr)[0x13])[0xA];
    layer->height = ((u16 *) ((void **) spr)[0x13])[0xB];
    layer->colNum = layer->width / 40;
    layer->rowNum = layer->height / 40;
    if (layer->width % 40) {
        layer->colNum++;
    }
    if (layer->height % 40) {
        layer->rowNum++;
    }
    layer->x = x;
    layer->y = y;
    layer->angle = layer->unk_24 = layer->angleSpeed = layer->unk_2C = 0.0f;
}

// Makes the drawing commands of the background for both halves of the screen.
void handcarHavoc_BgDraw(BgLayer *layers) {
    s32 i;
    s32 j;
    s32 k;
    s32 *image;
    BgLayer *layer;
    Gfx *gfx;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 stride;
    s16 w;
    s16 h;
    s16 col0;
    s16 row0;
    s16 col;
    f32 sx;
    f32 sy;
    f32 ofsX;
    f32 ofsY;
    f32 x;
    f32 y;
    f32 xx;

    gfx = (Gfx *) handcarHavoc_BgGfx[Hu3DBufNo];
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    gDPSetDepthSource(gfx++, G_ZS_PRIM);
    gDPSetPrimDepth(gfx++, -1, -1);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_POINT);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    for (i = 0; i < 2; i++) {
        layer = &layers[i];
        image = (s32 *) HuSprGet(layer->sprNo, 0);
        gDPLoadTLUT_pal256(gfx++, ((s32 *) image[0x13])[3]);
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        x0 = layer->x0;
        y0 = layer->y0;
        x1 = layer->x1;
        y1 = layer->y1;
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, x0, y0, x1, y1);
        stride = layer->width;
        sx = 1024.0f / layer->scaleX;
        sy = 1024.0f / layer->scaleY;
        ofsX = layer->x;
        ofsY = layer->y;
        w = sx * 40.0f;
        h = sy * 40.0f;
        col0 = layer->colNum - ofsX / w - 1.0f;
        row0 = layer->rowNum - ofsY / h - 1.0f;
        if (col0 < 0) {
            col0 = layer->colNum + col0;
        }
        if (col0 >= layer->colNum) {
            col0 -= layer->colNum;
        }
        if (row0 < 0) {
            row0 = layer->rowNum + row0;
        }
        if (row0 >= layer->rowNum) {
            row0 -= layer->rowNum;
        }
        for (j = 0; j < layer->rowNum; j++) {
            col = col0;
            x = fmod(ofsX, w) - w + x0;
            y = ofsY + y0 + j * h;
            for (k = 0; k < layer->colNum + 1; k++) {
                xx = x + k * w;
                gDPLoadTextureTile(gfx++, ((s32 *) image[0x13])[2] + col * 40 + j * ((stride * 5) << 3), G_IM_FMT_CI, G_IM_SIZ_8b, stride, 0, 0, 0, 40, 40, 0, 0, 0, 0, 0, 0, 0);
                gSPScisTextureRectangle(gfx++, xx * 4.0f, (s16) (y * 4.0f), (xx + w) * 4.0f, (y + h - 1.0f) * 4.0f, 0, 0, 0, layer->scaleX, layer->scaleY);
                col++;
                if (col >= layer->colNum) {
                    col -= layer->colNum;
                }
            }
        }
    }
    gDPPipeSync(gfx++);
    gDPSetDepthSource(gfx++, G_ZS_PIXEL);
    gSPEndDisplayList(gfx++);
}

// Gets the memory for the sparks of a car.
void handcarHavoc_SparkInit(s32 team) {
    Vtx *vtx;
    s32 size;
    u16 camera;
    s32 i;
    s32 j;
    s32 k;

    if (team == 0) {
        size = 0x684;
        camera = 1;
    } else {
        size = 0x684;
        camera = 2;
    }
    for (i = 0; i < 0xC; i++) {
        for (j = 0; j < Hu3DBufNum; j++) {
            handcarHavoc_SparkVtx[team][i][j] = HuMemAllocTag(0xC0, 0x7918);
            handcarHavoc_SparkGfx[team][i][j] = HuMemAllocTag(0x190, 0x7918);
            vtx = handcarHavoc_SparkVtx[team][i][j];
            for (k = 0; k < 4; k++) {
                vtx->v.ob[0] = 0;
                vtx->v.ob[1] = 0;
                vtx->v.ob[2] = 0;
                vtx->v.cn[0] = 0xFF;
                vtx->v.cn[1] = 0xFF;
                vtx->v.cn[2] = 0;
                vtx->v.cn[3] = 0xFF;
                vtx++;
                vtx->v.cn[0] = 0xFF;
                vtx->v.cn[1] = 0xFF;
                vtx->v.cn[2] = 0xFF;
                vtx->v.cn[3] = 0xFF;
                vtx++;
                vtx->v.cn[0] = 0xFF;
                vtx->v.cn[1] = 0xFF;
                vtx->v.cn[2] = 0x96;
                vtx->v.cn[3] = 0xFF;
                vtx++;
            }
        }
        handcarHavoc_SparkModel[team][i] = Hu3DDisplayListModelCreate(size, (s32) handcarHavoc_SparkGfx[team][i][Hu3DBufNo], 4);
        Hu3DModelCameraSet(handcarHavoc_SparkModel[team][i], (s16) camera);
    }
    for (j = 0; j < 0xC; j++) {
        handcarHavoc_Sparks[team][j].isActive = 0;
        for (i = 0; i < Hu3DBufNum; i++) {
            handcarHavoc_SparkGfxMake(team, j, i);
        }
    }
}

// Makes the drawing commands of a spark.
void handcarHavoc_SparkGfxMake(s32 team, s32 no, s32 buffer) {
    Gfx *gfx;
    s32 i;

    gfx = handcarHavoc_SparkGfx[team][no][buffer];
    if (handcarHavoc_Sparks[team][no].isActive == 1) {
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_1CYCLE);
        gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
        gSPTexture(gfx++, 0, 0x8000, 0, 0, 0);
        gSPVertex(gfx++, handcarHavoc_SparkVtx[team][no][buffer], 12, 0);
        for (i = 0; i < 0xC; i += 3) {
            gSP1Triangle(gfx++, i, i + 1, i + 2, 0);
        }
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
}

// Starts a spark.
s16 handcarHavoc_SparkAdd(s32 team, u16 side, u16 wheel) {
    HandcarSpark *spark;
    f32 angleX;
    f32 angleY;
    f32 radius;
    f32 endAngle;
    u16 kind;
    s32 no;
    s32 i;

    kind = side * 2 + wheel;
    for (no = 0; no < 12; no++) {
        if (handcarHavoc_Sparks[team][no].isActive == 0) {
            break;
        }
    }
    if (no == 12) {
        return -1;
    }
    spark = &handcarHavoc_Sparks[team][no];
    spark->isActive = 1;
    spark->time = 4;
    spark->side = side;
    spark->wheel = wheel;
    Hu3DModelAttrChange(handcarHavoc_SparkModel[team][no], HU3D_ATTR_DISPOFF, 0);
    for (i = 0; i < 4; i++) {
        angleY = rand8() % 5 + 3;
        switch (kind) {
            case 0:
                angleX = -5 - rand8() % 31;
                break;
            case 1:
                angleX = -(rand8() % 36) + 5;
                break;
            case 2:
                angleX = rand8() % 31 + 5;
                break;
            case 3:
                angleX = rand8() % 36 - 5;
                break;
        }
        radius = handcarHavoc_SparkRadius[i];
        spark->points[i][1].x = sindf(angleX) * radius;
        spark->points[i][1].y = sindf(angleY) * radius;
        spark->points[i][1].z = cosdf(angleX) * radius;
        endAngle = angleX + 1.0f;
        spark->points[i][2].x = sindf(endAngle) * radius;
        spark->points[i][2].y = sindf(angleY) * radius;
        spark->points[i][2].z = cosdf(endAngle) * radius;
    }
    return handcarHavoc_SparkModel[team][no];
}

// Moves the sparks of a car.
void handcarHavoc_SparkMain(HandcarWork *car) {
    HandcarSpark *spark;

    Vtx *vtx;
    u16 team;
    s32 i;
    s32 j;
    u16 isActive = 0;

    team = car->team;
    for (i = 0; i < 12; i++) {
        *HmfModelData[handcarHavoc_SparkModel[team][i]].hmf->dispList = handcarHavoc_SparkGfx[team][i][Hu3DBufNo];
        spark = &handcarHavoc_Sparks[team][i];
        if (spark->isActive != 0) {
            isActive = 1;
            vtx = handcarHavoc_SparkVtx[team][i][Hu3DBufNo];

            for (j = 0; j < 4; j++) {
                Vec *point = spark->points[j];

                vtx++;
                vtx->v.ob[0] = point[1].x;
                vtx->v.ob[1] = point[1].y;
                vtx->v.ob[2] = point[1].z;
                vtx++;
                vtx->v.ob[0] = point[2].x;
                vtx->v.ob[1] = point[2].y;
                vtx->v.ob[2] = point[2].z;
                vtx++;
            }
            handcarHavoc_SparkGfxMake(team, i, Hu3DBufNo);
            if (--spark->time == 0) {
                spark->isActive = 0;
                Hu3DModelAttrChange(handcarHavoc_SparkModel[team][i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                car->sparkNum[spark->side][spark->wheel]--;
            }
        }
    }
    if (isActive == 1) {
        if (car->isSparkSe == 0) {
            car->sparkSe = HuAudFXPlayPlayerChecked(car->team + 0x340, car->team + 2);
            car->isSparkSe = 1;
        }
    } else if (car->isSparkSe == 1) {
        HuAudFXStop(car->sparkSe);
        car->isSparkSe = 0;
    }
}
