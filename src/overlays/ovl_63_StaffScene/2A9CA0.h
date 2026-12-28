typedef struct SkySprPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} SkySprPos; // size 0x4

typedef struct EndStarCommand {
    /* 0x00 */ s16 command;
    /* 0x02 */ s16 state;
} EndStarCommand;

typedef struct CameraData {
    /* 0x00 */ Vec3f center;
    /* 0x0C */ Vec3f rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 angle;
} CameraData;

typedef struct StarScaleKey {
    /* 0x00 */ f32 scale;
    /* 0x04 */ s32 time;
} StarScaleKey; // sizeof 0x8

typedef struct StarFlyBackWork {
    /* 0x00 */ char pad_00[0x4];
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f scale;
    /* 0x1C */ Vec3f rot;
} StarFlyBackWork;

// pad_0C is the message of the title. An entry is 16 bytes long, so unk_10 already belongs to the next one.
typedef struct StaffEntry {
    /* 0x00 */ s32 strings;
    /* 0x04 */ u16 total;
    /* 0x06 */ char pad_06[0x2];
    /* 0x08 */ s32 lineCounts;
    /* 0x0C */ char pad_0C[0x4];
    /* 0x10 */ s32 next;
} StaffEntry;

typedef struct CastData {
    /* 0x00 */ s16 type;
    /* 0x02 */ u16 motDelay;
    /* 0x04 */ f32 offsetY;
    /* 0x08 */ s32 file;
    /* 0x0C */ s32 motFile;
} CastData;

typedef struct FlyCameraGoal {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} FlyCameraGoal;

typedef struct ScrollCommand {
    /* 0x00 */ s16 command;
    /* 0x02 */ s16 state;
} ScrollCommand;

typedef struct FlyCommand {
    /* 0x00 */ s16 command;
    /* 0x02 */ s16 state;
} FlyCommand;

typedef struct FallCommand {
    /* 0x00 */ s16 command;
    /* 0x02 */ s16 state;
} FallCommand;

typedef struct GlitterCenter {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} GlitterCenter;

// The numbers are floats written as whole numbers.
typedef struct FlyStartPos {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 z;
} FlyStartPos;

extern char *staffScene_StaffTitle;
extern char *staffScene_FinalMes;
extern EndStarCommand staffScene_EndStarCmd;
extern s16 staffScene_CastCmd;
extern s16 staffScene_CastState;
extern char *staffScene_TheEndMes;
extern Vec3f staffScene_StarStartPos;
extern Vec3f staffScene_StarBackPos;
extern Vec3f staffScene_StarFrontPos;
extern Vec3f staffScene_EndStarBackPos;
extern Vec3f staffScene_EndStarStartPos;
extern StarScaleKey staffScene_StarScaleKeyTbl[];
extern StaffEntry staffScene_StaffTbl[];
extern CastData staffScene_CastTbl[];
extern Vec3f staffScene_CastPosTbl[];
extern s16 staffScene_CastNoTbl[];
extern CameraData staffScene_FlyCamera;
extern FlyCameraGoal staffScene_FlyCameraGoal;
extern ScrollCommand staffScene_ScrollCmd;
extern FlyCommand staffScene_FlyCmd;
extern FallCommand staffScene_FallCmd;
extern s16 staffScene_GlitterCmd;
extern s16 staffScene_GlitterState;
extern s16 staffScene_SkyCmd;
extern s16 staffScene_SkyState;
extern SkySprPos staffScene_SkySprPosTbl[];
extern GlitterCenter staffScene_GlitterCenter;
extern FlyStartPos staffScene_FlyStartPos;
extern f32 staffScene_CameraRise;
extern f32 staffScene_CameraTurnSpeed;
extern f64 D_800FE250_StaffScene;
extern f64 D_800FE258_StaffScene;
extern f64 D_800FE290_StaffScene;
extern f64 D_800FE298_StaffScene;
extern f64 D_800FE2A0_StaffScene;
extern f64 D_800FE2A8_StaffScene;
extern f64 D_800FE2B0_StaffScene;

typedef struct StarMoveWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Vec3f pos;
} StarMoveWork;

typedef struct ScrollProcWork {
    /* 0x00 */ s16 command;
    /* 0x02 */ s16 state;
} ScrollProcWork;

