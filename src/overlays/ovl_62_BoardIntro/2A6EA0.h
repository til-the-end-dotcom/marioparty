typedef struct NokoStartPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} NokoStartPos; // size 0xC

typedef struct CloudPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} CloudPos;

extern omObjData *boardIntro_DemoTaskObj[4];
extern NokoStartPos boardIntro_NokoStartPosTbl[];
extern CloudPos boardIntro_CloudPos[2];
extern u8 D_801102B0;
extern Vec3f boardIntro_MarioCameraPos[4];
extern Object *boardIntro_NokoObj;
extern Vec3f boardIntro_NokoPos;
extern Object *boardIntro_DemoObj[4];
extern Vec3f boardIntro_CloudGoal1;
extern Vec3f boardIntro_CloudGoal2;
