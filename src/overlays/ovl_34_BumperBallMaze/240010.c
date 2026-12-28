// Bumper Ball Maze: the camera and the water.

#include "common.h"

typedef struct {
    char name[0x18];
    u8 fmt;
    u8 siz;
    u8 width;
    u8 height;
    char unk1C[4];
    u16 nameHash;
    char unk22[2];
    void *img;
    char unk28[4];
    struct HmfPaletteBase {
        char unk00[0x24];
        void *img;
    } *palette;
} WaterTexEntry;

// Sets up the camera.
void bumperBallMaze_CameraInit(f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    omCameraViewAdd();
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    gCameraList->fov = fov;
}

extern omObjData *bumperBallMaze_CameraObj;

void bumperBallMaze_CameraObjInit(void) {
    bumperBallMaze_CameraObj = omAddObj(0x3C, 0, 0, -1, NULL);
    bumperBallMaze_CameraObj->data = HuMemAllocTag(0x20, 0x7918);
}

typedef struct { u16 time; char pad_02[2]; f32 zoom; Vec rot; Vec center; } CameraMoveWork;
void bumperBallMaze_CameraMoveMain(omObjData *arg0);

// Moves the camera to a new view in the given number of frames.
void bumperBallMaze_CameraMoveSet(u16 time, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    CameraMoveWork *work = bumperBallMaze_CameraObj->data;

    work->time = time;
    work->zoom = (zoom - CZoom) / time;
    work->rot.x = (rotX - CRot.x) / time;
    work->rot.y = (rotY - CRot.y) / time;
    work->rot.z = (rotZ - CRot.z) / time;
    work->center.x = (x - Center.x) / time;
    work->center.y = (y - Center.y) / time;
    work->center.z = (z - Center.z) / time;
    bumperBallMaze_CameraObj->func_ptr = bumperBallMaze_CameraMoveMain;
}

typedef struct {
    /* 0x00 */ u16 time;
    /* 0x02 */ char pad_02[2];
    /* 0x04 */ f32 zoom;
    /* 0x08 */ f32 rotX;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ f32 z;
} CameraStepWork;

// Moves the camera by one step until the time is over.
void bumperBallMaze_CameraMoveMain(omObjData *obj) {
    u16 time;
    CameraStepWork *work;

    work = obj->data;
    CZoom += work->zoom;
    CRot.x += work->rotX;
    CRot.y += work->rotY;
    CRot.z += work->rotZ;
    Center.x += work->x;
    Center.y += work->y;
    Center.z += work->z;
    time = work->time - 1;
    work->time = time;
    if (!(time & 0xFFFF)) {
        obj->func_ptr = NULL;
    }
}

extern s16 gNumOfControllers;

// Unused in the game: an empty loop.
void bumperBallMaze_Dummy(void) {
    s32 i = 0;
    
    for (i = 0; i < gNumOfControllers; i++) {}

}

void bumperBallMaze_OvlExit(void) {
    omOvlReturnEx(1);
}

extern u8 *HuTexTbl;
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);
int strcmp(const u8 *a, const u8 *b);
void bumperBallMaze_WaterDLInit(void);

