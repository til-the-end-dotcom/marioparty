typedef struct NokoStartPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} NokoStartPos; // size 0xC

typedef struct YoshiDemoPos {
    /* 0x00 */ f32 x0;
    /* 0x04 */ f32 y0;
    /* 0x08 */ f32 z0;
    /* 0x0C */ f32 x1;
    /* 0x10 */ f32 y1;
    /* 0x14 */ f32 z1;
} YoshiDemoPos;

typedef struct YoshiRingPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} YoshiRingPos;

extern NokoStartPos boardIntro_NokoStartPosTbl[];
extern YoshiDemoPos boardIntro_YoshiDemoPos;
extern YoshiRingPos boardIntro_YoshiRingPos;
extern f64 D_800FDA00_BoardIntro;
extern u8 D_801102B0;
extern Vec3f boardIntro_YoshiCameraPos[2];
extern Object *boardIntro_DemoObj[4];
extern Object *boardIntro_NokoObj;
extern Vec3f boardIntro_NokoPos;
extern Vec3f boardIntro_YoshiNokoPos1;
extern Vec3f boardIntro_YoshiNokoPos2;
extern s32 boardIntro_YoshiNokoMotTbl[];