typedef struct StarWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f scale;
    /* 0x1C */ Vec3f rot;
    /* 0x28 */ s16 command;
    /* 0x2A */ s16 state;
    /* 0x2C */ s16 model;
} StarWork;

typedef struct StarProcWork {
    /* 0x00 */ s16 command;
    /* 0x02 */ s16 state;
} StarProcWork;
extern Vec3f staffScene_StarLeavePos;

typedef struct SparkleCommandWork {
    /* 0x00 */ char pad_00[0x16];
    /* 0x16 */ s16 command;
} SparkleCommandWork;

typedef struct SkyProcWork {
    /* 0x00 */ s16 command;
    /* 0x02 */ s16 state;
} SkyProcWork;

typedef struct TitleWork {
    /* 0x00 */ s32 *mes;
    /* 0x04 */ char pad_04[6];
    /* 0x0A */ s16 corner;
    /* 0x0C */ s16 image;
    /* 0x0E */ s16 state;
    /* 0x10 */ s16 command;
    /* 0x14 */ s32 unk_14;
} TitleWork;

typedef struct NameWork {
    /* 0x00 */ s32 strings;
    /* 0x04 */ s32 lineCounts;
    /* 0x08 */ u16 total;
    /* 0x0A */ s16 corner;
    /* 0x0C */ s16 image;
    /* 0x0E */ s16 state;
    /* 0x10 */ s16 command;
    /* 0x14 */ s32 unk_14;
} NameWork;

typedef struct CastProcWork {
    /* 0x00 */ s16 command;
    /* 0x02 */ s16 state;
} CastProcWork;

typedef struct CastModels {
    /* 0x00 */ s16 model[12];
    /* 0x18 */ s16 motion[12];
    /* 0x30 */ f32 y[12];
} CastModels;
extern s32 staffScene_TakeOffCamera[];

// size 0x30
typedef struct StaffModel {
    /* 0x00 */ Process *process;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f scale;
    /* 0x1C */ Vec3f rot;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s16 model;
} StaffModel;

// size 0x1C, the stars around a StaffModel
typedef struct StaffEffect {
    /* 0x00 */ Process *process;
    /* 0x04 */ StaffModel *model;
    /* 0x08 */ char pad_08[0xC];
    /* 0x14 */ s16 type;
    /* 0x16 */ s16 command;
    /* 0x18 */ s16 state;
} StaffEffect;

typedef struct StaffParticle {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 angle;
    /* 0x10 */ s16 model;
    /* 0x12 */ s16 time;
} StaffParticle; // size 0x14

typedef struct StaffCommand {
    /* 0x00 */ s16 command;
    /* 0x02 */ s16 state;
} StaffCommand;
extern Vec3f staffScene_FlyFirstPos;
extern Vec3f staffScene_FlyPath[];
extern Vec3f staffScene_FlyMiddlePos;
extern Vec3f staffScene_FlyTopPos;
extern CameraData staffScene_EndCamera;

typedef struct StaffShow {
    /* 0x00 */ char unk00[0xA];
    /* 0x0A */ s16 corner;
    /* 0x0C */ char unk0C[2];
    /* 0x0E */ s16 state;
    /* 0x10 */ s16 command;
} StaffShow;

typedef struct StaffPicture {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f scale;
    /* 0x1C */ Vec3f rot;
    /* 0x28 */ char unk28[8];
} StaffPicture;

typedef struct StaffLines {
    /* 0x00 */ TextWindow *windows[4];
    /* 0x10 */ s16 ids[4];
    /* 0x18 */ s16 widths[4];
} StaffLines;

typedef struct StaffText {
    /* 0x00 */ s16 *strings;
    /* 0x04 */ s16 *counts;
    /* 0x08 */ s16 total;
    /* 0x0A */ s16 corner;
    /* 0x0C */ s16 image;
    /* 0x0E */ s16 state;
    /* 0x10 */ s16 command;
} StaffText;

extern s16 staffScene_StaffNames23[];

typedef struct StarCommand {
/* 0x00 */ s16 command;
/* 0x02 */ s16 state;
} StarCommand;

