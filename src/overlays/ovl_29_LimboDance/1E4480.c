// Limbo Dance: the stage with the torches, and sprites that are drawn as polygons in the 3D scene.

#include "common.h"
void limboDance_FlatAnimClose(void);
void limboDance_FlatAnimDraw(void);
void limboDance_FlatAnimInit(u8 num);

extern omObjData *MgFloorObjs[];
void limboDance_TorchMain(void);
void limboDance_StageInit(omObjData *arg0);

// Creates the stage and sets the fog.
void limboDance_StageCreate(void) {
    omObjData *obj;
    u16 no;

    MgFloorObjNum = 0;
    obj = omAddObj(5, 8, 0, -1, limboDance_StageInit);
    no = MgFloorObjNum;
    MgFloorObjNum = no + 1;
    MgFloorObjs[no] = (s32) obj;
    omAddObj(5, 0, 0, -1, limboDance_TorchMain);
    Hu3DFogSet(0x3A2, 0x3CA, 0, 0, (u8) 2);
    limboDance_FlatAnimInit(0x10);
    limboDance_FlatAnimDraw();
}

extern void *limboDance_BackDl;
// kind: 2 = torch, 0 = other. The other fields are never used.
typedef struct {
    s16 kind;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s32 unk_0C;
    Vec unk_10;
    Vec unk_1C;
    Vec pos;
    Vec scale;
    s16 model;
    s16 flame;
    s16 floorGlow;
    s16 wallGlow;
    s16 unk_48;
    s16 unk_4A;
    s16 unk_4C;
    s16 unk_4E;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
    s16 unk_56;
    s16 unk_58;
    s16 unk_5A;
    s16 unk_5C;
    s16 unk_5E;
} StageObj;
// 0 to 2 torches, 3 to 5 drummers, 6 to 29 plants, 30 to 34 plants in front.
extern StageObj *limboDance_StageObjTbl;

void limboDance_StageKill(void) {
    HuMemDirectFree(limboDance_BackDl);
    HuMemDirectFree(limboDance_StageObjTbl);
    limboDance_FlatAnimClose();
}

extern f32 limboDance_FlameSwing;
extern f32 limboDance_FlameAngle;
double fmod(double x, double y);
void limboDance_FlatAnimFlameMove(s32 arg0, f32 arg1, f32 arg2);
void limboDance_FlatAnimColorSet(s16 id, u8 r, u8 g, u8 b, s32 a);
void limboDance_FlatAnimScaleSet(s16 id, f32 x, f32 y, f32 z);

// Lets the flames and their light flicker.
void limboDance_TorchMain(void) {
    StageObj *torch;
    s32 i;

    if (limboDance_FlameAngle >= 54.0f && limboDance_FlameAngle <= 126.0f) {
        limboDance_FlameSwing = sindf((limboDance_FlameAngle - 54.0f) * 2.5) * 32.0 + 8.0;
        limboDance_FlameAngle += 2.0f;
    } else {
        limboDance_FlameAngle += 18.0f;
    }
    if (fmod(limboDance_FlameAngle, 360.0) < 18.0 && (rand8() & 7) == 0) {
        limboDance_FlameAngle = 0.0f;
    }
    for (i = 0; i < 3; i++) {
        torch = &limboDance_StageObjTbl[i];
        limboDance_FlatAnimFlameMove(torch->flame, limboDance_FlameSwing, limboDance_FlameAngle);
        limboDance_FlatAnimColorSet(torch->floorGlow, 0xFF, 0xD0, 0x90, sindf(limboDance_FlameAngle * 2.0f) * 16.0f + 236.0f);
        limboDance_FlatAnimColorSet(torch->wallGlow, 0xFF, 0xD0, 0x90, sindf(limboDance_FlameAngle * 2.0f) * 16.0f + 236.0f);
        limboDance_FlatAnimScaleSet(torch->floorGlow, sindf(limboDance_FlameAngle * 2.5) + 24.0, sindf(limboDance_FlameAngle * 2.0f) + 24.0, 1.0f);
        limboDance_FlatAnimScaleSet(torch->wallGlow, sindf(limboDance_FlameAngle * 2.5) + 28.0, sindf(limboDance_FlameAngle * 2.0f) + 28.0, 1.0f);
    }
    limboDance_FlatAnimDraw();
}

typedef struct { char pad_00[4]; s8 state; s8 floorNo; char pad_06[0x26]; } FloorWork;
extern s32 limboDance_StageFileNo[];
extern Vtx limboDance_GlowVtx[];
extern s32 limboDance_BackModel;
extern s32 limboDance_BackAnim;
void HuMemCopy(void* arg0, void* arg1, s32 arg2);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);
void limboDance_StageMain(omObjData *arg0);
void limboDance_BackDlMake(s32 arg0, void **arg1, f32 arg2);
s16 limboDance_FlatAnimFlameCreate(s16 animNo, s16 texNo, u8 flags);
s16 limboDance_FlatAnimCreate(s16 animNo, u8 flags);
void limboDance_FlatAnimBankSet(s16 id, s16 value);
void limboDance_FlatAnimSpeedSet(s16 id, f32 value);
void limboDance_FlatAnimPosSet(s16 id, f32 x, f32 y, f32 z);
void limboDance_FlatAnimRotSet(s16 id, f32 x, f32 y, f32 z);
Vtx *limboDance_FlatAnimVtxGet(s16 id, s32 no);

