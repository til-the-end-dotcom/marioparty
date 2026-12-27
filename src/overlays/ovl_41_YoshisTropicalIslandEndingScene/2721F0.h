#include "common.h"

extern Object *yoshisTropicalIslandEndingScene_ModelObj[];

extern Gfx* gMainGfxPos;
extern Gfx yoshisTropicalIslandEndingScene_ZClearDL[];
// x is the height of the floor, y the acceleration and z the time.
extern Vec3f yoshisTropicalIslandEndingScene_DropWork[];
void yoshisTropicalIslandEndingScene_KoopaStarDive(omObjData *arg0);
void yoshisTropicalIslandEndingScene_KoopaPlayerJump(omObjData*);
void yoshisTropicalIslandEndingScene_KoopaStarLeave(omObjData *arg0);
// Entry 14 of ModelObj.
extern Object* yoshisTropicalIslandEndingScene_VolcanoObj;
void yoshisTropicalIslandEndingScene_VolcanoExplode(omObjData*);
void yoshisTropicalIslandEndingScene_KoopaFlyTurn(omObjData*);

typedef struct StarCenter {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} StarCenter; // size 0xC

// omObjData as far as it is needed here.
typedef struct TaskWork {
    /* 0x00 */ char pad_00[0x18];
    /* 0x18 */ s32 transX;
    /* 0x1C */ s32 transY;
    /* 0x20 */ s32 transZ;
    /* 0x24 */ s32 rotX;
    /* 0x28 */ s32 rotY;
    /* 0x2C */ char pad_2C[0x8];
    /* 0x34 */ f32 scaleY;
    /* 0x38 */ char pad_38[0x14];
    /* 0x4C */ u8 work0;
    /* 0x4D */ s8 work1;
} TaskWork;

typedef struct TrailModelInfo {
    /* 0x00 */ char pad_00[0x40];
    /* 0x40 */ s16 *model;
} TrailModelInfo;

typedef struct TrailModelObj {
    /* 0x00 */ char pad_00[0x3C];
    /* 0x3C */ TrailModelInfo *omObj1;
} TrailModelObj;

typedef struct TrailData {
    /* 0x00 */ char pad_00[0x4];
    /* 0x04 */ TrailModelObj *obj;
} TrailData;

// TaskObj from entry 6 on.
typedef struct TaskObj6Work {
    /* 0x00 */ omObjData *obj6;
    /* 0x04 */ omObjData *obj7;
    /* 0x08 */ omObjData *obj8;
    /* 0x0C */ omObjData *obj9;
    /* 0x10 */ s32 obj10;
    /* 0x14 */ s32 obj11;
    /* 0x18 */ s32 obj12;
    /* 0x1C */ s32 obj13;
    /* 0x20 */ s32 obj14;
    /* 0x24 */ s32 obj15;
} TaskObj6Work;

typedef struct DropData {
    /* 0x00 */ s32 floorY;
    /* 0x04 */ f32 accel;
    /* 0x08 */ f32 time;
} DropData;

typedef struct ModelInfo {
    /* 0x00 */ char pad_00[0x40];
    /* 0x40 */ s16 *model;
} ModelInfo;

typedef struct ModelRef {
    /* 0x00 */ char pad_00[0x3C];
    /* 0x3C */ ModelInfo *omObj1;
} ModelRef;

// ModelObj from entry 13 on.
typedef struct ModelObj13Work {
    /* 0x00 */ ModelRef *obj13;
    /* 0x04 */ char pad_04[0x4];
    /* 0x08 */ s32 obj15;
} ModelObj13Work;

extern s32 yoshisTropicalIslandEndingScene_StarNumTbl[];
extern StarCenter yoshisTropicalIslandEndingScene_StarCenterTbl[];
extern f32 yoshisTropicalIslandEndingScene_StarRadiusTbl[];
extern f32 yoshisTropicalIslandEndingScene_StarScaleTbl[];
extern s32 yoshisTropicalIslandEndingScene_KoopaCharMotTbl[];
extern const Vec3f yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[];
extern u8 yoshisTropicalIslandEndingScene_BoardNo;
extern TaskWork *yoshisTropicalIslandEndingScene_TaskObj1[];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj2[];
extern TaskObj6Work yoshisTropicalIslandEndingScene_TaskObj6;
extern DropData yoshisTropicalIslandEndingScene_DropWork1;
extern TrailData *yoshisTropicalIslandEndingScene_Trail[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj1[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj4[];
extern ModelObj13Work yoshisTropicalIslandEndingScene_ModelObj13;

typedef struct EndingCamera {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f at;
    /* 0x18 */ Vec3f up;
    /* 0x24 */ char pad_24[0x14];
} EndingCamera; // sizeof 0x38

extern EndingCamera yoshisTropicalIslandEndingScene_KoopaCamera[2];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj[];
extern s32 yoshisTropicalIslandEndingScene_KoopaMotTbl[];
extern Vec3f yoshisTropicalIslandEndingScene_KoopaViewScale;
extern Vec3f yoshisTropicalIslandEndingScene_KoopaViewTrans;

typedef struct EndingModel_YoshisTropicalIslandEndingScene {
    /* 0x00 */ s32 model;
    /* 0x04 */ s32 *motions;
    /* 0x08 */ Vec3f pos;
} EndingModel_YoshisTropicalIslandEndingScene; // sizeof 0x14

extern const EndingModel_YoshisTropicalIslandEndingScene yoshisTropicalIslandEndingScene_KoopaGuestTbl[];
extern const EndingModel_YoshisTropicalIslandEndingScene yoshisTropicalIslandEndingScene_KoopaGuestGoalTbl[];
extern s32 yoshisTropicalIslandEndingScene_KoopaKinopioMotTbl[];
extern s32 yoshisTropicalIslandEndingScene_KoopaNokoMotTbl[];
