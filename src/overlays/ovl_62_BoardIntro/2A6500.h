extern f32 boardIntro_GateAngleTbl[];
extern s32 D_800FDB34_BoardIntro;

typedef struct GateWork {
    /* 0x00 */ s16 openF;
    /* 0x04 */ f32 height;
} GateWork; // sizeof 8

extern GateWork boardIntro_GateData[];
extern Vec3f boardIntro_LuigiCameraPos[2];
extern s16 boardIntro_GateTypeTbl[];
extern s16 boardIntro_GateModelTbl[];
extern s16 boardIntro_GateMasuTbl[];