// Loads the models of the stage.
void limboDance_StageInit(omObjData *obj) {
    void *dl;
    FloorWork *work;
    void *data;
    void *buffer;
    s32 size;
    s32 texNo;
    s32 animNo;
    s32 glowNo;
    StageObj *torch;
    Vtx *vtx;
    s32 i;
    s32 j;
    s32 k;

    obj->func_ptr = limboDance_StageMain;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    omSetStatBit(obj, 0xA0);
    work = obj->data = HuMemAllocTag(sizeof(FloorWork), 31000);
    memset(work, 0, sizeof(FloorWork));
    work->state = 1;
    work->floorNo = 0;
    HmfLightMaxSet(4);
    Hu3DLightWork.params[0].r = Hu3DLightWork.params[0].g = Hu3DLightWork.params[0].b = 64;
    Hu3DLightWork.params[1].r = Hu3DLightWork.params[1].g = Hu3DLightWork.params[1].b = 64;
    Hu3DLightWork.params[1].dirX = -2;
    Hu3DLightWork.params[1].dirY = 1;
    Hu3DLightWork.params[1].dirZ = -96;
    data = DataRead(0x3D000C);
    limboDance_BackAnim = SprAnimRead(data);
    DataClose(data);
    dl = buffer = HuMemDirectMalloc(0x10000);
    limboDance_BackDlMake(limboDance_BackAnim, &dl, 0.0f);
    size = (s32) dl - (s32) buffer;
    limboDance_BackDl = HuMemDirectMalloc(size);
    HuMemCopy(buffer, limboDance_BackDl, size);
    HuMemDirectFree(buffer);
    limboDance_BackModel = Hu3DDisplayListModelCreate(0x19, limboDance_BackDl, 0);
    data = DataRead(0x420006);
    texNo = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x420007);
    animNo = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x3D000D);
    glowNo = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 8; i++) {
        if (i == 6) {
            obj->model[i] = ModelRead(limboDance_StageFileNo[i] | 0x3D0000, 0x2B9);
        } else if (limboDance_StageFileNo[i] != -1) {
            obj->model[i] = ModelRead(limboDance_StageFileNo[i] | 0x3D0000, 0x2D9);
        }
    }
    Hu3DModelVtxBufferCopy(obj->model[0]);
    limboDance_StageObjTbl = HuMemDirectMalloc(35 * sizeof(StageObj));
    for (i = 0; i < 35; i++) {
        torch = &limboDance_StageObjTbl[i];
        torch->kind = 0;
        torch->unk_02 = 0;
        torch->unk_08 = 0;
        torch->unk_0C = 0;
        torch->unk_04 = torch->unk_06 = 0;
        torch->unk_10.x = torch->unk_10.y = torch->unk_10.z = 0.0f;
        torch->unk_1C.x = torch->unk_1C.y = torch->unk_1C.z = 0.0f;
        torch->pos.x = torch->pos.y = torch->pos.z = 0.0f;
        torch->scale.x = torch->scale.y = torch->scale.z = 0.0f;
        torch->model = torch->flame = torch->floorGlow = torch->wallGlow = 0;
        torch->model = torch->flame = torch->floorGlow = torch->wallGlow = 0;
        torch->unk_48 = torch->unk_4A = torch->unk_4C = torch->unk_4E = 0;
        torch->unk_50 = torch->unk_52 = torch->unk_54 = torch->unk_56 = 0;
        torch->unk_58 = torch->unk_5A = torch->unk_5C = torch->unk_5E = 0;
    }
    for (i = 0; i < 3; i++) {
        torch = &limboDance_StageObjTbl[i];
        torch->kind = 2;
        torch->model = Hu3DModelLink(obj->model[1]);
        torch->pos.x = i * 7.0 * 100.0 + -700.0;
        torch->pos.y = 0.0f;
        torch->pos.z = -320.0f;
        Hu3DModelPosSet(torch->model, torch->pos.x, torch->pos.y, torch->pos.z);
        Hu3DModelScaleSet(torch->model, 1.0f, 1.0f, 0.1f);
        torch->flame = limboDance_FlatAnimFlameCreate(animNo, texNo, 16);
        limboDance_FlatAnimPosSet(torch->flame, torch->pos.x, 70.0f, torch->pos.z);
        limboDance_FlatAnimScaleSet(torch->flame, 4.0f, 4.0f, 1.0f);
        limboDance_FlatAnimColorSet(torch->flame, 0, 0, 0, 255);
        limboDance_FlatAnimBankSet(torch->flame, i * 4);
        limboDance_FlatAnimSpeedSet(torch->flame, 2.7f);
        torch->floorGlow = limboDance_FlatAnimCreate(glowNo, 0x89);
        torch->wallGlow = limboDance_FlatAnimCreate(glowNo, 0x11);
        limboDance_FlatAnimPosSet(torch->floorGlow, torch->pos.x, 2.0f, torch->pos.z + 30.0);
        limboDance_FlatAnimPosSet(torch->wallGlow, torch->pos.x, 100.0f, torch->pos.z + 2.0);
        limboDance_FlatAnimScaleSet(torch->floorGlow, 24.0f, 24.0f, 1.0f);
        limboDance_FlatAnimScaleSet(torch->wallGlow, 24.0f, 24.0f, 1.0f);
        limboDance_FlatAnimRotSet(torch->floorGlow, 90.0f, 0.0f, 0.0f);
        for (j = 0; j < 3; j++) {
            vtx = limboDance_FlatAnimVtxGet(torch->floorGlow, j);
            for (k = 0; k < 4; k++) {
                vtx[k].v = limboDance_GlowVtx[k].v;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        torch = &limboDance_StageObjTbl[i + 3];
        torch->model = Hu3DModelLink(obj->model[6]);
        torch->pos.x = i * 7.0 * 100.0 + -350.0;
        torch->pos.y = 0.0f;
        torch->pos.z = -350.0f;
        Hu3DModelPosSet(torch->model, torch->pos.x, torch->pos.y, torch->pos.z);
        Hu3DModelScaleSet(torch->model, 1.5f, 1.5f, 1.5f);
        Hu3DMotionAttrChange(torch->model, 2, 2);
    }
    for (i = 0; i < 5; i++) {
        torch = &limboDance_StageObjTbl[i + 6];
        torch->model = Hu3DModelLink(obj->model[7]);
        torch->pos.x = (i * 4.2 + (rand8() & 7) * 0.2 - 0.7 + -10.5) * 100.0;
        torch->pos.y = 0.0f;
        torch->pos.z = -400.0f;
        Hu3DModelPosSet(torch->model, torch->pos.x, torch->pos.y, torch->pos.z);
        torch->scale.x = (f32) ((rand8() & 0x1F) + 90) * 0.01;
        torch->scale.y = (f32) ((rand8() & 0x1F) + 100) * 0.01;
        torch->scale.z = 1.0f;
        Hu3DModelScaleSet(torch->model, torch->scale.x, torch->scale.y, torch->scale.z);
    }
    for (i = 0; i < 10; i++) {
        torch = &limboDance_StageObjTbl[i + 11];
        torch->model = Hu3DModelLink(obj->model[7]);
        torch->pos.x = (i * 2.1 + (rand8() & 7) * 0.075 - 0.2625 + -10.5) * 100.0;
        torch->pos.y = 0.0f;
        torch->pos.z = -((rand8() & 3) * 1.5 + 5.5) * 100.0;
        Hu3DModelPosSet(torch->model, torch->pos.x, torch->pos.y, torch->pos.z);
        torch->scale.x = (f32) ((rand8() & 0x1F) + 90) * 0.01;
        torch->scale.y = (f32) ((rand8() & 0x1F) + 110) * 0.01;
        torch->scale.z = 1.0f;
        Hu3DModelScaleSet(torch->model, torch->scale.x, torch->scale.y, torch->scale.z);
    }
    for (i = 0; i < 9; i++) {
        torch = &limboDance_StageObjTbl[i + 21];
        torch->model = Hu3DModelLink(obj->model[2]);
        torch->pos.x = (i * 2.3 + (rand8() & 7) * 0.1 - 0.35 + -10.5) * 100.0;
        torch->pos.y = 0.0f;
        torch->pos.z = -((rand8() % 3) * 1.5 + 3.9) * 100.0;
        Hu3DModelPosSet(torch->model, torch->pos.x, torch->pos.y, torch->pos.z);
    }
    for (i = 0; i < 5; i++) {
        torch = &limboDance_StageObjTbl[i + 30];
        torch->model = Hu3DModelLink(obj->model[3]);
        torch->pos.x = (i * 4.2 + (rand8() & 7) * 0.3 - 1.05 + -10.5) * 100.0;
        torch->pos.y = 0.0f;
        torch->pos.z = 400.0f;
        Hu3DModelPosSet(torch->model, torch->pos.x, torch->pos.y, torch->pos.z);
    }
    for (i = 1; i < 8; i++) {
        if (limboDance_StageFileNo[i] != -1) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
        }
    }
}

