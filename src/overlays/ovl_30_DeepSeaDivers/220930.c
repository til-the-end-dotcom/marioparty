// Deep Sea Divers: two groups of three fish, and the surface of the water.

#include "common.h"

s32 deepSeaDivers_Rand(void);
void deepSeaDivers_FishResetTrail(omObjData *obj, s16 no);
extern s16 deepSeaDivers_FishTrailNo;

// Two groups of three fish.
void deepSeaDivers_FishCreate(omObjData *obj) {
    s16 i;

    for (i = 0; i < 5; i++) {
        obj->model[i + 1] = Hu3DModelLink(obj->model[0]);
    }
    Hu3DModelAttrChange(obj->model[2], 0x4, 0x4);
    Hu3DModelAttrChange(obj->model[5], 0x4, 0x4);
    for (i = 0; i < 2; i++) {
        deepSeaDivers_FishResetTrail(obj, i);
    }
    deepSeaDivers_FishTrailNo = 0;
}

typedef struct FishWork {
               Vec pos;
               Vec rot;
               char unk18[0x18];
               f32 speed;
               char unk34[0xC];
} FishWork;
extern FishWork deepSeaDivers_Fish[2];
extern f32 deepSeaDivers_FishScale[2];

// Lets a fish start again at one side with another speed and size.
void deepSeaDivers_FishReset(s16 no, s16 isLeft) {
    if (isLeft) {
        deepSeaDivers_Fish[no].pos.x = 2990.0f;
        deepSeaDivers_Fish[no].speed = -((((u32)deepSeaDivers_Rand() * (5)) >> 16) + 8 + deepSeaDivers_FishScale[no] * 10.0f);
        deepSeaDivers_Fish[no].rot.y = 0.0f;
    } else {
        deepSeaDivers_Fish[no].pos.x = -2990.0f;
        deepSeaDivers_Fish[no].speed = (((u32)deepSeaDivers_Rand() * (5)) >> 16) + 8 + deepSeaDivers_FishScale[no] * 10.0f;
        deepSeaDivers_Fish[no].rot.y = 180.0f;
    }
    deepSeaDivers_Fish[no].pos.y = 550.0f - (((u32)deepSeaDivers_Rand() * (1650)) >> 16) - 100.0;
    deepSeaDivers_FishScale[no] = ((((u32)deepSeaDivers_Rand() * (3)) >> 16) + 5) / 10.0f * 1.5;
    deepSeaDivers_Fish[no].pos.z = -50.0 - deepSeaDivers_FishScale[no] * 50.0;
}

// The last 10 places of the first fish. The two others follow there.
extern FishWork deepSeaDivers_FishTrail[2][10];

// Puts the two fish that follow at the place of the first.
void deepSeaDivers_FishResetTrail(omObjData *obj, s16 no) {
    s16 i;

    deepSeaDivers_FishReset(no, no);
    deepSeaDivers_Fish[no].rot.x = deepSeaDivers_Fish[no].rot.z = 0.0f;
    for (i = 0; i < 10; i++) {
        deepSeaDivers_FishTrail[no][i].pos.x = deepSeaDivers_Fish[no].pos.x;
        deepSeaDivers_FishTrail[no][i].pos.y = deepSeaDivers_Fish[no].pos.y;
        deepSeaDivers_FishTrail[no][i].pos.z = deepSeaDivers_Fish[no].pos.z;
        deepSeaDivers_FishTrail[no][i].rot.x = deepSeaDivers_Fish[no].rot.x;
        deepSeaDivers_FishTrail[no][i].rot.y = deepSeaDivers_Fish[no].rot.y;
        deepSeaDivers_FishTrail[no][i].rot.z = deepSeaDivers_Fish[no].rot.z;
    }
    if ((((u32)deepSeaDivers_Rand() * (2)) >> 16) != 0) {
        Hu3DModelAttrChange(obj->model[no * 3 + 2], 0x4, 0);
    } else {
        Hu3DModelAttrChange(obj->model[no * 3 + 2], 0x4, 0x4);
    }
}

extern s32 deepSeaDivers_FishSpread[3];
extern s32 deepSeaDivers_FishAngle[3];

