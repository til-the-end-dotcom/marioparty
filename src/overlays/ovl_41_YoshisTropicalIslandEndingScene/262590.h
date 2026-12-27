typedef struct StarCenter {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} StarCenter; // size 0xC

typedef struct PeachPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} PeachPos; // size 0xC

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

typedef struct PakkunPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} PakkunPos;

typedef struct LoserPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} LoserPos;

typedef struct SecondCastModels {
    /* 0x00 */ s32 model[6];
} SecondCastModels;

typedef struct SecondCastMotions {
    /* 0x00 */ s32 motions[6];
} SecondCastMotions;

extern s32 yoshisTropicalIslandEndingScene_StarNumTbl[];
extern StarCenter yoshisTropicalIslandEndingScene_StarCenterTbl[];
extern f32 yoshisTropicalIslandEndingScene_StarRadiusTbl[];
extern f32 yoshisTropicalIslandEndingScene_StarScaleTbl[];
extern s32 yoshisTropicalIslandEndingScene_StarBackTbl[];
extern s32 yoshisTropicalIslandEndingScene_PeachHitModel1;
extern s32 yoshisTropicalIslandEndingScene_PeachHitModel2;
extern PeachPos yoshisTropicalIslandEndingScene_PeachPosTbl[];
extern PakkunPos yoshisTropicalIslandEndingScene_PeachPakkunPos;
extern LoserPos yoshisTropicalIslandEndingScene_PeachLoserPos;
extern s32 yoshisTropicalIslandEndingScene_PeachCharMotTbl[];
extern s32 yoshisTropicalIslandEndingScene_PeachFrontGroup;
// Lower half of PeachFrontGroup.
extern s16 yoshisTropicalIslandEndingScene_PeachFrontGroupNo;
extern s32 yoshisTropicalIslandEndingScene_PeachFrontAnim;
// Lower half of PeachFrontAnim.
extern s16 yoshisTropicalIslandEndingScene_PeachFrontAnimNo;
extern u8 yoshisTropicalIslandEndingScene_BoardNo;
extern TrailData *yoshisTropicalIslandEndingScene_Trail[];
extern s32 yoshisTropicalIslandEndingScene_Trail4[];
extern s32 yoshisTropicalIslandEndingScene_EffSlot;
extern Object *yoshisTropicalIslandEndingScene_ModelObj4[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj[];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj[];
extern s32 yoshisTropicalIslandEndingScene_NokoMotTbl[];
extern s32 yoshisTropicalIslandEndingScene_KinopioMotTbl[];
extern s32 yoshisTropicalIslandEndingScene_PeachPakkunMotTbl[];