extern f32 limboDance_ScrollX;

void limboDance_ScrollSet(f32 x) {
    limboDance_ScrollX = x;
}

typedef struct { s16 kind; char pad_02[0x26]; Vec pos; char pad_34[0xC]; s16 model; s16 flame; s16 floorGlow; s16 wallGlow; char pad_48[0x18]; } StageObjPos;
extern s32 limboDance_BufNo;

// Objects that leave the screen on the left come back on the right. The torches also light the scene.
void limboDance_StageMain(omObjData *obj) {
    void *dl;
    StageObjPos *stageObj;
    f32 scroll;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 brightness;
    f32 distance;
    s32 i;

    if (++limboDance_BufNo >= 3) {
        limboDance_BufNo = 0;
    }
    obj->trans.x = limboDance_ScrollX;
    scroll = limboDance_ScrollX / 100.0 * 8.0;
    Hu3DModelTexScrollSet(obj->model[0], scroll, 0.0f, 0x40, 0x40);
    for (i = 0; i < 35; i++) {
        stageObj = &((StageObjPos *) limboDance_StageObjTbl)[i];
        if (stageObj->model != 0 && stageObj->pos.x - limboDance_ScrollX < -1050.0) {
            stageObj->pos.x += 2100.0;
            Hu3DModelPosSet(stageObj->model, stageObj->pos.x, stageObj->pos.y, stageObj->pos.z);
            switch (stageObj->kind) {
                case 1:
                    Hu3DModelPosSet(stageObj->flame, stageObj->pos.x, stageObj->pos.y, stageObj->pos.z);
                    break;
                case 2:
                    limboDance_FlatAnimPosSet(stageObj->flame, stageObj->pos.x, 70.0f, stageObj->pos.z);
                    limboDance_FlatAnimPosSet(stageObj->floorGlow, stageObj->pos.x, 2.0f, stageObj->pos.z + 30.0);
                    limboDance_FlatAnimPosSet(stageObj->wallGlow, stageObj->pos.x, 100.0f, stageObj->pos.z + 0.5);
                    break;
            }
        }
    }
    dl = limboDance_BackDl;
    limboDance_BackDlMake(limboDance_BackAnim, &dl, fmod(scroll * 0.8, 256.0));
    *(void **) HmfModelData[limboDance_BackModel].hmf = limboDance_BackDl;
    for (i = 0; i < 3; i++) {
        stageObj = &((StageObjPos *) limboDance_StageObjTbl)[i];
        dx = stageObj->pos.x - limboDance_ScrollX;
        dy = 100.0f;
        dz = stageObj->pos.z;
        distance = dx * dx + dy * dy + dz * dz;
        brightness = 255.0f / distance * 100.0 * 100.0 * 12.0;
        if (brightness >= 255.0f) {
            brightness = 255.0f;
        }
        distance = kmc_sqrtf(distance);
        Hu3DLightWork.params[i + 2].r = brightness;
        Hu3DLightWork.params[i + 2].g = Hu3DLightWork.params[2].b = brightness * 0.375;
        Hu3DLightWork.params[i + 2].dirX = dx / distance * 120.0f;
        Hu3DLightWork.params[i + 2].dirY = dy / distance * 120.0f;
        Hu3DLightWork.params[i + 2].dirZ = dz / distance * 120.0f;
    }
}

typedef struct { void *pixels; u16 width; u16 height; } BackImage;
typedef struct { BackImage *images; char pad_04[8]; u16 *palette; } BackSprite;
BackSprite *SprAnimGet(s16 resNo);

