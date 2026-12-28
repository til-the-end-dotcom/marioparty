// Cast Aways: the fishing lines, hit checks, baked motions and the camera.

#include "CastAways.h"

f32 castAways_ItemRadiusTbl[] = { 64.0f, 64.0f, 64.0f, 0.0f };
char castAways_LongRodLineName[] = "c000_049_long-Lure-Line";
char castAways_ShortRodLineName[] = "Lure-Line_2";
char castAways_WaterTexName[] = "57mt006_DEF";
char castAways_WaterObjName[] = "57m_006-grid12";
char castAways_HandHookName[] = "item_hook";

// Unused in the game.
void castAways_CameraSet(f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    gCameraList->fov = fov;
}

typedef struct M201LineModel {
               s16 model;
               u8 r;
               u8 g;
               u8 b;
               char unk05[3];
               void *vtxBuf[8];
               void *gfxBuf[8];
} M201LineModel;
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);

// Creates a line in this color, with a display list for each frame buffer.
M201LineModel *castAways_CreateLineModel(s32 r, s32 g, s32 b) {
    M201LineModel *line;
    s16 i;

    line = HuMemAlloc(sizeof(M201LineModel));
    line->model = Hu3DDisplayListModelCreate(0x1080, NULL, 4);
    for (i = 0; i < Hu3DBufNum; i++) {
        line->vtxBuf[i] = HuMemAlloc(336);
        line->gfxBuf[i] = HuMemAlloc(336);
    }
    line->r = r;
    line->g = g;
    line->b = b;
    return line;
}

// Builds the display list with a line through all points.
void castAways_DrawLine(M201LineModel *line, Vec *point, u16 count) {
    Vtx *vtx;
    Gfx *gfx;
    s16 i;

    if (line != NULL) {
        vtx = line->vtxBuf[Hu3DBufNo];
        gfx = line->gfxBuf[Hu3DBufNo];
        *(Gfx **)HmfModelData[line->model].hmf->dispList = gfx;
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFE793C);
        gDPSetRenderMode(gfx++, 0x503178, 0);
        gSPVertex(gfx++, osVirtualToPhysical(vtx), count + 1, 0);
        vtx->v.ob[0] = point->x;
        vtx->v.ob[1] = point->y;
        vtx->v.ob[2] = point->z;
        vtx->v.cn[0] = line->r;
        vtx->v.cn[1] = line->g;
        vtx->v.cn[2] = line->b;
        vtx->v.tc[0] = vtx->v.tc[1] = 0;
        vtx->v.cn[3] = 255;
        vtx++;
        point++;
        for (i = 1; i < count; i++) {
            gSPLine3D(gfx++, i - 1, i, 0);
            vtx->v.ob[0] = point->x;
            vtx->v.ob[1] = point->y;
            vtx->v.ob[2] = point->z;
            vtx->v.cn[0] = line->r;
            vtx->v.cn[1] = line->g;
            vtx->v.cn[2] = line->b;
            vtx->v.tc[0] = vtx->v.tc[1] = 0;
            vtx->v.cn[3] = 255;
            vtx++;
            point++;
        }
        gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gSPEndDisplayList(gfx++);
    }
}

void HuMemDelayedFree(void *);

void castAways_KillLineModel(M201LineModel *line) {
    s16 i;

    Hu3DModelKill(line->model);
    for (i = 0; i < Hu3DBufNum; i++) {
        HuMemDelayedFree(line->vtxBuf[i]);
        HuMemDelayedFree(line->gfxBuf[i]);
    }
    HuMemDelayedFree(line);
}

// How far the stick is held, 80 at most.
s16 castAways_StickPowerGet(s8 stickX, s8 stickY) {
    s8 temp;
    f32 x;
    f32 y;
    f32 angle;
    s16 length;

    if (stickX == 0) {
        temp = stickY;
        stickY = stickX;
        stickX = temp;
    }
    y = stickX;
    x = stickY;
    angle = atan2df(x, y);
    y = fabsf(y * cosdf(angle));
    x = fabsf(x * sindf(angle));
    length = y + x;
    if (length > 80) {
        length = 80;
    }
    return length;
}

// Whether a hook touches the thing. The height is not used.
u16 castAways_ItemHitCheck(f32 x, f32 y, f32 z, u16 kind, f32 itemX, f32 itemY, f32 itemZ) {
    f32 dz2, itemRadius, dx2;
    f32 radius = 18.0f;
    
    itemRadius = castAways_ItemRadiusTbl[kind];
    dx2 = (x - itemX) * (x - itemX);
    dz2 = (z - itemZ) * (z - itemZ);
    
    if ( (dx2 + dz2) <= ((itemRadius + radius) * (itemRadius + radius))) {
        return 1;
    } else {
        return 0;
    }
}

// Like ItemHitCheck, but a little stricter.
s32 castAways_ComHitCheck(f32 x, f32 y, f32 z, u16 kind, f32 itemX, f32 itemY, f32 itemZ) {
    f32 dz2, itemRadius, dx2;
    f32 radius = 18.0f;
    
    itemRadius = castAways_ItemRadiusTbl[kind] - 6.0f;
    dx2 = (x - itemX) * (x - itemX);
    dz2 = (z - itemZ) * (z - itemZ);
    
    if ( (dx2 + dz2) <= ((itemRadius + radius) * (itemRadius + radius))) {
        return 1;
    } else {
        return 0;
    }
}

