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

typedef struct CameraPathModel {
    /* 0x00 */ s32 eye;
    /* 0x04 */ s32 at;
} CameraPathModel;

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

extern s32 yoshisTropicalIslandEndingScene_StarNumTbl[];
extern StarCenter yoshisTropicalIslandEndingScene_StarCenterTbl[];
extern f32 yoshisTropicalIslandEndingScene_StarRadiusTbl[];
extern f32 yoshisTropicalIslandEndingScene_StarScaleTbl[];
extern s32 yoshisTropicalIslandEndingScene_MarioCharMotTbl[];
extern s32 yoshisTropicalIslandEndingScene_MarioKinopioMotTbl[];
extern s32 yoshisTropicalIslandEndingScene_MarioNokoMotTbl[];
extern Vec3f yoshisTropicalIslandEndingScene_MarioRainbowPos[];
extern Vec3f yoshisTropicalIslandEndingScene_MarioStarPosTbl[];
typedef struct MarioGuest {
    /* 0x00 */ s32 model;
    /* 0x04 */ s32 *motions;
    /* 0x08 */ Vec3f pos;
} MarioGuest; // sizeof 0x14
// Position, target and up vector.
extern Vec3f yoshisTropicalIslandEndingScene_MarioCamera[3];
extern f32 yoshisTropicalIslandEndingScene_MarioCameraAngle;
extern u8 yoshisTropicalIslandEndingScene_BoardNo;
extern s32 yoshisTropicalIslandEndingScene_ModelNo[];
extern s32 yoshisTropicalIslandEndingScene_ModelNo2[];
extern CameraPathModel yoshisTropicalIslandEndingScene_LuigiPathModel;
extern TaskWork *yoshisTropicalIslandEndingScene_TaskObj1[];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj2[];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj3[];
extern TaskObj6Work yoshisTropicalIslandEndingScene_TaskObj6;
extern TrailData *yoshisTropicalIslandEndingScene_Trail[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj1[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj4[];
extern f32 yoshisTropicalIslandEndingScene_MarioCameraNear;
extern f32 yoshisTropicalIslandEndingScene_MarioCameraFar;
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj[];
