typedef struct StarCenter {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} StarCenter; // size 0xC

typedef struct SprPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} SprPos; // size 0x8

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
extern s32 yoshisTropicalIslandEndingScene_StarBackTbl[];
extern s32 yoshisTropicalIslandEndingScene_EternalCharMotTbl[];
extern Vec3f yoshisTropicalIslandEndingScene_EternalGoalTbl[];
extern f32 yoshisTropicalIslandEndingScene_EternalScaleTbl[];
extern s16 yoshisTropicalIslandEndingScene_EternalModelTbl[];
extern Vec3f yoshisTropicalIslandEndingScene_EternalPathTbl[];
extern Process *yoshisTropicalIslandEndingScene_EternalCameraProc;
extern Vec3f yoshisTropicalIslandEndingScene_EternalKoopaPos;
extern s32 yoshisTropicalIslandEndingScene_EternalCharSprTbl[];
extern SprPos yoshisTropicalIslandEndingScene_EternalCharSprPosTbl[];
extern s16 yoshisTropicalIslandEndingScene_EternalTexSize[];
extern s32 D_80110284_YoshisTropicalIslandEndingScene;
extern s32 D_80110288_YoshisTropicalIslandEndingScene;
extern u8 yoshisTropicalIslandEndingScene_BoardNo;
extern s32 yoshisTropicalIslandEndingScene_ModelNo15;
// Lower half of ModelNo15.
extern s16 yoshisTropicalIslandEndingScene_ModelNo15Low;
extern TaskWork *yoshisTropicalIslandEndingScene_TaskObj1[];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj6[];
extern void *yoshisTropicalIslandEndingScene_Trail[];
extern s32 yoshisTropicalIslandEndingScene_Trail4[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj4[];
extern ModelObj13Work yoshisTropicalIslandEndingScene_ModelObj13;
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj[];
extern s32 yoshisTropicalIslandEndingScene_EternalKoopaMotTbl[];
extern s32 yoshisTropicalIslandEndingScene_EternalMiniKoopaMotTbl[];