// Draws the background picture in strips, because it does not fit into the texture memory.
void limboDance_BackDlMake(s32 animNo, void **dl, f32 scroll) {
    Gfx *gfx = *dl;
    BackSprite *sprite = SprAnimGet(animNo);
    BackImage *image = sprite->images;
    s32 height;
    s32 rows;
    s32 i;

    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPLoadTLUT_pal256(gfx++, sprite->palette);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPSetRenderMode(gfx++, G_RM_RA_OPA_SURF, 0);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetColorDither(gfx++, G_CD_MAGICSQ);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    height = 6;
    if (sprite->images->height * 5 < 33) {
        height = sprite->images->height;
    }
    rows = sprite->images->height / height;
    for (i = 0; i < rows; i++) {
        gDPLoadTextureTile(gfx++, image->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, image->width, image->height, 0, i * height, image->width - 1, (i + 1) * height - 1, 0, G_TX_WRAP, G_TX_WRAP, 8, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPTextureRectangle(gfx++, 0, (s16) (i * height) << 2, 320 << 2, (s16) ((i + 1) * height) << 2, G_TX_RENDERTILE, scroll * 32.0f, (height * i) << 5, 1 << 10, 1 << 10);
    }
    gSPEndDisplayList(gfx++);
    *dl = gfx;
}

typedef struct {
               u8 vtxNum;
               s8 normal[3];
               s16 vtxNo[4];
               f32 texS[4];
               f32 texT[4];
               u8 vtxMatNo[4];
               s16 matNo;
               s16 texNo;
} HmfObjFace;
typedef struct {
               s16 matNo;
               s16 tpLvl;
               s16 faceNum;
               s16 unk06;
               s16 nameHash;
               s16 vtxStart;
               s16 vtxNum;
               u16 polyStart;
               u16 polyNum;
               char name[0x1C];
               u8 texNo;
               u8 sortNo;
               char unk30[0x12];
               s16 minX;
               s16 minY;
               s16 minZ;
               s16 maxX;
               s16 maxY;
               s16 maxZ;
               char unk4E[2];
               s32 attr;
               HmfObjFace* faces;
               void *linkHmf;
               s32 firstTex;
               s32 lastTex;
               Gfx *dl;
} LocalHmfObjData;
typedef struct HmfMotionCurve {
               u8 type;
               u8 axis;
               u8 interp;
               u8 attr;
               s16 flags;
               s16 unk06;
               u16 target;
               s16 timeIdx;
               s16 valueIdx;
               s16 count;
} HmfMotionCurve;
typedef struct {
               u8 trackNum;
               char unk01[1];
               s16 length;
               char unk04[4];
               HmfMotionCurve **tracks;
               u8 *trackTypes;
               s16 *times;
               f32 *values;
               s32 hookData;
} Hu3DMotionInfo;
typedef struct {
               s16 materialNo;
               s16 keyNum;
               s16 unk04;
               s16 length;
               u16 *times;
               u8 (*colors)[4];
} LocalHmfColorAnim;
typedef struct {
               s16 count;
               s16 attr;
               s16 length;
               f32 time;
               LocalHmfColorAnim entries[16];
} LocalHmfColorMotion;
typedef struct {
               u8 vtxNum;
               s16 vtxNo[4];
               f32 x;
               f32 y;
               f32 z;
} LocalHmfExplodeGroup;
typedef struct {
               char name[0x1C];
               u8 refCount;
               s16 numColors;
               s16 nameHash;
               struct LocalHmfData *file;
               u16 *img;
} LocalHmfPalette;
typedef struct {
               char name[0x1C];
               u8 fmt;
               u8 siz;
               u8 width;
               u8 height;
               s16 unk20;
               s16 paletteNo;
               u16 nameHash;
               s16 unk26;
               void *img;
               struct LocalHmfData *file;
               LocalHmfPalette *palette;
} LocalHmfTexEntry;
typedef struct {
               s16 childNum;
               Vec basePos;
               Vec baseRot;
               Vec baseScale;
               Vec pos;
               Vec rot;
               Vec scale;
               u8 posDirty;
               u8 rotDirty;
               u8 scaleDirty;
               s16 *children;
               struct LocalHmfData *hmf;
               f32 mtx[4][4];
} LocalHmfNodeData;
typedef struct {
               s16 objNo;
               s16 next;
               s16 child;
               Vec basePos;
               Vec baseRot;
               Vec baseScale;
               Vec pos;
               Vec rot;
               u8 posDirty;
               u8 rotDirty;
               struct LocalHmfData *hmf;
               f32 mtx[4][4];
} LocalHmfHierNode;
typedef struct {
    u8 type;
    u8 wrapS;
    u8 wrapT;
    s8 imgSeg;
    s8 palSeg;
    u8 color[4];
    u8 animNo;
    u8 unkA[2];
    LocalHmfTexEntry *tex;
} LocalHmfTexAttr;
typedef struct {
               u8 no;
               u8 lightR;
               u8 lightG;
               u8 lightB;
               u8 lightA;
               u8 ambR;
               u8 ambG;
               u8 ambB;
               u8 ambA;
               u8 hiliteCol[3];
               u8 attr;
               u8 tpLvl;
} LocalHmfMaterial;
typedef struct {
               s8 r;
               s8 g;
               s8 b;
               s8 stat;
               s8 dirX;
               s8 dirY;
               s8 dirZ;
               char unk07[1];
               Light light[1];
} HmfLightData;
typedef union HmfFloatBits {
    s32 word;
    f32 single;
} HmfFloatBits;
typedef struct {
    char name[0x1C];
    s16 vtxNum;
    s16 nameHash;
    s16 unk20;
    char unk22[2];
    f32 scale;
    s16 *vtxNo;
    s16 *pos;
    u8 *normal;
} HmfDispData;
typedef struct {
    char name[0x1C];
    s16 nameHash;
    char unk1E[2];
    HmfFloatBits x;
    HmfFloatBits y;
    HmfFloatBits z;
} HmfMapData;
typedef struct {
    s16 unk00;
    s16 frameNum;
    s16 *shapeNo;
} HmfMtnData;
typedef struct {
    s16 posNo;
    s16 atNo;
    s16 upNo;
    char unk06[2];
    Vec pos;
    Vec at;
    Vec up;
    s32 fov;
} HmfCameraData;
typedef struct {
               s16 count;
               s16 frame;
               s16 *pos;
               u8 *normal;
               u8 *flags;
} HmfVtxAnimWork;
typedef struct LocalHmfData {
               u8 sortNo;
               s8 layer;
               char primEnvCol[8];
               u8 drawnF;
               u8 linkNum;
               s8 drawNum;
               s16 memTag;
               s16 objNum;
               s16 texAttrNum;
               s16 srcVtxNum;
               s16 nodeNum;
               s16 vtxNum;
               s16 polyNum;
               s16 faceVtxNum;
               s16 matNum;
               s16 shapeNum;
               s16 shapeMtnNum;
               s16 pointNum;
               s16 unk26;
               s16 texAnimNum;
               u8 *file;
               u8 *fileEnd;
               u8 *chunks;
               u8 *gridData;
               Gfx **dispList;
               void* vtx;
               Vtx* vtxBuf[4];
               void* srcVtx;
               void *srcNrm;
               HmfVtxAnimWork *vtxAnmWork;
               s16 *vtxMap;
               LocalHmfObjData* objs;
               s16 hierNum;
               char unk6A[2];
               LocalHmfHierNode* hier;
               char unk70[0x14];
               LocalHmfNodeData* nodes;
               LocalHmfTexAttr* texAttrs;
               LocalHmfMaterial* materials;
               Hu3DMotionInfo* motion;
               Hu3DMotionInfo* nextMotion;
               Hu3DMotionInfo* layerMotion;
               LocalHmfColorMotion* colorMotion;
               void *reflectTex;
               f32 motionTime;
               f32 nextMotionTime;
               f32 blendRate;
               f32 layerMotionTime;
               LocalHmfExplodeGroup *explodeGroups;
               HmfDispData *shapes;
               HmfMtnData *shapeMotions;
               HmfCameraData *camera;
               HmfMapData *points;
               u8 *texAnimNo;
               Gfx ***objDl;
               HmfLightData *light;
               void (*rotApply)(f32 (*)[4], f32, f32, f32);
               void (*rotMake)(f32 (*)[4], f32, f32, f32);
               s32 hookData;
} LocalHmfData;
typedef struct FlatAnim {
               Gfx *texDl;
               Gfx *drawDl[3];
               Vtx *vtx[3];
               HmfData *hmf;
               s8 type;
               u16 animNo;
               s16 pattern;
               s16 unk26;
               u8 flags;
               u8 a;
               u8 r;
               u8 g;
               u8 b;
               f32 time;
               f32 speed;
               Vec pos;
               Vec scale;
               Vec rot;
} FlatAnim;
extern s32 limboDance_FlatAnimModel;
extern s32 limboDance_FlatAnimNum;
extern Gfx *limboDance_FlatAnimDl[3];
extern Mtx *limboDance_FlatAnimMtx[3];
extern FlatAnim *D_80103298;

// Gets the memory for num pictures.
void limboDance_FlatAnimInit(u8 num) {
    FlatAnim *anim;
    s16 i;

    limboDance_FlatAnimNum = num;
    for (i = 0; i < 3; i++) {
        limboDance_FlatAnimDl[i] = HuMemDirectMalloc(limboDance_FlatAnimNum * (20 * sizeof(Gfx)));
        limboDance_FlatAnimMtx[i] = HuMemDirectMalloc(limboDance_FlatAnimNum * sizeof(Mtx));
    }
    limboDance_FlatAnimModel = Hu3DDisplayListModelCreate(0x499, limboDance_FlatAnimDl[0], 4);
    D_80103298 = HuMemDirectMalloc(limboDance_FlatAnimNum * sizeof(FlatAnim));
    for (i = 0; i < limboDance_FlatAnimNum; i++) {
        anim = &D_80103298[i];
        anim->texDl = ((Gfx *)-1);
        anim->type = 0;
        anim->flags = 0;
        anim->animNo = 0;
        anim->a = anim->r = anim->g = anim->b = 255;
        anim->time = 0;
        anim->pattern = 0;
        anim->unk26 = 0;
        anim->speed = 1.0f;
        anim->pos.x = anim->pos.y = anim->pos.z = 0.0f;
        anim->scale.x = anim->scale.y = 0.0f;
        anim->rot.x = anim->rot.y = anim->rot.z = 0.0f;
    }
}

extern Vtx limboDance_FlameVtx[];
typedef struct LimboSpriteImage {
    void *pixels;
    s16 width;
    s16 height;
    s16 centerX;
    s16 centerY;
} LimboSpriteImage;
typedef struct LimboSprite {
    LimboSpriteImage *images;
    void *anims;
    s32 unk_08;
    u16 *palette;
    s32 unk_10;
    s32 unk_14;
    u16 pixelBits;
} LimboSprite;
extern LimboSprite *HuSprResTbl[];
extern s16 limboDance_FilterTbl[];

// Makes the display list for a picture with a second texture on it.
s16 limboDance_FlatAnimFlameCreate(s16 animNo, s16 texNo, u8 flags) {
    FlatAnim *anim;
    LimboSprite *data;
    LimboSpriteImage *frame;
    Gfx *start;
    Gfx *gfx;
    s32 size;
    s16 no;
    s16 w;
    s16 h;
    s16 i;

    for (no = 0; no < limboDance_FlatAnimNum; no++) {
        if (D_80103298[no].texDl == ((Gfx *)-1)) {
            break;
        }
    }
    if (no == limboDance_FlatAnimNum) {
        return -1;
    }
    anim = &D_80103298[no];
    anim->animNo = animNo;
    anim->flags = flags;
    start = gfx = HuMemDirectMalloc(0x10000);
    gDPPipeSync(gfx++);
    data = HuSprResTbl[anim->animNo];
    gDPSetBlendColor(gfx++, 1, 1, 1, 1);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, SHADE, 0);
    frame = &data->images[anim->pattern];
    w = frame->width;
    h = frame->height;
    gDPLoadTextureBlock_4b(gfx++, 0x02000000, G_IM_FMT_CI, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, ((w) <= 2 ? 1 : (w) <= 4 ? 2 : (w) <= 8 ? 3 : (w) <= 16 ? 4 : (w) <= 32 ? 5 : (w) <= 64 ? 6 : (w) <= 128 ? 7 : (w) <= 256 ? 8 : 9), ((h) <= 2 ? 1 : (h) <= 4 ? 2 : (h) <= 8 ? 3 : (h) <= 16 ? 4 : (h) <= 32 ? 5 : (h) <= 64 ? 6 : (h) <= 128 ? 7 : (h) <= 256 ? 8 : 9), G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex(gfx++, 0x01000000, 5, 0);
    gSP2Triangles(gfx++, 0, 1, 4, 0, 1, 2, 4, 0);
    gSP2Triangles(gfx++, 0, 4, 3, 0, 4, 2, 3, 0);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE);
    data = HuSprResTbl[texNo];
    frame = data->images;
    gDPLoadTLUT_pal16(gfx++, 0, data->palette);
    gDPSetTextureImage(gfx++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, frame->pixels);
    gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 5, G_TX_NOLOD, G_TX_MIRROR, 5, G_TX_NOLOD);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, 255, 0x400);
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_4b, 2, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 5, G_TX_NOLOD, G_TX_MIRROR, 5, G_TX_NOLOD);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 31 << 2, 31 << 2);
    gSPVertex(gfx++, 0x01000050, 4, 5);
    gSP2Triangles(gfx++, 5, 6, 7, 0, 5, 7, 8, 0);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    for (i = 0; i < Hu3DBufNum; i++) {
        anim->vtx[i] = HuMemDirectMalloc(9 * sizeof(Vtx));
        HuMemCopy(limboDance_FlameVtx, anim->vtx[i], 9 * sizeof(Vtx));
    }
    anim->texDl = HuMemDirectMalloc(size);
    HuMemCopy(start, anim->texDl, size);
    HuMemDirectFree(start);
    start = gfx = HuMemDirectMalloc(0x10000);
    gDPPipeSync(gfx++);
    gDPSetPrimColor(gfx++, 0, 0, anim->r, anim->g, anim->b, anim->a);
    gDPSetTextureFilter(gfx++, limboDance_FilterTbl[(anim->flags & 0x18) >> 3]);
    data = HuSprResTbl[anim->animNo];
    frame = &data->images[anim->pattern];
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal16(gfx++, 0, data->palette);
    gSPSegment(gfx++, 0x02, osVirtualToPhysical(frame->pixels));
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(anim->vtx[0]));
    gSPDisplayList(gfx++, anim->texDl);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    for (i = 0; i < Hu3DBufNum; i++) {
        anim->drawDl[i] = HuMemDirectMalloc(size);
        HuMemCopy(start, anim->drawDl[i], size);
    }
    HuMemDirectFree(start);
    return no;
}

