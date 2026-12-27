typedef struct NokoStartPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} NokoStartPos; // size 0xC

extern NokoStartPos boardIntro_NokoStartPosTbl[];
extern Object *boardIntro_BallObj;
extern u8 D_801102B0;
extern Vec3f boardIntro_WarioCameraPos[2];
extern Object *boardIntro_NokoObj;
extern Vec3f boardIntro_NokoPos;
