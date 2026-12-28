typedef struct NokoStartPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} NokoStartPos; // size 0xC

extern NokoStartPos boardIntro_NokoStartPosTbl[];
extern Vec3f boardIntro_KoopaPosTbl[3];
extern Vec3f boardIntro_MiniKoopaStartPos;
extern f64 D_800FDA40_BoardIntro;
extern s16 boardIntro_WinNo;
extern u8 D_801102B0;
extern s32 boardIntro_KoopaProc;
extern Vec3f boardIntro_EternalStarCameraPos[];
extern s32 boardIntro_KoopaMotTbl[];
extern s32 boardIntro_MiniKoopaMotTbl[];
extern Object *boardIntro_NokoObj;
extern Vec3f boardIntro_NokoFlyPos;
extern Vec3f boardIntro_PlayerFleePosTbl[];
extern Vec3f boardIntro_MiniKoopaPos;