// Moves the corners of the flame.
void limboDance_FlatAnimFlameMove(s32 id, f32 size, f32 angle) {
    FlatAnim *anim = &D_80103298[id];
    s32 alpha;

    if (size > 8.0) {
        anim->vtx[Hu3DBufNo][0].v.ob[0] = limboDance_FlameVtx[0].v.ob[0] + sindf(angle) * size * 1.25;
        anim->vtx[Hu3DBufNo][0].v.ob[1] = limboDance_FlameVtx[0].v.ob[1] + cosdf(360.0f - angle) * -size * 1.75;
        anim->vtx[Hu3DBufNo][1].v.ob[0] = limboDance_FlameVtx[1].v.ob[0] + sindf(angle) * size * 1.25;
        anim->vtx[Hu3DBufNo][1].v.ob[1] = limboDance_FlameVtx[1].v.ob[1] + cosdf(angle) * size * 1.75;
        anim->vtx[Hu3DBufNo][5].v.ob[0] = limboDance_FlameVtx[5].v.ob[0] + sindf(angle) * size * 0.175;
        anim->vtx[Hu3DBufNo][6].v.ob[0] = limboDance_FlameVtx[6].v.ob[0] + sindf(angle) * size * 0.175;
    } else {
        anim->vtx[Hu3DBufNo][0].v.ob[0] = limboDance_FlameVtx[0].v.ob[0] + sindf(angle) * size;
        anim->vtx[Hu3DBufNo][0].v.ob[1] = limboDance_FlameVtx[0].v.ob[1] + cosdf(360.0f - angle) * -size * 2.5;
        anim->vtx[Hu3DBufNo][1].v.ob[0] = limboDance_FlameVtx[1].v.ob[0] + sindf(-angle) * size;
        anim->vtx[Hu3DBufNo][1].v.ob[1] = limboDance_FlameVtx[1].v.ob[1] + cosdf(angle) * size * 2.5;
        anim->vtx[Hu3DBufNo][5].v.ob[0] = limboDance_FlameVtx[5].v.ob[0] + sindf(angle) * size * 0.075;
        anim->vtx[Hu3DBufNo][6].v.ob[0] = limboDance_FlameVtx[6].v.ob[0] + sindf(angle) * size * 0.075;
    }
    anim->vtx[Hu3DBufNo][4].v.ob[0] = limboDance_FlameVtx[4].v.ob[0] + sindf(angle) * size * 0.2;
    alpha = -sindf(2.0f * angle) * 55.0f;
    anim->vtx[Hu3DBufNo][4].v.cn[3] = limboDance_FlameVtx[4].v.cn[3] + alpha;
}