// The first fish swims, the two others follow its trail.
void deepSeaDivers_FishMain(omObjData *obj) {
    s16 i;
    s16 j;
    s16 no;
    s16 trail;
    s32 first;

    for (i = 0; i < 2; i++) {
        if (deepSeaDivers_FishSpread[i] < deepSeaDivers_Fish[i].speed) {
            deepSeaDivers_FishSpread[i]++;
        }
        if (deepSeaDivers_FishSpread[i] > deepSeaDivers_Fish[i].speed) {
            deepSeaDivers_FishSpread[i]--;
        }
        deepSeaDivers_FishTrail[i][deepSeaDivers_FishTrailNo].pos.x = deepSeaDivers_Fish[i].pos.x;
        deepSeaDivers_FishTrail[i][deepSeaDivers_FishTrailNo].pos.y = deepSeaDivers_Fish[i].pos.y;
        deepSeaDivers_FishTrail[i][deepSeaDivers_FishTrailNo].pos.z = deepSeaDivers_Fish[i].pos.z;
        deepSeaDivers_FishTrail[i][deepSeaDivers_FishTrailNo].rot.y = deepSeaDivers_Fish[i].rot.y;
        deepSeaDivers_FishTrail[i][deepSeaDivers_FishTrailNo].rot.z = deepSeaDivers_Fish[i].rot.z;
        deepSeaDivers_FishAngle[i] += (((u32)deepSeaDivers_Rand() * (3)) >> 16) + 2;
        if (deepSeaDivers_FishAngle[i] > 360) {
            deepSeaDivers_FishAngle[i] = 0;
        }
        deepSeaDivers_Fish[i].pos.x += (sindf(deepSeaDivers_FishAngle[i]) + 1.0f) * deepSeaDivers_Fish[i].speed;
        if (deepSeaDivers_FishAngle[i] < 180) {
            deepSeaDivers_Fish[i].pos.y += 3.0f;
        } else {
            deepSeaDivers_Fish[i].pos.y -= 3.0f;
        }
        if (deepSeaDivers_FishAngle[i] == 180 || deepSeaDivers_FishAngle[i] == 0) {
            deepSeaDivers_Rand();
        }
        if (deepSeaDivers_Fish[i].pos.y > 550.0f) {
            deepSeaDivers_Fish[i].pos.y = 540.0f;
        } else if (deepSeaDivers_Fish[i].pos.y < -1200.0f) {
            deepSeaDivers_Fish[i].pos.y = -1190.0f;
        }
        if (deepSeaDivers_Fish[i].pos.x > 3000.0f || deepSeaDivers_Fish[i].pos.x < -3000.0f) {
            deepSeaDivers_FishReset(i, (((u32)deepSeaDivers_Rand() * (2)) >> 16));
            if ((((u32)deepSeaDivers_Rand() * (2)) >> 16) == 0) {
                Hu3DModelAttrChange(obj->model[i * 3 + 2], 0x4, 0);
            } else {
                Hu3DModelAttrChange(obj->model[i * 3 + 2], 0x4, 0x4);
            }
        }
        if (i == 0) {
            obj->scale.x = deepSeaDivers_FishScale[i];
            obj->scale.y = deepSeaDivers_FishScale[i];
            obj->scale.z = deepSeaDivers_FishScale[i];
            obj->rot.x = deepSeaDivers_Fish[i].rot.x;
            obj->rot.y = deepSeaDivers_Fish[i].rot.y;
            obj->rot.z = deepSeaDivers_Fish[i].rot.z;
            obj->trans.x = deepSeaDivers_Fish[i].pos.x;
            obj->trans.y = deepSeaDivers_Fish[i].pos.y;
            obj->trans.z = deepSeaDivers_Fish[i].pos.z;
        } else {
            Hu3DModelScaleSet(obj->model[i * 3], deepSeaDivers_FishScale[i], deepSeaDivers_FishScale[i], deepSeaDivers_FishScale[i]);
            Hu3DModelRotSet(obj->model[i * 3], deepSeaDivers_Fish[i].rot.x, deepSeaDivers_Fish[i].rot.y, deepSeaDivers_Fish[i].rot.z);
            Hu3DModelPosSet(obj->model[i * 3], deepSeaDivers_Fish[i].pos.x, deepSeaDivers_Fish[i].pos.y, deepSeaDivers_Fish[i].pos.z);
        }
    }
    if (++deepSeaDivers_FishTrailNo >= 10) {
        deepSeaDivers_FishTrailNo = 0;
    }
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 2; i++) {
            first = j * 3 + 1;
            no = i + first;
            if (i == 0) {
                trail = deepSeaDivers_FishTrailNo - 5;
            } else {
                trail = deepSeaDivers_FishTrailNo - 7;
            }
            if (trail < 0) {
                trail += 10;
            }
            Hu3DModelScaleSet(obj->model[no], deepSeaDivers_FishScale[j], deepSeaDivers_FishScale[j], deepSeaDivers_FishScale[j]);
            Hu3DModelRotSet(obj->model[no], deepSeaDivers_FishTrail[j][trail].rot.x, deepSeaDivers_FishTrail[j][trail].rot.y, deepSeaDivers_FishTrail[j][trail].rot.z);
            if (i == 0) {
                Hu3DModelPosSet(obj->model[no], deepSeaDivers_FishTrail[j][trail].pos.x + deepSeaDivers_FishSpread[j] * 3, deepSeaDivers_FishTrail[j][trail].pos.y + deepSeaDivers_FishSpread[j] * 3, deepSeaDivers_FishTrail[j][trail].pos.z + deepSeaDivers_FishSpread[j] * 3);
            } else {
                Hu3DModelPosSet(obj->model[no], deepSeaDivers_FishTrail[j][trail].pos.x - deepSeaDivers_FishSpread[j] * 3, deepSeaDivers_FishTrail[j][trail].pos.y - deepSeaDivers_FishSpread[j] * 3, deepSeaDivers_FishTrail[j][trail].pos.z - deepSeaDivers_FishSpread[j] * 3);
            }
        }
    }
}

