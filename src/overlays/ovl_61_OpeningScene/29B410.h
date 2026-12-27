#include "common.h"

void openingScene_CameraAngleSet(Vec3f *arg0, Vec3f *arg1, f32 arg2);
void openingScene_CameraPerspectiveSet(f32, f32, f32);
void openingScene_CameraMain(omObjData*);
extern s16 omdispinfo;
extern s16 omDbgWinNo;
extern s8 omSysPauseEnableFlag;
extern Vec3s openingScene_StartCameraRot;
extern Vec3s openingScene_StartCameraTarget;
// 0 = village, 1 = main process.
extern Process* openingScene_Proc[];
void openingScene_Main(void);
void openingScene_CharTurn(Object *arg0, Vec3f *arg1, f32 arg2);
// The six characters, then Toad.
extern Object* openingScene_CharObj[];
extern unkGlobalStruct_00* D_80110450_OpeningScene;
void openingScene_KinopioLookMain(omObjData*);
void openingScene_ViewSet(s32 arg0);
void MBBackScaleProcKill(void);
void MBTweenStoppedKill(void);
void openingScene_MesClose(void);
s32 openingScene_WinCreate(s16 x, s16 y, s32 w, s32 h);
extern s32 openingScene_MesWin;

// Angle, near and far.
extern Vec3f openingScene_CameraPerspective;
// Never read.
extern f32 openingScene_FadeValue;

typedef struct OpeningCharData {
    /* 0x00 */ s32 model;
    /* 0x04 */ s32 motTbl;
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ s32 unk_14;
} OpeningCharData; // size 0x18

// The numbers are floats written as whole numbers.
typedef struct TalkCameraPosData {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 z;
} TalkCameraPosData;

// The numbers are floats written as whole numbers.
typedef struct TalkCameraGoalData {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 z;
} TalkCameraGoalData;

typedef struct CameraPosMove {
    /* 0x00 */ Vec3f start;
    /* 0x0C */ Vec3f end;
} CameraPosMove;

typedef struct CameraTargetMove {
    /* 0x00 */ Vec3f start;
    /* 0x0C */ Vec3f end;
} CameraTargetMove;

typedef struct RunOrder {
    /* 0x00 */ s32 index[5];
} RunOrder;

typedef struct FinalPos {
    /* 0x00 */ Vec3f pos[7];
} FinalPos; // size 0x54

typedef struct FinalChar {
    /* 0x00 */ s32 character[6];
} FinalChar; // size 0x18

typedef struct CameraTargetVec {
    /* 0x00 */ char pad_00[0x4];
    /* 0x04 */ f32 y;
} CameraTargetVec;

typedef struct MainProcWork {
    /* 0x00 */ char pad_00[0x1E];
    /* 0x1E */ u16 unk_1E;
} MainProcWork;

extern u8 slInitF;
extern s32 D_800FD050_OpeningScene;
typedef struct OpeningModelData {
    /* 0x00 */ s32 file;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u16 flags;
} OpeningModelData; // size 0x18

extern OpeningModelData openingScene_RunModelTbl[];
extern OpeningModelData openingScene_TalkModelTbl[];
extern OpeningModelData openingScene_DepartModelTbl[];
extern OpeningCharData openingScene_TalkCharTbl[];
extern OpeningCharData openingScene_DepartCharTbl[];
extern OpeningCharData openingScene_RunCharTbl[];
extern void *openingScene_FinalMotTbl[7];
extern TalkCameraPosData openingScene_TalkCameraPos;
extern TalkCameraGoalData openingScene_TalkCameraGoal;
extern Vec3f openingScene_CameraPos;
extern CameraTargetVec openingScene_CameraTarget;
extern s32 D_800FD704_OpeningScene;
extern s16 openingScene_VillageScrollModel;
extern s16 openingScene_VillageModel[];
// Second entry of Proc.
extern MainProcWork *openingScene_MainProc;
extern s32 openingScene_EndF;
extern omObjData *openingScene_FadeObj[];
extern s16 openingScene_FadeModel;
extern s32 D_801102B8[];
extern omObjData *D_80110300[];
extern omObjData *openingScene_KinopioTaskObj[];
extern void *D_80110400[];
// Entry 6 of CharObj.
extern Object *openingScene_KinopioObj[];

typedef struct VillageModelData {
    /* 0x00 */ s32 file;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ f32 rot;
    /* 0x14 */ s32 unk_14;
} VillageModelData;

extern VillageModelData openingScene_VillageModelTbl[];

typedef struct ModelCreateWork {
    /* 0x00 */ s16 model;
    /* 0x04 */ void *modelP;
    /* 0x08 */ s16 shadow;
    /* 0x0C */ void *shadowP;
} ModelCreateWork;

typedef struct OpeningModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ char pad_02[6];
    /* 0x08 */ s16 shadow;
    /* 0x0A */ char pad_0A[2];
    /* 0x0C */ s32 shadowP;
    /* 0x10 */ Vec3f pos;
    /* 0x1C */ Vec3f rot;
    /* 0x28 */ Vec3f scale;
} OpeningModel; // size 0x34

typedef struct SpriteCreateWork {
    /* 0x00 */ s16 group;
    /* 0x02 */ s16 anim;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
} SpriteCreateWork;

typedef struct SpriteAnimSize {
    /* 0x00 */ char pad_00[0x14];
    /* 0x14 */ u16 w;
    /* 0x16 */ u16 h;
} SpriteAnimSize;

typedef struct SpriteAnimWork {
    /* 0x00 */ char pad_00[0x4C];
    /* 0x4C */ SpriteAnimSize *anim;
} SpriteAnimWork;