// Makes the display list for a picture. Returns its number, or -1.
s16 limboDance_FlatAnimCreate(s16 animNo, u8 flags) {
    FlatAnim *anim;
    LimboSprite *data;
    LimboSpriteImage *frame;
    Gfx *start;
    Gfx *gfx;
    Vtx *verts;
    Vtx *vtx;
    s32 size;
    s16 no;
    s16 w;
    s16 h;
    s16 left;
    s16 top;
    s16 bottom;
    s16 i;

    for (no = 0; no < limboDance_FlatAnimNum; no++) {
        if (D_80103298[no].texDl == ((Gfx *)-1)) {
            break;
        }
    }
    if (no == limboDance_FlatAnimNum) {
        return -1;
    }
    anim = &D_80103298[no];
    anim->animNo = animNo;
    anim->flags = flags;
    start = gfx = HuMemDirectMalloc(0x10000);
    verts = vtx = HuMemDirectMalloc(8 * sizeof(Vtx));
    gDPPipeSync(gfx++);
    data = HuSprResTbl[anim->animNo];
    if (data->pixelBits & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
        gDPSetBlendColor(gfx++, 1, 1, 1, 1);
    } else if (anim->a == 255) {
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2);
        gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    } else {
        gDPSetBlendColor(gfx++, 0, 0, 0, 1);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
        gDPSetCombineLERP(gfx++, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
    }
    frame = &data->images[anim->pattern];
    w = frame->width;
    h = frame->height;
    if (data->pixelBits & 0x8000) {
        gDPLoadTextureBlock_4b(gfx++, 0x02000000, G_IM_FMT_I, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, ((w) <= 2 ? 1 : (w) <= 4 ? 2 : (w) <= 8 ? 3 : (w) <= 16 ? 4 : (w) <= 32 ? 5 : (w) <= 64 ? 6 : (w) <= 128 ? 7 : (w) <= 256 ? 8 : 9), ((h) <= 2 ? 1 : (h) <= 4 ? 2 : (h) <= 8 ? 3 : (h) <= 16 ? 4 : (h) <= 32 ? 5 : (h) <= 64 ? 6 : (h) <= 128 ? 7 : (h) <= 256 ? 8 : 9), G_TX_NOLOD, G_TX_NOLOD);
    } else if (data->pixelBits <= 16) {
        gDPLoadTextureBlock_4b(gfx++, 0x02000000, G_IM_FMT_CI, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, ((w) <= 2 ? 1 : (w) <= 4 ? 2 : (w) <= 8 ? 3 : (w) <= 16 ? 4 : (w) <= 32 ? 5 : (w) <= 64 ? 6 : (w) <= 128 ? 7 : (w) <= 256 ? 8 : 9), ((h) <= 2 ? 1 : (h) <= 4 ? 2 : (h) <= 8 ? 3 : (h) <= 16 ? 4 : (h) <= 32 ? 5 : (h) <= 64 ? 6 : (h) <= 128 ? 7 : (h) <= 256 ? 8 : 9), G_TX_NOLOD, G_TX_NOLOD);
    } else {
        gDPLoadTextureBlock(gfx++, 0x02000000, G_IM_FMT_CI, G_IM_SIZ_8b, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, ((w) <= 2 ? 1 : (w) <= 4 ? 2 : (w) <= 8 ? 3 : (w) <= 16 ? 4 : (w) <= 32 ? 5 : (w) <= 64 ? 6 : (w) <= 128 ? 7 : (w) <= 256 ? 8 : 9), ((h) <= 2 ? 1 : (h) <= 4 ? 2 : (h) <= 8 ? 3 : (h) <= 16 ? 4 : (h) <= 32 ? 5 : (h) <= 64 ? 6 : (h) <= 128 ? 7 : (h) <= 256 ? 8 : 9), G_TX_NOLOD, G_TX_NOLOD);
    }
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
    bottom = -h;
    left = -frame->centerX;
    top = frame->centerY;
    gSPEndDisplayList(gfx++);
    vtx->n.ob[0] = left;
    vtx->n.ob[1] = top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = 0;
    vtx->n.tc[1] = 0;
    vtx->n.a = 255;
    vtx++;
    vtx->n.ob[0] = left;
    vtx->n.ob[1] = bottom + top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = 0;
    vtx->n.tc[1] = (-bottom - 1) << 6;
    vtx->n.a = 255;
    vtx++;
    vtx->n.ob[0] = w + left;
    vtx->n.ob[1] = bottom + top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = (w - 1) << 6;
    vtx->n.tc[1] = (-bottom - 1) << 6;
    vtx->n.a = 255;
    vtx++;
    vtx->n.ob[0] = w + left;
    vtx->n.ob[1] = top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = (w - 1) << 6;
    vtx->n.tc[1] = 0;
    vtx->n.a = 255;
    size = (u32)gfx - (u32)start;
    for (i = 0; i < Hu3DBufNum; i++) {
        anim->vtx[i] = HuMemDirectMalloc(8 * sizeof(Vtx));
        HuMemCopy(verts, anim->vtx[i], 8 * sizeof(Vtx));
    }
    anim->texDl = HuMemDirectMalloc(size);
    HuMemCopy(start, anim->texDl, size);
    HuMemDirectFree(start);
    HuMemDirectFree(verts);
    start = gfx = HuMemDirectMalloc(0x10000);
    gDPPipeSync(gfx++);
    gDPSetPrimColor(gfx++, 0, 0, anim->r, anim->g, anim->b, anim->a);
    gDPSetTextureFilter(gfx++, limboDance_FilterTbl[(anim->flags & 0x18) >> 3]);
    if (data->pixelBits & 0x8000) {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
    } else {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (data->pixelBits <= 16) {
            gDPLoadTLUT_pal16(gfx++, 0, data->palette);
        } else {
            gDPLoadTLUT_pal256(gfx++, data->palette);
        }
    }
    gSPSegment(gfx++, 0x02, osVirtualToPhysical(frame->pixels));
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(anim->vtx[0]));
    gSPDisplayList(gfx++, anim->texDl);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    for (i = 0; i < Hu3DBufNum; i++) {
        anim->drawDl[i] = HuMemDirectMalloc(size);
        HuMemCopy(start, anim->drawDl[i], size);
    }
    HuMemDirectFree(start);
    return no;
}