extern f32 deepSeaDivers_WaterAngle;
extern u16 deepSeaDivers_WaterTexSize[2];
extern f32 deepSeaDivers_WaterScrollY;
extern f32 deepSeaDivers_WaterScrollX;

void deepSeaDivers_WaterInit(omObjData *obj) {
    Hu3DModelVtxBufferCopy(obj->model[1]);
    deepSeaDivers_WaterAngle = 0.0f;
    HuTexSizeGet("dmy_I8", deepSeaDivers_WaterTexSize);
    deepSeaDivers_WaterScrollX = deepSeaDivers_WaterScrollY = 0.0f;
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
               struct HmfData *hmf;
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
               struct HmfData *hmf;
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
void Hu3DModelObjTexScrollSet(s16 modelId, f32 du, f32 dv, u16 w, u16 h, const char *name, u8 reset);
double fmod(double x, double y);

// Moves the points of the surface to the left and right.
void deepSeaDivers_WaterMain(omObjData *obj) {
    s16 isRight = 0;
    s16 isOdd = 0;
    HmfData *hmf = HmfModelData[obj->model[1]].hmf;
    Vtx *vtx;
    s16 (*src)[8];
    s16 i;

    deepSeaDivers_WaterScrollX -= 0.1f;
    Hu3DModelObjTexScrollSet(obj->model[1], deepSeaDivers_WaterScrollX, deepSeaDivers_WaterScrollY, deepSeaDivers_WaterTexSize[0], deepSeaDivers_WaterTexSize[1], "yura_1_1", 1);
    src = hmf->vtx;
    vtx = hmf->vtxBuf[Hu3DBufNo];
    for (i = 0; i < hmf->vtxNum; i++, vtx++) {
        if (!(i & 3)) {
            if (i & 4) {
                isRight = isOdd ^ 1;
            } else {
                isRight = isOdd;
            }
        }
        if (isRight == 0) {
            vtx->v.ob[0] = (*src)[0] + sindf(deepSeaDivers_WaterAngle) * 40.0;
        } else {
            vtx->v.ob[0] = (*src)[0] - sindf(deepSeaDivers_WaterAngle) * 40.0;
        }
        isRight ^= 1;
        if ((i + 1) % 40 == 0) {
            isOdd ^= 1;
        }
        src++;
    }
    deepSeaDivers_WaterAngle = fmod(deepSeaDivers_WaterAngle + 4.0, 360.0);
}
