// SmokeSpr without its first field.
typedef struct SmokeSprData {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ s32 rotX;
    /* 0x10 */ s32 rotY;
    /* 0x14 */ s32 rotZ;
    /* 0x18 */ s32 scaleX;
    /* 0x1C */ s32 scaleY;
    /* 0x20 */ s32 scaleZ;
    /* 0x24 */ f32 time;
    /* 0x28 */ char pad_28[0x20];
} SmokeSprData; // size 0x48

typedef struct StarCenter {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} StarCenter; // size 0xC

typedef struct FireworkHead {
    /* 0x00 */ s32 model;
    /* 0x04 */ s32 posX;
    /* 0x08 */ f32 posY;
    /* 0x0C */ s32 posZ;
    /* 0x10 */ s32 scaleX;
    /* 0x14 */ s32 scaleY;
    /* 0x18 */ s32 scaleZ;
    /* 0x1C */ s32 nextModel;
} FireworkHead;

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

typedef struct FireworkModel {
    /* 0x00 */ s32 model;
    /* 0x04 */ char pad_04[0x18];
} FireworkModel;

typedef struct FireworkPlace {
    /* 0x00 */ s32 model;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f scale;
} FireworkPlace; // size 0x1C

typedef struct EndingEffect_YoshisTropicalIslandEndingScene {
    /* 0x00 */ s32 model;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ char pad_10[0xC];
} EndingEffect_YoshisTropicalIslandEndingScene; // sizeof 0x1C

typedef struct LoserPosList {
    /* 0x00 */ Vec3f pos[6];
} LoserPosList; // size 0x48

typedef struct LoserAngleList {
    /* 0x00 */ f32 angle[6];
} LoserAngleList; // size 0x18

typedef struct FireworkModelNo {
    /* 0x00 */ s32 no0;
    /* 0x04 */ s32 no1;
    /* 0x08 */ s32 no2;
} FireworkModelNo;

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

typedef struct ModelPosHead {
    /* 0x00 */ char pad_00[0xC];
    /* 0x0C */ f32 posX;
} ModelPosHead;

extern s32 yoshisTropicalIslandEndingScene_StarNumTbl[];
extern StarCenter yoshisTropicalIslandEndingScene_StarCenterTbl[];
extern f32 yoshisTropicalIslandEndingScene_StarRadiusTbl[];
extern f32 yoshisTropicalIslandEndingScene_StarScaleTbl[];
extern s32 yoshisTropicalIslandEndingScene_StarBackTbl[];
extern s32 yoshisTropicalIslandEndingScene_WarioCharMotTbl[];
extern s32 yoshisTropicalIslandEndingScene_WarioCharMotTbl2[];
extern s32 yoshisTropicalIslandEndingScene_WarioCharMotTbl4[];
extern FireworkModel yoshisTropicalIslandEndingScene_FireworkTbl1[];
extern FireworkPlace yoshisTropicalIslandEndingScene_FireworkTbl2[];
extern EndingEffect_YoshisTropicalIslandEndingScene yoshisTropicalIslandEndingScene_FireworkTbl3[];
extern FireworkHead *yoshisTropicalIslandEndingScene_FireworkGroupTbl[];
extern s32 yoshisTropicalIslandEndingScene_FireworkSlot;
// Chooses one of the two sounds in turn.
extern s32 yoshisTropicalIslandEndingScene_FireworkSeF;
extern s32 yoshisTropicalIslandEndingScene_FireworkSoundF;
extern SmokeSprData yoshisTropicalIslandEndingScene_SmokeSprPos[];
// Entry 16 of SmokeSpr, the flash of the shot. The next names are its fields.
extern s16 yoshisTropicalIslandEndingScene_FlashSpr;
extern s32 yoshisTropicalIslandEndingScene_FlashPosY;
extern s32 yoshisTropicalIslandEndingScene_FlashPosZ;
extern Vec3f yoshisTropicalIslandEndingScene_FlashRot;
extern s32 yoshisTropicalIslandEndingScene_FlashRotY;
extern s32 yoshisTropicalIslandEndingScene_FlashRotZ;
extern Vec3f yoshisTropicalIslandEndingScene_FlashScale;
extern s32 yoshisTropicalIslandEndingScene_FlashScaleY;
extern s32 yoshisTropicalIslandEndingScene_FlashScaleZ;
extern s32 yoshisTropicalIslandEndingScene_FlashTime;
extern s32 yoshisTropicalIslandEndingScene_FlashDelay;
extern u8 yoshisTropicalIslandEndingScene_BoardNo;
extern s32 yoshisTropicalIslandEndingScene_ModelNo[];
extern FireworkModelNo yoshisTropicalIslandEndingScene_ModelNo10;
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj1[];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj4[];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj6[];
extern TrailData *yoshisTropicalIslandEndingScene_Trail[];
extern s32 yoshisTropicalIslandEndingScene_EffSlot;
extern Object *yoshisTropicalIslandEndingScene_ModelObj1[];
extern Object *yoshisTropicalIslandEndingScene_ModelObj6[];
extern ModelHead *yoshisTropicalIslandEndingScene_ModelObj7;
extern Object *yoshisTropicalIslandEndingScene_ModelObj8[];
extern ModelPosHead *yoshisTropicalIslandEndingScene_ModelObj9;
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj[];

typedef struct Firework {
    /* 0x00 */ s32 model;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f scale;
} Firework; // sizeof 0x1C
extern Vec3f yoshisTropicalIslandEndingScene_FlashPos;

typedef struct WaveModel {
    /* 0x00 */ char pad_00[0x4];
    /* 0x04 */ Vtx_t *srcVtx;
    /* 0x08 */ Vtx_t *vtxBuf[2];
    /* 0x10 */ char pad_10[0x70];
    /* 0x80 */ HmfObjData *objs;
} WaveModel;
extern s32 yoshisTropicalIslandEndingScene_WarioKoopaMotTbl[];

typedef struct WarioGuest {
    /* 0x00 */ char pad_00[0x3];
    /* 0x03 */ u8 model;
    /* 0x04 */ void *motions;
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ s32 freeF;
} WarioGuest;
extern WarioGuest yoshisTropicalIslandEndingScene_WarioGuestTbl[];
extern s32 yoshisTropicalIslandEndingScene_WarioCharMotTbl3[];