void limboDance_FlatAnimBankSet(s16 id, s16 value) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->pattern = value;
        anim->time = 0;
    }
}

void limboDance_FlatAnimSpeedSet(s16 id, f32 value) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->speed = value;
    }
}

void limboDance_FlatAnimPosSet(s16 id, f32 x, f32 y, f32 z) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->pos.x = x;
        anim->pos.y = y;
        anim->pos.z = z;
    }
}

void limboDance_FlatAnimScaleSet(s16 id, f32 x, f32 y, f32 z) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->scale.x = x;
        anim->scale.y = y;
        anim->scale.z = z;
    }
}

void limboDance_FlatAnimRotSet(s16 id, f32 x, f32 y, f32 z) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->rot.x = x;
        anim->rot.y = y;
        anim->rot.z = z;
    }
}

void limboDance_FlatAnimAttrSet(s16 id, s32 flags) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->flags = flags | anim->flags;
    }
}

Vtx *limboDance_FlatAnimVtxGet(s16 id, s32 bufNo) {
    FlatAnim *anim;
    Vtx *vtx;

    if (id != -1) {
        anim = &D_80103298[id];
        vtx = anim->vtx[bufNo];
    } else {
        vtx = NULL;
    }
    return vtx;
}

void limboDance_FlatAnimColorSet(s16 id, u8 r, u8 g, u8 b, s32 a) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->r = r;
        anim->g = g;
        anim->b = b;
        anim->a = a;
    }
}

// Frees the display lists of a picture.
void limboDance_FlatAnimKill(s16 id) {
    FlatAnim *anim;
    s32 i;

    if (id != -1) {
        anim = &D_80103298[id];
        if (anim->texDl != ((Gfx *)-1)) {
            for (i = 0; i < Hu3DBufNum; i++) {
                HuMemDirectFree(anim->vtx[i]);
                HuMemDirectFree(anim->drawDl[i]);
            }
            HuMemDirectFree(anim->texDl);
            anim->texDl = ((Gfx *)-1);
            anim->hmf = NULL;
            anim->type = 0;
            anim->flags = 0;
            anim->animNo = 0;
            anim->a = anim->r = anim->g = anim->b = 255;
            anim->time = 0;
            anim->pattern = 0;
            anim->unk26 = 0;
            anim->pos.x = anim->pos.y = anim->pos.z = 0.0f;
            anim->scale.x = anim->scale.y = anim->scale.z = 0.0f;
            anim->speed = 1.0f;
        }
    }
}

typedef struct {
               void *pixels;
               u16 width;
               u16 height;
               u16 centerX;
               u16 centerY;
} HuSprBitmap;
typedef struct HuSprCelFrame {
               u16 imageNo;
               u16 time;
               u8 ofsX;
               u8 ofsY;
               u8 flip;
               u8 unk07;
} HuSprCelFrame;
typedef struct HuSprCelAnm {
               u16 frameNum;
               u16 unk02;
               HuSprCelFrame *frames;
} HuSprCelAnm;
typedef struct {
               HuSprBitmap *images;
               HuSprCelAnm **anims;
               void *firstPixels;
               void *palette;
               u16 imageNum;
               u16 animNum;
               s16 width;
               s16 height;
               u16 pixelBits;
               u16 palColorNum;
} HuSprRes;

