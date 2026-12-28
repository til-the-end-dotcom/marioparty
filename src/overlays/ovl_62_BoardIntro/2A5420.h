typedef struct NokoStartPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} NokoStartPos; // size 0xC

extern Object *boardIntro_NokoObj;
extern s32 boardIntro_SpoonModel;
extern NokoStartPos boardIntro_NokoStartPosTbl[];
extern u8 D_801102B0;
extern Vec3f boardIntro_PeachCameraPos[2];