typedef struct { char pad_00[0x34]; void *line; char pad_38[0xFC]; void *swingBake; void *reelBake; } PlayerExitWork;

// Frees the lines and the baked motions, then leaves the overlay.
void castAways_OvlExit(s16 arg0) {
    omObjData **objs = (omObjData **) omGetGroupMemberList(4);
    PlayerExitWork *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = objs[i]->data;
        castAways_KillLineModel(work->line);
        if (work->swingBake != NULL) {
            Hu3DMotionBakeKill(work->swingBake);
        }
        if (work->reelBake != NULL) {
            Hu3DMotionBakeKill(work->reelBake);
        }
    }
    omOvlReturnEx(1);
}

// Unused in the game.
void castAways_MotionSpeedSet(u16 modelNo, f32 speed) {
    HmfModelData[modelNo].motionSpeed = speed;
}

// attr: 1 = the object is deleted at the end, 4 = replaces the last motion, 8 = the time stands still.
typedef struct { omObjData *playerObj; s16 modelNo; f32 time; f32 speed; s16 attr; s32 bake; } BakeWork;
typedef struct { char pad_00[0x13C]; omObjData *bakeObj; s16 bakeEndF; } PlayerBakeWork;
void castAways_BakeMotionMain(omObjData *arg0);

// Plays a baked motion on a model.
void castAways_BakeMotionSet(omObjData *playerObj, s16 modelNo, s32 bake, f32 time, f32 speed, s16 step, s32 attr) {
    s16 attr16 = attr;
    PlayerBakeWork *work = playerObj->data;
    omObjData *obj;
    BakeWork *bakeWork;

    if (attr & 4) {
        if (work->bakeObj != NULL) {
            omDelObj(work->bakeObj);
            work->bakeObj = NULL;
            work->bakeEndF = 0;
        }
    }
    obj = work->bakeObj = omAddObj(0xE, 0, 0, -1, castAways_BakeMotionMain);
    work->bakeEndF = 0;
    obj->data = bakeWork = HuMemAllocTag(0x18, 0x7918);
    bakeWork->playerObj = playerObj;
    bakeWork->modelNo = modelNo;
    bakeWork->time = time;
    bakeWork->speed = speed * step;
    bakeWork->attr = attr16;
    bakeWork->bake = bake;
}

typedef struct {
    /* 0x00 */ void *playerObj;
    /* 0x04 */ s16 modelNo;
    /* 0x06 */ char pad_06[2];
    /* 0x08 */ f32 time;
    /* 0x0C */ f32 speed;
    /* 0x10 */ u16 attr;
    /* 0x12 */ char pad_12[2];
    /* 0x14 */ s16 *bake;
} BakeMainWork;
typedef struct {
    /* 0x00 */ char pad_00[316];
    /* 0x13C */ s32 bakeObj;
    /* 0x140 */ s16 bakeEndF;
} PlayerBakeState;
typedef struct {
    /* 0x00 */ char pad_00[80];
    /* 0x50 */ void *data;
} PlayerDataPtr;
void Hu3DMotionBakeSet(s16 modelId, void *, s16 frame);

// Plays a baked motion.
void castAways_BakeMotionMain(omObjData *obj) {
    s16 maxTime;
    BakeMainWork *work;
    PlayerBakeState *player;

    work = obj->data;
    player = ((PlayerDataPtr *) work->playerObj)->data;
    Hu3DMotionBakeSet(work->modelNo, work->bake, (s16) (s32) work->time);
    if (!(work->attr & 8)) {
        work->time = (f32) (work->time + work->speed);
    }
    maxTime = *work->bake;
    if ((f32) maxTime <= work->time) {
        work->time = (f32) (maxTime - 1);
        if (work->attr & 1) {
            omDelObj(obj);
            player->bakeObj = 0;
            return;
        }
        player->bakeEndF = 1;
    }
}

typedef struct { char pad_00[0x13C]; omObjData *bakeObj; } PlayerBakeObj;
typedef struct { char pad_00[8]; f32 time; } BakeTimeWork;

// Unused in the game.
f32 castAways_BakeMotionTimeGet(omObjData *obj) {
    omObjData *bakeObj = ((PlayerBakeObj *) obj->data)->bakeObj;
    f32 time;

    if (bakeObj != NULL) {
        time = ((BakeTimeWork *) bakeObj->data)->time;
    } else {
        time = -1.0f;
    }
    return time;
}

typedef struct { Vec unk_00; f32 fov; f32 far; f32 near; } CameraParam;
extern CameraParam omOutViewDataSingle;
extern Vec3f castAways_CameraAt;
extern Vec3f castAways_CameraPos;
extern Vec castAways_CameraUp;

// Gives the camera values to the 3D system.
void castAways_CameraView(void) {
    omOutViewDataSingle.unk_00.y = 0.0f;
    omOutViewDataSingle.unk_00.z = 900.0f;
    omOutViewDataSingle.unk_00.x = 0.0f;
    omOutViewDataSingle.fov = gCameraList->fov = 45.0f;
    omOutViewDataSingle.far = 20000.0f;
    omOutViewDataSingle.near = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &castAways_CameraPos, &castAways_CameraAt, &castAways_CameraUp);
    Hu3DCamUpdateMtx(0);
}