// Goes to the next picture of each sprite and builds its display list.
void limboDance_FlatAnimAnimMain(void) {
    FlatAnim *anim;
    HuSprRes *data;
    HuSprBitmap *frame;
    HuSprCelAnm *cel;
    Gfx *gfx;
    s32 wait;
    s32 num;
    s16 i;
    s16 j;

    for (i = 0; i < limboDance_FlatAnimNum; i++) {
        anim = &D_80103298[i];
        if (anim->texDl == ((Gfx *)-1) || anim->type != 0 || (anim->flags & 0x20)) {
            continue;
        }
        gfx = anim->drawDl[Hu3DBufNo];
        gDPPipeSync(gfx++);
        gDPSetPrimColor(gfx++, 0, 0, anim->r, anim->g, anim->b, anim->a);
        gDPSetTextureFilter(gfx++, limboDance_FilterTbl[(anim->flags & 0x18) >> 3]);
        data = HuSprResTbl[anim->animNo];
        frame = &data->images[anim->pattern];
        if (data->pixelBits & 0x8000) {
            gDPSetTextureLUT(gfx++, G_TT_NONE);
        } else {
            gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            if (data->pixelBits <= 16) {
                gDPLoadTLUT_pal16(gfx++, 0, data->palette);
            } else {
                gDPLoadTLUT_pal256(gfx++, data->palette);
            }
        }
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(frame->pixels));
        gSPSegment(gfx++, 0x01, osVirtualToPhysical(anim->vtx[Hu3DBufNo]));
        gSPDisplayList(gfx++, anim->texDl);
        gSPEndDisplayList(gfx++);
        if (anim->flags & 0x01) {
            continue;
        }
        wait = 8;
        if (data->anims != NULL) {
            cel = data->anims[0];
            wait = (s16)cel->frames[anim->pattern].time;
            num = cel->frameNum;
        } else {
            num = data->imageNum;
        }
        for (j = 0; j < 2; j++) {
            anim->time += anim->speed;
            if (anim->time > wait) {
                anim->pattern++;
                anim->time -= wait;
                if (anim->pattern + 1 >= num) {
                    if (anim->flags & 0x04) {
                        limboDance_FlatAnimAttrSet(i, 0x20);
                        break;
                    }
                    if (anim->flags & 0x40) {
                        limboDance_FlatAnimKill(i);
                        break;
                    }
                    if (anim->flags & 0x02) {
                        anim->pattern--;
                        break;
                    }
                    anim->pattern = 0;
                }
            }
        }
    }
}

extern void guMtxL2F(float mf[4][4], Mtx *m);
typedef struct CameraMtxs {
    char unk_000[0xF8];
    struct {
        Mtx proj;
        Mtx lookAt;
    } mtxs[8];
} CameraMtxs;
typedef struct HmfHead {
    Gfx **dispList;
    void *vtx;
    Vtx *vtxBuf[4];
} HmfHead;

// Builds the display list with the place of every sprite. Without flag 0x80 they are not turned to the camera.
void limboDance_FlatAnimDraw(void) {
    Mtx lookAt;
    Mtx camMtx;
    Matrix4f mtx;
    Matrix4f inverse;
    Matrix4f scale;
    Vec eye;
    Vec at;
    Vec up;
    FlatAnim *anim;
    HmfHead *hmf;
    Gfx *gfx;
    Mtx *animMtx;
    f32 rotX;
    f32 rotY;
    s32 i;

    limboDance_FlatAnimAnimMain();
    hmf = (HmfHead *)HmfModelData[limboDance_FlatAnimModel].hmf;
    *hmf->dispList = limboDance_FlatAnimDl[limboDance_BufNo];
    gfx = limboDance_FlatAnimDl[limboDance_BufNo];
    animMtx = limboDance_FlatAnimMtx[limboDance_BufNo];
    camMtx = ((CameraMtxs *)gCameraList)->mtxs[Hu3DCamBufNo].lookAt;
    rotX = CRot.x;
    rotY = CRot.y;
    eye.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    eye.y = Center.y + -sindf(rotX) * CZoom;
    eye.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    guLookAt(&lookAt, eye.x, eye.y, eye.z, at.x, at.y, at.z, up.x, up.y, up.z);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_FOG | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetBlendColor(gfx++, 0, 0, 0, 1);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    for (i = 0; i < limboDance_FlatAnimNum; i++) {
        anim = &D_80103298[i];
        if (anim->texDl == ((Gfx *)-1) || (anim->flags & 0x20)) {
            continue;
        }
        guMtxL2F(mtx, &lookAt);
        MtxTranslate(mtx, anim->pos.x, anim->pos.y, anim->pos.z);
        MtxRotate(mtx, anim->rot.x, anim->rot.y, anim->rot.z);
        MtxScale(mtx, anim->scale.x, anim->scale.y, anim->scale.z);
        if (!(anim->flags & 0x80)) {
            scale[0][0] = anim->scale.x;
            scale[1][1] = anim->scale.y;
            scale[2][2] = anim->scale.z;
            scale[3][3] = 1.0f;
            scale[0][1] = scale[0][2] = scale[0][3] = scale[1][0] = scale[1][2] = scale[1][3] =
                scale[2][0] = scale[2][1] = scale[2][3] = scale[3][0] = scale[3][1] = scale[3][2] = 0.0f;
            MtxReset(mtx, inverse);
            MtxMult(scale, inverse, mtx);
        }
        if (anim->type != 0) {
            gSPSegment(gfx++, 0x01, osVirtualToPhysical(((HmfHead *)anim->hmf)->vtxBuf[Hu3DBufNo]));
        }
        HuMtxF2L(mtx, animMtx);
        gSPMatrix(gfx++, osVirtualToPhysical(animMtx++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(gfx++, anim->drawDl[Hu3DBufNo]);
    }
    gSPMatrix(gfx++, osVirtualToPhysical(&camMtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPEndDisplayList(gfx++);
}

void limboDance_FlatAnimClose(void) {
    s32 i;

    for (i = 0; i < limboDance_FlatAnimNum; i++) {
        limboDance_FlatAnimKill(i);
    }
    HuMemDirectFree(D_80103298);
    for (i = 0; i < 3; i++) {
        HuMemDirectFree(limboDance_FlatAnimDl[i]);
        HuMemDirectFree(limboDance_FlatAnimMtx[i]);
    }
}