extern Vtx *bumperBallMaze_WaterVtx[];
extern Gfx *bumperBallMaze_WaterDL[];
extern f32 bumperBallMaze_WaterAngle[][15];
extern WaterTexEntry *bumperBallMaze_WaterTex;
extern s32 bumperBallMaze_WaterModel;
// Makes the water: 7 x 7 tiles, whose corners go up and down.
void bumperBallMaze_WaterInit(void) {
    Vtx *base;
    Vtx *vtx;
    Vtx *srcVtx;
    f32 angle;
    f32 rowAngle;
    f32 angle1;
    f32 angle2;
    f32 angle3;
    s32 row;
    s32 col;
    u16 i;
    u16 j;
    u16 hash;

    for (i = 0; i < Hu3DBufNum; i++) {
        bumperBallMaze_WaterVtx[i] = HuMemAllocTag(sizeof(Vtx) * 210, 31000);
        bumperBallMaze_WaterDL[i] = HuMemAllocTag(0x4000, 31000);
    }
    rowAngle = 0.0f;
    for (row = 0; row < 7; row++) {
        angle = rowAngle;
        for (col = 0; col < 7; col++) {
            angle1 = angle + 90.0f;
            if (angle1 >= 360.0f) {
                angle1 -= 360.0f;
            }
            angle2 = angle + 90.0f;
            if (angle2 >= 360.0f) {
                angle2 -= 360.0f;
            }
            angle3 = angle + 180.0f;
            if (angle3 >= 360.0f) {
                angle3 -= 360.0f;
            }
            bumperBallMaze_WaterAngle[row * 2][col * 2] = angle;
            bumperBallMaze_WaterAngle[row * 2][col * 2 + 1] = angle1;
            bumperBallMaze_WaterAngle[row * 2 + 1][col * 2] = angle2;
            bumperBallMaze_WaterAngle[row * 2 + 1][col * 2 + 1] = angle3;
            angle += 90.0f;
            if (angle >= 360.0f) {
                angle -= 360.0f;
            }
        }
        rowAngle += 90.0f;
        if (rowAngle >= 360.0f) {
            rowAngle -= 360.0f;
        }
    }
    base = bumperBallMaze_WaterVtx[Hu3DBufNo];
    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++) {
            {
                vtx = &base[col * 2 + row * 30];
                vtx->v.ob[0] = col * 650.0f - 1950.0f + -360.0f;
                vtx->v.ob[1] = sindf(bumperBallMaze_WaterAngle[row * 2][col * 2]) * 40.0f + -100.0f;
                vtx->v.ob[2] = row * 615.0f - 1845.0f + -550.0f;
                vtx->n.n[0] = 0;
                vtx->n.n[1] = -128;
                vtx->n.n[2] = 0;
                vtx->v.tc[0] = 0x400;
                vtx->v.tc[1] = 0;
                vtx->n.a = 0x90;
            }
            {
                s32 index = row * 30 + 1;
                vtx = &base[col * 2 + index];
                vtx->v.ob[0] = (col + 1) * 650.0f - 1950.0f + -360.0f;
                vtx->v.ob[1] = sindf(bumperBallMaze_WaterAngle[row * 2][col * 2 + 1]) * 40.0f + -100.0f;
                vtx->v.ob[2] = row * 615.0f - 1845.0f + -550.0f;
                vtx->n.n[0] = 0;
                vtx->n.n[1] = -128;
                vtx->n.n[2] = 0;
                vtx->v.tc[0] = 0;
                vtx->v.tc[1] = 0;
                vtx->n.a = 0x90;
            }
            {
                vtx = &base[col * 2 + (row * 2 + 1) * 15];
                vtx->v.ob[0] = col * 650.0f - 1950.0f + -360.0f;
                vtx->v.ob[1] = sindf(bumperBallMaze_WaterAngle[row * 2 + 1][col * 2]) * 40.0f + -100.0f;
                vtx->v.ob[2] = (row + 1) * 615.0f - 1845.0f + -550.0f;
                vtx->n.n[0] = 0;
                vtx->n.n[1] = -128;
                vtx->n.n[2] = 0;
                vtx->v.tc[0] = 0x400;
                vtx->v.tc[1] = 0x400;
                vtx->n.a = 0x90;
            }
            {
                s32 index = (row * 2 + 1) * 15 + 1;
                vtx = &base[col * 2 + index];
                vtx->v.ob[0] = (col + 1) * 650.0f - 1950.0f + -360.0f;
                vtx->v.ob[1] = sindf(bumperBallMaze_WaterAngle[row * 2 + 1][col * 2 + 1]) * 40.0f + -100.0f;
                vtx->v.ob[2] = (row + 1) * 615.0f - 1845.0f + -550.0f;
                vtx->n.n[0] = 0;
                vtx->n.n[1] = -128;
                vtx->n.n[2] = 0;
                vtx->v.tc[0] = 0;
                vtx->v.tc[1] = 0x400;
                vtx->n.a = 0x90;
            }
        }
    }
    for (i = 0; i < Hu3DBufNum; i++) {
        if (i != Hu3DBufNo) {
            srcVtx = base;
            vtx = bumperBallMaze_WaterVtx[i];
            for (j = 0; j < 210; j++) {
                *vtx++ = *srcVtx++;
            }
        }
    }
    hash = HmfStringHash("47mt003_DEF");
    for (i = 0; i < 128; i++) {
        if (((WaterTexEntry *) HuTexTbl)[i].nameHash == hash && strcmp(((WaterTexEntry *) HuTexTbl)[i].name, "47mt003_DEF") == 0) {
            break;
        }
    }
    bumperBallMaze_WaterTex = &((WaterTexEntry *) HuTexTbl)[i];
    bumperBallMaze_WaterDLInit();
    bumperBallMaze_WaterModel = Hu3DDisplayListModelCreate(0x681, bumperBallMaze_WaterDL[Hu3DBufNo], 4);
}

