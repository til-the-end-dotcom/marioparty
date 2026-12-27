typedef struct StarCenter {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} StarCenter; // size 0xC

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
extern Vec3f yoshisTropicalIslandEndingScene_YoshiPairPosTbl[];
extern Vec3f yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[];
extern Vec3f yoshisTropicalIslandEndingScene_YoshiFishPosTbl[];
extern s32 yoshisTropicalIslandEndingScene_YoshiCharMotTbl[];
extern s32 yoshisTropicalIslandEndingScene_YoshiCharMotTbl2[];
extern u8 yoshisTropicalIslandEndingScene_BoardNo;
extern s32 yoshisTropicalIslandEndingScene_ModelNo10[];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj2[];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj5[];
extern TaskObj6Work yoshisTropicalIslandEndingScene_TaskObj6;
extern s32 yoshisTropicalIslandEndingScene_Trail2;
extern s32 yoshisTropicalIslandEndingScene_Trail8[];
extern s32 yoshisTropicalIslandEndingScene_EffSlot;
extern Object *yoshisTropicalIslandEndingScene_ModelObj1[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj4[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj6[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj8[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj5[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj2[];

typedef struct StarRingWork {
    /* 0x00 */ char pad_00[0x18];
    /* 0x18 */ f32 radius;
    /* 0x1C */ f32 count;
    /* 0x20 */ char pad_20[8];
    /* 0x28 */ f32 angle;
    /* 0x2C */ f32 swing;
    /* 0x30 */ f32 scale;
    /* 0x34 */ char pad_34[4];
    /* 0x38 */ f32 offsetZ;
    /* 0x3C */ char pad_3C[0x10];
    /* 0x4C */ u8 time;
    /* 0x4D */ char pad_4D[2];
    /* 0x4F */ u8 mode;
} StarRingWork;
extern s32 *yoshisTropicalIslandEndingScene_YoshiPairMotTbl[];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj[];
