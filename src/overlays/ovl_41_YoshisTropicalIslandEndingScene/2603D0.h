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

typedef struct StarEndPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ char pad_04[0x4];
    /* 0x08 */ f32 z;
} StarEndPos;

typedef struct CastModels {
    /* 0x00 */ s32 model[5];
} CastModels;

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

typedef struct ModelHeadInfo {
    /* 0x00 */ char pad_00[0x40];
    /* 0x40 */ s16 *model;
} ModelHeadInfo;

typedef struct ModelHead {
    /* 0x00 */ char pad_00[0xA];
    /* 0x0A */ u16 flags;
    /* 0x0C */ f32 posX;
    /* 0x10 */ char pad_10[0x2C];
    /* 0x3C */ ModelHeadInfo *omObj1;
} ModelHead;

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

extern s32 yoshisTropicalIslandEndingScene_DonkeyStarNum;
extern StarCenter yoshisTropicalIslandEndingScene_StarCenterTbl[];
extern f32 yoshisTropicalIslandEndingScene_StarRadiusTbl[];
extern f32 yoshisTropicalIslandEndingScene_StarScaleTbl[];
extern s32 yoshisTropicalIslandEndingScene_StarBackTbl[];
extern StarEndPos yoshisTropicalIslandEndingScene_DonkeyStarEnd;
extern Vec3f yoshisTropicalIslandEndingScene_DonkeyChestPos1;
extern Vec3f yoshisTropicalIslandEndingScene_DonkeyChestPos2;
extern Vec3f yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[];
extern Vec3f yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[];
extern Vec3f yoshisTropicalIslandEndingScene_DonkeyCamera[];
extern Vec3f yoshisTropicalIslandEndingScene_DonkeyRollPosTbl[];
extern Vec3f yoshisTropicalIslandEndingScene_DonkeyStarPos;
extern s32 yoshisTropicalIslandEndingScene_DonkeyCharMotTbl[];
extern s32 yoshisTropicalIslandEndingScene_DonkeyCharMotTbl2[];
extern s32 yoshisTropicalIslandEndingScene_DonkeyTexAnim;
extern u8 yoshisTropicalIslandEndingScene_BoardNo;
extern TaskWork *yoshisTropicalIslandEndingScene_TaskObj1[];
extern TaskObj6Work yoshisTropicalIslandEndingScene_TaskObj6;
extern TrailData *yoshisTropicalIslandEndingScene_Trail[];
extern s32 yoshisTropicalIslandEndingScene_EffSlot;
// Entries 1 and on of ModelObj. The other names with a number are like it.
extern Object *yoshisTropicalIslandEndingScene_ModelObj1[];
extern ModelHead *yoshisTropicalIslandEndingScene_ModelObj7;
extern Object *yoshisTropicalIslandEndingScene_ModelObj8[];
extern ModelObj13Work yoshisTropicalIslandEndingScene_ModelObj13;
extern Object *yoshisTropicalIslandEndingScene_ModelObj11[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj3[];
extern Vec3f yoshisTropicalIslandEndingScene_DonkeyStarSpeed;
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj[];