// Makes the display list of the water.
void bumperBallMaze_WaterDLInit(void) {
    Gfx *gfx;
    s32 i;
    s32 row;
    s32 col;

    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = bumperBallMaze_WaterDL[i];
        gDPPipeSync(gfx++);
        gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        gDPSetTextureFilter(gfx++, G_TF_BILERP);
        gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
        gDPSetPrimColor(gfx++, 0, 0, 0xB2, 0xB2, 0xB2, 0xA0);
        gDPSetCombineMode(gfx++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTLUT_pal16(gfx++, 0, bumperBallMaze_WaterTex->palette->img);
        gDPLoadTextureBlock_4b(gfx++, bumperBallMaze_WaterTex->img, bumperBallMaze_WaterTex->fmt, bumperBallMaze_WaterTex->width, bumperBallMaze_WaterTex->height, 0,
                               G_TX_WRAP, G_TX_WRAP, ((bumperBallMaze_WaterTex->width) <= 2 ? 1 : (bumperBallMaze_WaterTex->width) <= 4 ? 2 : (bumperBallMaze_WaterTex->width) <= 8 ? 3 : (bumperBallMaze_WaterTex->width) <= 16 ? 4 : (bumperBallMaze_WaterTex->width) <= 32 ? 5 : (bumperBallMaze_WaterTex->width) <= 64 ? 6 : (bumperBallMaze_WaterTex->width) <= 128 ? 7 : (bumperBallMaze_WaterTex->width) <= 256 ? 8 : 9), ((bumperBallMaze_WaterTex->height) <= 2 ? 1 : (bumperBallMaze_WaterTex->height) <= 4 ? 2 : (bumperBallMaze_WaterTex->height) <= 8 ? 3 : (bumperBallMaze_WaterTex->height) <= 16 ? 4 : (bumperBallMaze_WaterTex->height) <= 32 ? 5 : (bumperBallMaze_WaterTex->height) <= 64 ? 6 : (bumperBallMaze_WaterTex->height) <= 128 ? 7 : (bumperBallMaze_WaterTex->height) <= 256 ? 8 : 9), 0, 0);
        for (row = 0; row < 7; row++) {
            gSPVertex(gfx++, &bumperBallMaze_WaterVtx[i][row * 30], 30, 0);
            for (col = 0; col < 7; col++) {
                gSP2Triangles(gfx++, col * 2, col * 2 + 1, col * 2 + 15, 0, col * 2 + 1, col * 2 + 16, col * 2 + 15, 0);
            }
        }
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
}

extern f32 bumperBallMaze_WaterTexS0;
extern f32 bumperBallMaze_WaterTexT0;
extern f32 bumperBallMaze_WaterTexS1;
extern f32 bumperBallMaze_WaterTexT1;
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);
extern f32 bumperBallMaze_WaterTexSpeedS;
extern f32 bumperBallMaze_WaterTexSpeedT;
double fmod(double x, double y);

// Moves the points of the water and computes their normals again.
void bumperBallMaze_WaterMain(omObjData *obj) {
    f32 normal[3];
    Vtx *verts;
    Vtx *vtx0;
    Vtx *vtx1;
    Vtx *vtx2;
    Vtx *vtx3;
    f32 *angle;
    s32 row;
    s32 col;
    s32 i;

    **(Gfx ***)HmfModelData[bumperBallMaze_WaterModel].hmf = bumperBallMaze_WaterDL[Hu3DBufNo];
    verts = bumperBallMaze_WaterVtx[Hu3DBufNo];
    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++) {
            angle = &bumperBallMaze_WaterAngle[row * 2][col * 2];
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx0 = &verts[col * 2 + row * 2 * 15];
            vtx0->n.ob[1] = sindf(*angle) * 40.0f + -100.0f;
            vtx0->n.tc[0] = bumperBallMaze_WaterTexS0;
            vtx0->n.tc[1] = bumperBallMaze_WaterTexT0;
            angle++;
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx1 = vtx0 + 1;
            vtx1->n.ob[1] = sindf(*angle) * 40.0f + -100.0f;
            vtx1->n.tc[0] = bumperBallMaze_WaterTexS1;
            vtx1->n.tc[1] = bumperBallMaze_WaterTexT0;
            angle = &bumperBallMaze_WaterAngle[row * 2 + 1][col * 2];
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx2 = &verts[col * 2 + (row * 2 + 1) * 15];
            vtx2->n.ob[1] = sindf(*angle) * 40.0f + -100.0f;
            vtx2->n.tc[0] = bumperBallMaze_WaterTexS0;
            vtx2->n.tc[1] = bumperBallMaze_WaterTexT1;
            angle++;
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx3 = vtx2 + 1;
            vtx3->n.ob[1] = sindf(*angle) * 40.0f + -100.0f;
            vtx3->n.tc[0] = bumperBallMaze_WaterTexS1;
            vtx3->n.tc[1] = bumperBallMaze_WaterTexT1;
            HuVecFaceNormal(vtx0->n.ob, vtx1->n.ob, vtx2->n.ob, (Vec *)normal);
            for (i = 0; i < 3; i++) {
                vtx0->n.n[i] = normal[i] * 127.0f;
                vtx1->n.n[i] = normal[i] * 127.0f;
                vtx2->n.n[i] = normal[i] * 127.0f;
                vtx3->n.n[i] = normal[i] * 127.0f;
            }
        }
    }
    bumperBallMaze_WaterTexS0 += bumperBallMaze_WaterTexSpeedS;
    bumperBallMaze_WaterTexT0 += bumperBallMaze_WaterTexSpeedT;
    bumperBallMaze_WaterTexS0 = fmod(bumperBallMaze_WaterTexS0, 1024.0);
    bumperBallMaze_WaterTexT0 = fmod(bumperBallMaze_WaterTexT0, 1024.0);
    bumperBallMaze_WaterTexS1 = bumperBallMaze_WaterTexS0 + 1024.0f;
    bumperBallMaze_WaterTexT1 = bumperBallMaze_WaterTexT0 + 1024.0f;
}