void staffScene_StarProc(void);
extern CameraData staffScene_StaffCamera;
extern StarCommand staffScene_StarCmd;
extern s16 staffScene_BackCmd;
extern s16 staffScene_BackState;
void staffScene_StaffTitleShow(void);
void staffScene_BackProc(void);
void staffScene_StaffExec(void);
void staffScene_CameraSet(void *arg0);

typedef struct StarSwingWork {
/* 0x00 */ char pad_00[0x24];
/* 0x24 */ f32 rotZ;
} StarSwingWork;

extern f32 staffScene_StarSwingAngle;

typedef struct CameraFollowWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Vec3f pos;
} CameraFollowWork;

void staffScene_CameraFollow(CameraFollowWork *arg0, f32 radius, s32 mode, f32 height, f32 speed);
void *DataReadTemp(s32);
void guTranslate(Mtx *, f32, f32, f32);
void guMtxCatL(Mtx *, Mtx *, Mtx *);
void staffScene_ScreenPosGet(s16 *arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4);
void staffScene_TitleProc(void);
void staffScene_NameProc(void);
void staffScene_CastShowProc(void);
void Hu3DMotionCopy(s16, s16);
f32 Hu3DModelMotionMaxTimeGet(s16);
void staffScene_FlyProc(void);
void staffScene_GlitterProc(void);
void HmfSprKill(s32 index);
void staffScene_FallProc(void);
void staffScene_SkyProc(void);
double fabs(double);
void HmfAnimKill2(s16);
void staffScene_StarPathMove(StarWork *arg0, Vec3f *arg1, s32 arg2, s32 arg3);
s32 HuGetPadInserted(s16);
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);
void MBSprSlotKill(s32 index);
void MBSprSlotScaleSet(s32 index, f32 x, f32 y);
void MBSprSlotColorSet(s32 index, u8 r, u8 g, u8 b);
void staffScene_CastProc(void);
void staffScene_EndStarProc(void);
TextWindow *HuWinPtrGet(s16);
void HuWinPageClear(TextWindow *);
s16 HuWinStrLen(u8* arg0);

extern Vec3f staffScene_CameraPerspective;
void staffScene_CameraMain(omObjData *arg0);
extern f32 staffScene_CameraAngleOld;

typedef struct StarCreateWork {
/* 0x00 */ Process *process;
/* 0x04 */ s32 posX;
/* 0x08 */ s32 posY;
/* 0x0C */ s32 posZ;
/* 0x10 */ f32 scaleX;
/* 0x14 */ f32 scaleY;
/* 0x18 */ f32 scaleZ;
/* 0x1C */ s32 rotX;
/* 0x20 */ s32 rotY;
/* 0x24 */ s32 rotZ;
/* 0x28 */ s16 command;
/* 0x2A */ char pad_2A[0x2];
/* 0x2C */ s16 model;
} StarCreateWork;

void staffScene_StarMain(void);

typedef struct StarKillWork {
/* 0x00 */ Process *process;
/* 0x04 */ char pad_04[0x24];
/* 0x28 */ s16 command;
/* 0x2A */ s16 state;
} StarKillWork;

typedef struct SparkleCreateWork {
/* 0x00 */ Process *process;
/* 0x04 */ s32 star;
/* 0x08 */ char pad_08[0xC];
/* 0x14 */ s16 type;
} SparkleCreateWork;

void staffScene_SparkleMain(void);

typedef struct SparkleKillWork {
/* 0x00 */ Process *process;
/* 0x04 */ char pad_04[0x12];
/* 0x16 */ s16 command;
/* 0x18 */ s16 state;
} SparkleKillWork;

u32 staffScene_RandNext(u32 param);
extern s32 staffScene_RandSeed;
void *staffScene_StarCreate(void);
void *staffScene_SparkleCreate(s32 arg0, s16 arg1);
void staffScene_StarFlyBack(StarFlyBackWork *arg0);
void staffScene_StarFlyFront(StarWork *arg0);
void staffScene_SparkleKill(SparkleKillWork *arg0);
void staffScene_StarKill(StarKillWork *arg0);
u32 staffScene_Rand(void);

typedef struct TitleProcWork {
    /* 0x00 */ u16 *mes;
    /* 0x04 */ char pad_04[6];
    /* 0x0A */ s16 side;
    /* 0x0C */ s16 image;
    /* 0x0E */ s16 state;
    /* 0x10 */ s16 command;
} TitleProcWork;
