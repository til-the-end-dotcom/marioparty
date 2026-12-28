// The endings of the boards, which follow when the winner has stars. First the stars gather, then a scene
// of the board is played for the winner. This file has the start, the end and the data of all of them.

#include "common.h"
#include "25FC70.h"

typedef struct StarCenter {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} StarCenter; // size 0xC
typedef struct StarEndPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ char pad_04[0x4];
    /* 0x08 */ f32 z;
} StarEndPos;
typedef struct PeachPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} PeachPos; // size 0xC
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
typedef struct WarioGuest {
    /* 0x00 */ char pad_00[0x3];
    /* 0x03 */ u8 model;
    /* 0x04 */ void *motions;
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ s32 freeF;
} WarioGuest;
// pad_04 is the position.
typedef struct LuigiGuest {
/* 0x00 */ s32 model;
/* 0x04 */ char pad_04[0xC];
/* 0x10 */ void *motions;
} LuigiGuest;
typedef struct SprPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} SprPos; // size 0x8
void yoshisTropicalIslandEndingScene_DonkeyStarScene(void);
void yoshisTropicalIslandEndingScene_PeachStarScene(void);
void yoshisTropicalIslandEndingScene_EternalStarScene(void);
void yoshisTropicalIslandEndingScene_DonkeyEnding(void);
void yoshisTropicalIslandEndingScene_PeachEnding(void);
void yoshisTropicalIslandEndingScene_YoshiEnding(void);
void yoshisTropicalIslandEndingScene_WarioEnding(void);
void yoshisTropicalIslandEndingScene_LuigiEnding(void);
void yoshisTropicalIslandEndingScene_MarioEnding(void);
void yoshisTropicalIslandEndingScene_KoopaEnding(void);
void yoshisTropicalIslandEndingScene_EternalEnding(void);

s32 yoshisTropicalIslandEndingScene_StarNumTbl[] = { 3, 5 };
s32 yoshisTropicalIslandEndingScene_DonkeyStarNum = 7;

StarCenter yoshisTropicalIslandEndingScene_StarCenterTbl[] = {
    { 0.0f, 250.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 89.0f, 0.0f, -87.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 250.0f, 0.0f }
};

f32 yoshisTropicalIslandEndingScene_StarRadiusTbl[] = { 1000.0f, 750.0f, 1000.0f, 750.0f, 750.0f, 750.0f, 750.0f, 750.0f };
f32 yoshisTropicalIslandEndingScene_StarScaleTbl[] = { 3.0f, 3.0f, 1.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f };
s32 yoshisTropicalIslandEndingScene_StarBackTbl[] = { 5, 15, 25, 37, 45, 54, 65, 75 };
s32 yoshisTropicalIslandEndingScene_NokoMotTbl[] = { 3, 0xA0072, 0xA0073, 0xA0074 };
s32 yoshisTropicalIslandEndingScene_KinopioMotTbl[] = { 3, 0x70000, 0x70002, 0x70003 };

void (*yoshisTropicalIslandEndingScene_StarFuncTbl[])(void) = {
    yoshisTropicalIslandEndingScene_DonkeyStarScene, yoshisTropicalIslandEndingScene_PeachStarScene,
    NULL, NULL, NULL, NULL, NULL, yoshisTropicalIslandEndingScene_EternalStarScene
};

void (*yoshisTropicalIslandEndingScene_EndingFuncTbl[])(void) = {
    yoshisTropicalIslandEndingScene_DonkeyEnding, yoshisTropicalIslandEndingScene_PeachEnding,
    yoshisTropicalIslandEndingScene_YoshiEnding, yoshisTropicalIslandEndingScene_WarioEnding,
    yoshisTropicalIslandEndingScene_LuigiEnding, yoshisTropicalIslandEndingScene_MarioEnding,
    yoshisTropicalIslandEndingScene_KoopaEnding, yoshisTropicalIslandEndingScene_EternalEnding
};

// Flag of a cleared board.
s32 yoshisTropicalIslandEndingScene_ClearFlagTbl[] = { 17, 18, 19, 20, 21, 22, 23, 24, 0 };
StarEndPos yoshisTropicalIslandEndingScene_DonkeyStarEnd = { -1000.0f, { 0, 0, 0, 0 }, -600.0f };
// x is an acceleration.
Vec3f yoshisTropicalIslandEndingScene_DonkeyStarSpeed = { -3.0f, -10.0f, -35.0f };
Vec3f yoshisTropicalIslandEndingScene_DonkeyChestPos1 = { -1391.075f, 163.901f, -806.04f };
Vec3f yoshisTropicalIslandEndingScene_DonkeyChestPos2 = { -109.546005f, -167.448f, -1129.895f };

Vec3f yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[] = {
    { -109.546005f, 32.551994f, -1129.895f },
    { -109.546005f, 450.0f, -1129.895f },
    { -109.546005f, 1000.0f, -1129.895f },
    { 25.0f, 550.0f, 2820.0f },
    { 25.0f, 350.0f, 2570.0f }
};

// Start and goal of every figure.
Vec3f yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[] = {
    { 25.0f, 160.0f, 2820.0f },
    { 25.0f, 160.0f, 3070.0f },
    { -400.0f, 160.0f, 2780.0f },
    { -115.0f, 160.0f, 2780.0f },
    { 420.0f, 160.0f, 2725.0f },
    { 250.0f, 160.0f, 2725.0f },
    { 150.0f, 160.0f, 2800.0f },
    { 150.0f, 160.0f, 2800.0f },
    { 475.0f, 160.0f, 2570.0f },
    { 210.0f, 160.0f, 2570.0f },
    { -440.0f, 160.0f, 2705.0f },
    { -235.0f, 160.0f, 2705.0f },
    { -450.0f, 350.0f, 2580.0f },
    { -180.0f, 250.0f, 2580.0f },
    { 25.0f, 390.0f, 4320.0f },
    { 25.0f, 390.0f, 2800.0f }
};

// The position and its step.
Vec3f yoshisTropicalIslandEndingScene_DonkeyCamera[] = { { 1723.0f, 0.0f, -872.0f }, { -22.5f, 0.0f, 0.6f } };

Vec3f yoshisTropicalIslandEndingScene_DonkeyRollPosTbl[] = {
    { 1923.0f, 0.0f, -872.0f },
    { 400.0f, 0.0f, -767.0f },
    { 100.0f, 0.0f, -767.0f }
};

Vec3f yoshisTropicalIslandEndingScene_DonkeyStarPos = { -109.546005f, 500.0f, -5000.0f };
s32 yoshisTropicalIslandEndingScene_DonkeyMotMario[] = { 6, 0x1003A, 0x10000, 0x10001, 0x10003, 0x10005, 0x10096 };
s32 yoshisTropicalIslandEndingScene_DonkeyMotLuigi[] = { 6, 0x2003A, 0x20000, 0x20001, 0x20003, 0x20005, 0x20096 };
s32 yoshisTropicalIslandEndingScene_DonkeyMotPeach[] = { 6, 0x6003A, 0x60000, 0x60001, 0x60003, 0x60005, 0x60096 };
s32 yoshisTropicalIslandEndingScene_DonkeyMotYoshi[] = { 6, 0x3003A, 0x30000, 0x30001, 0x30003, 0x30005, 0x30096 };
s32 yoshisTropicalIslandEndingScene_DonkeyMotWario[] = { 6, 0x4003A, 0x40000, 0x40001, 0x40003, 0x40005, 0x40096 };
s32 yoshisTropicalIslandEndingScene_DonkeyMotDonkey[] = { 6, 0x5003A, 0x50000, 0x50001, 0x50003, 0x50005, 0x50096 };

s32 yoshisTropicalIslandEndingScene_DonkeyCharMotTbl[] = {
    (s32) yoshisTropicalIslandEndingScene_DonkeyMotMario,
    (s32) yoshisTropicalIslandEndingScene_DonkeyMotLuigi,
    (s32) yoshisTropicalIslandEndingScene_DonkeyMotPeach,
    (s32) yoshisTropicalIslandEndingScene_DonkeyMotYoshi,
    (s32) yoshisTropicalIslandEndingScene_DonkeyMotWario,
    (s32) yoshisTropicalIslandEndingScene_DonkeyMotDonkey
};

s32 yoshisTropicalIslandEndingScene_DonkeyMot2Mario[] = { 3, 0x10000, 0x10001, 0x10097 };
s32 yoshisTropicalIslandEndingScene_DonkeyMot2Luigi[] = { 3, 0x20000, 0x20001, 0x20097 };
s32 yoshisTropicalIslandEndingScene_DonkeyMot2Peach[] = { 3, 0x60000, 0x60001, 0x60097 };
s32 yoshisTropicalIslandEndingScene_DonkeyMot2Yoshi[] = { 3, 0x30000, 0x30001, 0x30097 };
s32 yoshisTropicalIslandEndingScene_DonkeyMot2Wario[] = { 3, 0x40000, 0x40001, 0x40097 };
s32 yoshisTropicalIslandEndingScene_DonkeyMot2Donkey[] = { 3, 0x50000, 0x50001, 0x50097 };

s32 yoshisTropicalIslandEndingScene_DonkeyCharMotTbl2[] = {
    (s32) yoshisTropicalIslandEndingScene_DonkeyMot2Mario,
    (s32) yoshisTropicalIslandEndingScene_DonkeyMot2Luigi,
    (s32) yoshisTropicalIslandEndingScene_DonkeyMot2Peach,
    (s32) yoshisTropicalIslandEndingScene_DonkeyMot2Yoshi,
    (s32) yoshisTropicalIslandEndingScene_DonkeyMot2Wario,
    (s32) yoshisTropicalIslandEndingScene_DonkeyMot2Donkey,
    0
};

s32 yoshisTropicalIslandEndingScene_PeachHitModel1 = -1;
s32 yoshisTropicalIslandEndingScene_PeachHitModel2 = -1;

// Three positions for every figure.
PeachPos yoshisTropicalIslandEndingScene_PeachPosTbl[] = {
    { 0.0f, 0.0f, 1475.0f },
    { 0.0f, 0.0f, 1475.0f },
    { 0.0f, 0.0f, 2065.0f },
    { -125.0f, 0.0f, 1610.0f },
    { -145.0f, 0.0f, 1660.0f },
    { -160.0f, 0.0f, 1730.0f },
    { 150.0f, 0.0f, 1610.0f },
    { 190.0f, 0.0f, 1610.0f },
    { 225.0f, 0.0f, 1775.0f },
    { 0.0f, 295.0f, 1475.0f },
    { 0.0f, 295.0f, 1475.0f },
    { 0.0f, 250.0f, 1815.0f },
    { -135.0f, 0.0f, 1290.0f },
    { -135.0f, 0.0f, 1290.0f },
    { -135.0f, 0.0f, 1290.0f },
    { 135.0f, 0.0f, 1290.0f },
    { 135.0f, 0.0f, 1290.0f },
    { 135.0f, 0.0f, 1290.0f },
    { 20.0f, 0.0f, 1710.0f },
    { 75.0f, 0.0f, 1775.0f },
    { 130.0f, 0.0f, 1890.0f },
    { -235.0f, 0.0f, 1485.0f },
    { -305.0f, 0.0f, 1540.0f },
    { -235.0f, 0.0f, 1880.0f },
    { 280.0f, 0.0f, 1470.0f },
    { 335.0f, 0.0f, 1490.0f },
    { 330.0f, 0.0f, 1610.0f }
};

PakkunPos yoshisTropicalIslandEndingScene_PeachPakkunPos = { -80.0f, 0.0f, 1310.0f };
LoserPos yoshisTropicalIslandEndingScene_PeachLoserPos = { 115.0f, 0.0f, 1520.0f };
s32 yoshisTropicalIslandEndingScene_PeachMotMario[] = { 5, 0x1000A, 0x10000, 0x10001, 0x10003, 0x10097 };
s32 yoshisTropicalIslandEndingScene_PeachMotLuigi[] = { 5, 0x2000A, 0x20000, 0x20001, 0x20003, 0x20097 };
s32 yoshisTropicalIslandEndingScene_PeachMotPeach[] = { 5, 0x6000A, 0x60000, 0x60001, 0x60003, 0x60097 };
s32 yoshisTropicalIslandEndingScene_PeachMotYoshi[] = { 5, 0x3000A, 0x30000, 0x30001, 0x30003, 0x30097 };
s32 yoshisTropicalIslandEndingScene_PeachMotWario[] = { 5, 0x4000A, 0x40000, 0x40001, 0x40003, 0x40097 };
s32 yoshisTropicalIslandEndingScene_PeachMotDonkey[] = { 5, 0x5000A, 0x50000, 0x50001, 0x50003, 0x50097 };

s32 yoshisTropicalIslandEndingScene_PeachCharMotTbl[] = {
    (s32) yoshisTropicalIslandEndingScene_PeachMotMario,
    (s32) yoshisTropicalIslandEndingScene_PeachMotLuigi,
    (s32) yoshisTropicalIslandEndingScene_PeachMotPeach,
    (s32) yoshisTropicalIslandEndingScene_PeachMotYoshi,
    (s32) yoshisTropicalIslandEndingScene_PeachMotWario,
    (s32) yoshisTropicalIslandEndingScene_PeachMotDonkey
};

s32 yoshisTropicalIslandEndingScene_PeachPakkunMotTbl[] = { 2, 74, 77, 0, 0 };

Vec3f yoshisTropicalIslandEndingScene_YoshiPairPosTbl[] = {
    { 89.0f, 0.0f, -87.0f },
    { -500.0f, 0.0f, -87.0f },
    { -179.0f, 0.0f, -87.0f }
};

// Start and goal of the camera, then both ends of the row of stars.
Vec3f yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[] = {
    { 103.0f, 0.0f, -65.0f },
    { -220.0f, 0.0f, -65.0f },
    { 89.0f, 0.0f, -87.0f },
    { -500.0f, 0.0f, -87.0f }
};

Vec3f yoshisTropicalIslandEndingScene_YoshiFishPosTbl[] = { { -275.0f, 20.0f, -1246.0f }, { -88.0f, 20.0f, 1200.0f } };
s32 yoshisTropicalIslandEndingScene_YoshiMotMario[] = { 5, 0x10000, 0x10001, 0x10097, 0x10003, 0x10018 };
s32 yoshisTropicalIslandEndingScene_YoshiMotLuigi[] = { 5, 0x20000, 0x20001, 0x20097, 0x20003, 0x20018 };
s32 yoshisTropicalIslandEndingScene_YoshiMotPeach[] = { 5, 0x60000, 0x60001, 0x60097, 0x60003, 0x60018 };
s32 yoshisTropicalIslandEndingScene_YoshiMotYoshi[] = { 5, 0x30000, 0x30001, 0x30097, 0x30003, 0x30018 };
s32 yoshisTropicalIslandEndingScene_YoshiMotWario[] = { 5, 0x40000, 0x40001, 0x40097, 0x40003, 0x40018 };
s32 yoshisTropicalIslandEndingScene_YoshiMotDonkey[] = { 5, 0x50000, 0x50001, 0x50097, 0x50003, 0x50018 };

s32 yoshisTropicalIslandEndingScene_YoshiCharMotTbl[] = {
    (s32) yoshisTropicalIslandEndingScene_YoshiMotMario,
    (s32) yoshisTropicalIslandEndingScene_YoshiMotLuigi,
    (s32) yoshisTropicalIslandEndingScene_YoshiMotPeach,
    (s32) yoshisTropicalIslandEndingScene_YoshiMotYoshi,
    (s32) yoshisTropicalIslandEndingScene_YoshiMotWario,
    (s32) yoshisTropicalIslandEndingScene_YoshiMotDonkey
};

s32 *yoshisTropicalIslandEndingScene_YoshiPairMotTbl[] = { (void *) 0x5, (void *) 0x30000, (void *) 0x30001, (void *) 0x30097, (void *) 0x30039, (void *) 0x3003B };
s32 yoshisTropicalIslandEndingScene_YoshiMot2Mario[] = { 3, 0x10000, 0x10001, 0x10097 };
s32 yoshisTropicalIslandEndingScene_YoshiMot2Luigi[] = { 3, 0x20000, 0x20001, 0x20097 };
s32 yoshisTropicalIslandEndingScene_YoshiMot2Peach[] = { 3, 0x60000, 0x60001, 0x60097 };
s32 yoshisTropicalIslandEndingScene_YoshiMot2Yoshi[] = { 3, 0x30000, 0x30001, 0x30097 };
s32 yoshisTropicalIslandEndingScene_YoshiMot2Wario[] = { 3, 0x40000, 0x40001, 0x40097 };
s32 yoshisTropicalIslandEndingScene_YoshiMot2Donkey[] = { 3, 0x50000, 0x50001, 0x50097 };

s32 yoshisTropicalIslandEndingScene_YoshiCharMotTbl2[] = {
    (s32) yoshisTropicalIslandEndingScene_YoshiMot2Mario,
    (s32) yoshisTropicalIslandEndingScene_YoshiMot2Luigi,
    (s32) yoshisTropicalIslandEndingScene_YoshiMot2Peach,
    (s32) yoshisTropicalIslandEndingScene_YoshiMot2Yoshi,
    (s32) yoshisTropicalIslandEndingScene_YoshiMot2Wario,
    (s32) yoshisTropicalIslandEndingScene_YoshiMot2Donkey,
    0,
    0,
    0
};

s32 yoshisTropicalIslandEndingScene_WarioMotMario[] = { 2, 0x10001, 0x10039 };
s32 yoshisTropicalIslandEndingScene_WarioMot2Mario[] = { 1, 0x10049 };
s32 yoshisTropicalIslandEndingScene_WarioMot3Mario[] = { 2, 0x10001, 0x10097 };
s32 yoshisTropicalIslandEndingScene_WarioMot4Mario[] = { 1, 0x10028 };
s32 yoshisTropicalIslandEndingScene_WarioMotLuigi[] = { 2, 0x20001, 0x20039 };
s32 yoshisTropicalIslandEndingScene_WarioMot2Luigi[] = { 1, 0x20049 };
s32 yoshisTropicalIslandEndingScene_WarioMot3Luigi[] = { 2, 0x20001, 0x20097 };
s32 yoshisTropicalIslandEndingScene_WarioMot4Luigi[] = { 1, 0x20028 };
s32 yoshisTropicalIslandEndingScene_WarioMotPeach[] = { 2, 0x60001, 0x60039 };
s32 yoshisTropicalIslandEndingScene_WarioMot2Peach[] = { 1, 0x60049 };
s32 yoshisTropicalIslandEndingScene_WarioMot3Peach[] = { 2, 0x60001, 0x60097 };
s32 yoshisTropicalIslandEndingScene_WarioMot4Peach[] = { 1, 0x60028 };
s32 yoshisTropicalIslandEndingScene_WarioMotYoshi[] = { 2, 0x30001, 0x30039 };
s32 yoshisTropicalIslandEndingScene_WarioMot2Yoshi[] = { 1, 0x30049 };
s32 yoshisTropicalIslandEndingScene_WarioMot3Yoshi[] = { 2, 0x30001, 0x30097 };
s32 yoshisTropicalIslandEndingScene_WarioMot4Yoshi[] = { 1, 0x30028 };
s32 yoshisTropicalIslandEndingScene_WarioMotWario[] = { 2, 0x40001, 0x40039 };
s32 yoshisTropicalIslandEndingScene_WarioMot2Wario[] = { 1, 0x40049 };
s32 yoshisTropicalIslandEndingScene_WarioMot3Wario[] = { 2, 0x40001, 0x40097 };
s32 yoshisTropicalIslandEndingScene_WarioMot4Wario[] = { 1, 0x40028 };
s32 yoshisTropicalIslandEndingScene_WarioMotDonkey[] = { 2, 0x50001, 0x50039 };
s32 yoshisTropicalIslandEndingScene_WarioMot2Donkey[] = { 1, 0x50049 };
s32 yoshisTropicalIslandEndingScene_WarioMot3Donkey[] = { 2, 0x50001, 0x50097 };
s32 yoshisTropicalIslandEndingScene_WarioMot4Donkey[] = { 1, 0x50028 };

s32 yoshisTropicalIslandEndingScene_WarioCharMotTbl[] = {
    (s32) yoshisTropicalIslandEndingScene_WarioMotMario,
    (s32) yoshisTropicalIslandEndingScene_WarioMotLuigi,
    (s32) yoshisTropicalIslandEndingScene_WarioMotPeach,
    (s32) yoshisTropicalIslandEndingScene_WarioMotYoshi,
    (s32) yoshisTropicalIslandEndingScene_WarioMotWario,
    (s32) yoshisTropicalIslandEndingScene_WarioMotDonkey
};

s32 yoshisTropicalIslandEndingScene_WarioCharMotTbl2[] = {
    (s32) yoshisTropicalIslandEndingScene_WarioMot2Mario,
    (s32) yoshisTropicalIslandEndingScene_WarioMot2Luigi,
    (s32) yoshisTropicalIslandEndingScene_WarioMot2Peach,
    (s32) yoshisTropicalIslandEndingScene_WarioMot2Yoshi,
    (s32) yoshisTropicalIslandEndingScene_WarioMot2Wario,
    (s32) yoshisTropicalIslandEndingScene_WarioMot2Donkey
};

s32 yoshisTropicalIslandEndingScene_WarioCharMotTbl3[] = {
    (s32) yoshisTropicalIslandEndingScene_WarioMot3Mario,
    (s32) yoshisTropicalIslandEndingScene_WarioMot3Luigi,
    (s32) yoshisTropicalIslandEndingScene_WarioMot3Peach,
    (s32) yoshisTropicalIslandEndingScene_WarioMot3Yoshi,
    (s32) yoshisTropicalIslandEndingScene_WarioMot3Wario,
    (s32) yoshisTropicalIslandEndingScene_WarioMot3Donkey
};

s32 yoshisTropicalIslandEndingScene_WarioCharMotTbl4[] = {
    (s32) yoshisTropicalIslandEndingScene_WarioMot4Mario,
    (s32) yoshisTropicalIslandEndingScene_WarioMot4Luigi,
    (s32) yoshisTropicalIslandEndingScene_WarioMot4Peach,
    (s32) yoshisTropicalIslandEndingScene_WarioMot4Yoshi,
    (s32) yoshisTropicalIslandEndingScene_WarioMot4Wario,
    (s32) yoshisTropicalIslandEndingScene_WarioMot4Donkey
};

s32 yoshisTropicalIslandEndingScene_WarioKoopaMotTbl[] = { 6, 0xA0068, 0xA0069, 0xA006A, 0xA006B, 0xA006C, 0xA006D };
s32 yoshisTropicalIslandEndingScene_WarioNokoMotTbl[] = { 1, 0xA0073 };

FireworkModel yoshisTropicalIslandEndingScene_FireworkTbl1[] = {
    { 0xA014A, {
            0, 0, 0, 0, 68, -6, 0, 0, 67, -56, 0, 0, 63, -103, -103, -102, 63, -103, -103, -102, 63,
            -103, -103, -102
        } },
    { 0xA014C, {
            -61, -56, 0, 0, 68, 122, 0, 0, 67, -56, 0, 0, 63, -103, -103, -102, 63, -103, -103, -102,
            63, -103, -103, -102
        } },
    { 0xA014A, {
            67, -56, 0, 0, 68, -106, 0, 0, 67, -56, 0, 0, 63, -103, -103, -102, 63, -103, -103, -102,
            63, -103, -103, -102
        } },
    { 0xA014C, {
            0, 0, 0, 0, 67, -6, 0, 0, 67, -56, 0, 0, 63, -103, -103, -102, 63, -103, -103, -102, 63,
            -103, -103, -102
        } },
    { 0xA014A, {
            -60, 59, -128, 0, 68, -69, -128, 0, 67, -56, 0, 0, 63, -103, -103, -102, 63, -103, -103,
            -102, 63, -103, -103, -102
        } },
    { 0xA014C, {
            68, 59, -128, 0, 68, 122, 0, 0, 67, -56, 0, 0, 63, -103, -103, -102, 63, -103, -103,
            -102, 63, -103, -103, -102
        } },
    { -1, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 58, -125, 18, 111, 58, -125, 18, 111, 58, -125, 18, 111 } }
};

FireworkPlace yoshisTropicalIslandEndingScene_FireworkTbl2[] = {
    { 0xA014C, { 350.0f, 450.0f, 1160.0f }, { 0.6f, 0.6f, 0.6f } },
    { 0xA014C, { -350.0f, 450.0f, 1160.0f }, { 0.6f, 0.6f, 0.6f } },
    { 0xA014C, { 0.0f, 620.0f, 1135.0f }, { 0.6f, 0.6f, 0.6f } },
    { 0xA014C, { 0.0f, 450.0f, 11600.0f }, { 0.6f, 0.6f, 0.6f } },
    { 0xA00D6, { 350.0f, 450.0f, 1160.0f }, { 0.6f, 0.6f, 0.6f } },
    { 0xA0068, { 350.0f, 450.0f, 1160.0f }, { 0.6f, 0.6f, 0.6f } },
    { 73, { -350.0f, 450.0f, 1160.0f }, { 0.6f, 0.6f, 0.6f } },
    { 0xA00D6, { 0.0f, 620.0f, 1135.0f }, { 0.6f, 0.6f, 0.6f } },
    { 0xA00C1, { 0.0f, 450.0f, 11600.0f }, { 0.6f, 0.6f, 0.6f } },
    { -1, { 0.0f, 0.0f, 0.0f }, { 0.001f, 0.001f, 0.001f } }
};

EndingEffect_YoshisTropicalIslandEndingScene yoshisTropicalIslandEndingScene_FireworkTbl3[] = {
    { 0xA014C, { 350.0f, 300.0f, 1160.0f }, { 62, -52, -52, -51, 62, -52, -52, -51, 62, -52, -52, -51 } },
    { 0xA014C, { -350.0f, 300.0f, 1160.0f }, { 62, -52, -52, -51, 62, -52, -52, -51, 62, -52, -52, -51 } },
    { 0xA014C, { 0.0f, 620.0f, 1135.0f }, { 62, -52, -52, -51, 62, -52, -52, -51, 62, -52, -52, -51 } },
    { -1, { 0.0f, 0.0f, 0.0f }, { 58, -125, 18, 111, 58, -125, 18, 111, 58, -125, 18, 111 } }
};

FireworkHead *yoshisTropicalIslandEndingScene_FireworkGroupTbl[] = {
    yoshisTropicalIslandEndingScene_FireworkTbl1, yoshisTropicalIslandEndingScene_FireworkTbl2,
    yoshisTropicalIslandEndingScene_FireworkTbl3
};

// First entry of ModelNo and TaskObj for the fireworks.
s32 yoshisTropicalIslandEndingScene_FireworkSlot = 10;

WarioGuest yoshisTropicalIslandEndingScene_WarioGuestTbl[] = {
    { { 0, 0, 0 }, 64, NULL, { 0.0f, 810.0f, 1210.0f }, 1 },
    { { 0, 0, 0 }, 50, NULL, { -100.0f, 0.0f, 1237.5f }, 0 },
    { { 0, 0, 0 }, 7, NULL, { -142.5f, 0.0f, 1485.0f }, 1 },
    { { 0, 0, 0 }, 8, yoshisTropicalIslandEndingScene_WarioNokoMotTbl, { -345.0f, 0.0f, 1532.5f }, 1 },
    { { 0, 0, 0 }, 16, NULL, { -150.0f, 130.0f, 1410.0f }, 1 },
    { { 0, 0, 0 }, 14, NULL, { 135.0f, 0.0f, 1610.0f }, 1 },
    { { 0, 0, 0 }, 15, NULL, { -240.0f, 0.0f, 1485.0f }, 1 },
    { { 0, 0, 0 }, 109, NULL, { 262.5f, 210.0f, 1085.0f }, 0 }
};

s16 yoshisTropicalIslandEndingScene_LuigiMotMario[] = { 0, 3, 1, 151, 1, 73, 1, 104, 1, 146 };
s16 yoshisTropicalIslandEndingScene_LuigiMotLuigi[] = { 0, 3, 2, 151, 2, 73, 2, 104, 2, 146 };
s16 yoshisTropicalIslandEndingScene_LuigiMotPeach[] = { 0, 3, 6, 151, 6, 73, 6, 104, 6, 146 };
s16 yoshisTropicalIslandEndingScene_LuigiMotYoshi[] = { 0, 3, 3, 151, 3, 73, 3, 104, 3, 146 };
s16 yoshisTropicalIslandEndingScene_LuigiMotWario[] = { 0, 3, 4, 151, 4, 73, 4, 104, 4, 146 };
s16 yoshisTropicalIslandEndingScene_LuigiMotDonkey[] = { 0, 3, 5, 151, 5, 73, 5, 104, 5, 146 };
s32 yoshisTropicalIslandEndingScene_LuigiKoopaMotTbl[] = { 1, 0xA006A };

// Used as a table of tables of s16 pairs. The list for Toad follows behind it.
s32 yoshisTropicalIslandEndingScene_LuigiCharMotTbl[] = {
    (s32) yoshisTropicalIslandEndingScene_LuigiMotMario,
    (s32) yoshisTropicalIslandEndingScene_LuigiMotLuigi,
    (s32) yoshisTropicalIslandEndingScene_LuigiMotPeach,
    (s32) yoshisTropicalIslandEndingScene_LuigiMotYoshi,
    (s32) yoshisTropicalIslandEndingScene_LuigiMotWario,
    (s32) yoshisTropicalIslandEndingScene_LuigiMotDonkey,
    8,
    0x70002,
    0x70003,
    0x70004,
    0x70005,
    0x70006,
    0x70007,
    0x70008,
    0x70009
};

LuigiGuest yoshisTropicalIslandEndingScene_LuigiGuestTbl[] = {
    { 64, { 0, 0, 0, 0, 68, 99, -128, 0, 68, -49, -48, 0 }, NULL },
    { 7, { 67, -125, 64, 0, 67, 97, 0, 0, 68, -125, 64, 0 }, NULL },
    { 8, { -61, -119, -128, 0, 67, 97, 0, 0, 68, 118, -32, 0 }, NULL },
    { 66, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, NULL },
    { 109, { 67, -125, 64, 0, 67, -81, 0, 0, 68, 100, 32, 0 }, NULL }
};

s32 yoshisTropicalIslandEndingScene_MarioMotMario[] = { 8, 0x10000, 0x10001, 0x10003, 0x10097, 0x10057, 0x1000D, 0x10067, 0x10018 };
s32 yoshisTropicalIslandEndingScene_MarioMotLuigi[] = { 8, 0x20000, 0x20001, 0x20003, 0x20097, 0x20057, 0x2000D, 0x20067, 0x20018 };
s32 yoshisTropicalIslandEndingScene_MarioMotPeach[] = { 8, 0x60000, 0x60001, 0x60003, 0x60097, 0x60057, 0x6000D, 0x60067, 0x60018 };
s32 yoshisTropicalIslandEndingScene_MarioMotYoshi[] = { 8, 0x30000, 0x30001, 0x30003, 0x30097, 0x30057, 0x3000D, 0x30067, 0x30018 };
s32 yoshisTropicalIslandEndingScene_MarioMotWario[] = { 8, 0x40000, 0x40001, 0x40003, 0x40097, 0x40057, 0x4000D, 0x40067, 0x40018 };
s32 yoshisTropicalIslandEndingScene_MarioMotDonkey[] = { 8, 0x50000, 0x50001, 0x50003, 0x50097, 0x50057, 0x50057, 0x50067, 0x50018 };

s32 yoshisTropicalIslandEndingScene_MarioCharMotTbl[] = {
    (s32) yoshisTropicalIslandEndingScene_MarioMotMario,
    (s32) yoshisTropicalIslandEndingScene_MarioMotLuigi,
    (s32) yoshisTropicalIslandEndingScene_MarioMotPeach,
    (s32) yoshisTropicalIslandEndingScene_MarioMotYoshi,
    (s32) yoshisTropicalIslandEndingScene_MarioMotWario,
    (s32) yoshisTropicalIslandEndingScene_MarioMotDonkey
};

s32 yoshisTropicalIslandEndingScene_MarioKinopioMotTbl[] = { 2, 0x70001, 0x70002 };
s32 yoshisTropicalIslandEndingScene_MarioNokoMotTbl[] = { 2, 0xA0073, 0xA0074 };

// Position and rotation.
Vec3f yoshisTropicalIslandEndingScene_MarioRainbowPos[] = {
    { 0.0f, -175.0f, 225.0f },
    { -50.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f }
};

Vec3f yoshisTropicalIslandEndingScene_MarioStarPosTbl[] = {
    { -2200.0f, 0.0f, -400.0f },
    { 0.0f, 0.0f, -400.0f },
    { 2200.0f, 0.0f, -400.0f },
    { 0.0f, -225.0f, 0.0f },
    { 0.0f, -225.0f, 0.0f }
};

s32 D_8010EB78_YoshisTropicalIslandEndingScene = 0;
s32 D_8010EB7C_YoshisTropicalIslandEndingScene = 0;
s32 yoshisTropicalIslandEndingScene_KoopaMotMario[] = { 9, 0x10000, 0x10001, 0x10003, 0x10004, 0x10005, 0x10039, 0x10097, 0x10096, 0x10018 };
s32 yoshisTropicalIslandEndingScene_KoopaMotLuigi[] = { 9, 0x20000, 0x20001, 0x20003, 0x20004, 0x20005, 0x20039, 0x20097, 0x20096, 0x20018 };
s32 yoshisTropicalIslandEndingScene_KoopaMotPeach[] = { 9, 0x60000, 0x60001, 0x60003, 0x60004, 0x60005, 0x60039, 0x60097, 0x60096, 0x60018 };
s32 yoshisTropicalIslandEndingScene_KoopaMotYoshi[] = { 9, 0x30000, 0x30001, 0x30003, 0x30004, 0x30005, 0x30039, 0x30097, 0x30096, 0x30018 };
s32 yoshisTropicalIslandEndingScene_KoopaMotWario[] = { 9, 0x40000, 0x40001, 0x40003, 0x40004, 0x40005, 0x40039, 0x40097, 0x40096, 0x40018 };
s32 yoshisTropicalIslandEndingScene_KoopaMotDonkey[] = { 9, 0x50000, 0x50001, 0x50003, 0x50004, 0x50005, 0x50039, 0x50097, 0x50096, 0x50018 };
s32 yoshisTropicalIslandEndingScene_KoopaMotTbl[] = { 4, 0xA0068, 0xA0069, 0xA006C, 0xA006F };

s32 yoshisTropicalIslandEndingScene_KoopaCharMotTbl[] = {
    (s32) yoshisTropicalIslandEndingScene_KoopaMotMario,
    (s32) yoshisTropicalIslandEndingScene_KoopaMotLuigi,
    (s32) yoshisTropicalIslandEndingScene_KoopaMotPeach,
    (s32) yoshisTropicalIslandEndingScene_KoopaMotYoshi,
    (s32) yoshisTropicalIslandEndingScene_KoopaMotWario,
    (s32) yoshisTropicalIslandEndingScene_KoopaMotDonkey
};

s32 yoshisTropicalIslandEndingScene_KoopaKinopioMotTbl[] = { 1, 0x70002 };
s32 yoshisTropicalIslandEndingScene_KoopaNokoMotTbl[] = { 1, 0xA0073, 0 };

Gfx yoshisTropicalIslandEndingScene_ZClearDL[] = {
    gsDPPipeSync(),
    { { 0xE3000A01, 0x00300000 } },
    { { 0xE200001C, 0x00000000 } },
    { { 0xF7000000, 0xFFFCFFFC } },
    { { 0xF64FC3BC, 0x00000000 } },
    gsSPEndDisplayList(),
};

Vec3f yoshisTropicalIslandEndingScene_KoopaViewScale = { 640.0f, 480.0f, 511.0f };
Vec3f yoshisTropicalIslandEndingScene_KoopaViewTrans = { 640.0f, 480.0f, 511.0f };
s32 D_8010ECF8_YoshisTropicalIslandEndingScene = 0;
s32 D_8010ECFC_YoshisTropicalIslandEndingScene = 0;
s32 yoshisTropicalIslandEndingScene_EternalMotMario[] = { 3, 0x10001, 0x10097, 0x1003B };
s32 yoshisTropicalIslandEndingScene_EternalMotLuigi[] = { 3, 0x20001, 0x20097, 0x2003B };
s32 yoshisTropicalIslandEndingScene_EternalMotPeach[] = { 3, 0x60001, 0x60097, 0x6003B };
s32 yoshisTropicalIslandEndingScene_EternalMotYoshi[] = { 3, 0x30001, 0x30097, 0x3003B };
s32 yoshisTropicalIslandEndingScene_EternalMotWario[] = { 3, 0x40001, 0x40097, 0x4003B };
s32 yoshisTropicalIslandEndingScene_EternalMotDonkey[] = { 3, 0x50001, 0x50097, 0x5003B };

s32 yoshisTropicalIslandEndingScene_EternalCharMotTbl[] = {
    (s32) yoshisTropicalIslandEndingScene_EternalMotMario,
    (s32) yoshisTropicalIslandEndingScene_EternalMotLuigi,
    (s32) yoshisTropicalIslandEndingScene_EternalMotPeach,
    (s32) yoshisTropicalIslandEndingScene_EternalMotYoshi,
    (s32) yoshisTropicalIslandEndingScene_EternalMotWario,
    (s32) yoshisTropicalIslandEndingScene_EternalMotDonkey
};

s32 yoshisTropicalIslandEndingScene_EternalKoopaMotTbl[] = { 1, 0xA006C };
s32 yoshisTropicalIslandEndingScene_EternalMiniKoopaMotTbl[] = { 2, 0xA00E8, 0xA00E9 };
Vec3f yoshisTropicalIslandEndingScene_EternalGoalTbl[] = { { 0.0f, 250.0f, 640.0f }, { 0.0f, 450.0f, 550.0f } };
f32 yoshisTropicalIslandEndingScene_EternalScaleTbl[] = { 8.0f, 0.75f, 0.75f, 0.75f, 0.75f };
s16 yoshisTropicalIslandEndingScene_EternalModelTbl[] = { 104, 7, 8, 109, 64, 0 };

Vec3f yoshisTropicalIslandEndingScene_EternalPathTbl[] = {
    { 0.0f, 0.0f, 0.0f },
    { 560.0f, 2800.0f, 2600.0f },
    { 0.0f, -3000.0f, -4000.0f },
    { -1000.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 0.0f },
    { 300.0f, 2800.0f, 2600.0f },
    { 1000.0f, 2800.0f, 2700.0f }
};

Process *yoshisTropicalIslandEndingScene_EternalCameraProc = NULL;
Vec3f yoshisTropicalIslandEndingScene_EternalKoopaPos = { -340.0f, 0.0f, -435.0f };
s32 yoshisTropicalIslandEndingScene_EternalCharSprTbl[] = { 0xA00ED, 0xA00EE, 0xA00EF, 0xA00F0, 0xA00F1, 0xA00F2 };

SprPos yoshisTropicalIslandEndingScene_EternalCharSprPosTbl[] = {
    { 87.0f, 70.0f },
    { 167.0f, 59.0f },
    { 235.0f, 81.0f },
    { 77.0f, 165.0f },
    { 163.0f, 160.0f },
    { 228.0f, 162.0f }
};

void yoshisTropicalIslandEndingScene_SlotInit(void);
void yoshisTropicalIslandEndingScene_Main(void);
void yoshisTropicalIslandEndingScene_ExitWatch(omObjData *obj);
void yoshisTropicalIslandEndingScene_BackInit(void);

extern s32 yoshisTropicalIslandEndingScene_PressSpr[2];
extern omObjData *yoshisTropicalIslandEndingScene_PressObj;
extern s32 yoshisTropicalIslandEndingScene_ExitTimer;
extern s32 yoshisTropicalIslandEndingScene_EffSlot;
extern s32 yoshisTropicalIslandEndingScene_ModelNo[16];
extern omObjData *yoshisTropicalIslandEndingScene_TaskObj[16];
extern void *yoshisTropicalIslandEndingScene_Trail[16];
extern void *yoshisTropicalIslandEndingScene_ModelObj[16];
void MBPlayerButtonWait(void);

void yoshisTropicalIslandEndingScene_OvlEntry(void) {
    yoshisTropicalIslandEndingScene_BoardNo = GwSystem.curBoardIndex;
    omInitObjMan(100, 100);
    yoshisTropicalIslandEndingScene_BackInit();
    yoshisTropicalIslandEndingScene_SlotInit();
    omAddPrcObj(yoshisTropicalIslandEndingScene_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_ExitWatch);
}

void MBSprSlotScaleSet(s32 index, f32 x, f32 y);

// Makes the second sprite grow and shrink.
void yoshisTropicalIslandEndingScene_PressMain(omObjData *obj) {
    if (obj->work[0] == 0) {
        obj->trans.x += 20.0f;
        if (obj->trans.x >= 360.0f) {
            obj->trans.x -= 360.0f;
        }
    } else {
        obj->work[0]--;
    }
    MBSprSlotScaleSet(yoshisTropicalIslandEndingScene_PressSpr[1], 1.0f, sinf(obj->trans.x * (M_PI / 180.0)) * 0.2f + 0.9f);
}

s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);

// Shows that the players can go on.
void yoshisTropicalIslandEndingScene_PressCreate(void) {
    yoshisTropicalIslandEndingScene_PressSpr[0] = MBSprSlotCreate(0xA0011, 5, 78, 202);
    yoshisTropicalIslandEndingScene_PressSpr[1] = MBSprSlotCreate(0xA0012, 4, 216, 201);
    yoshisTropicalIslandEndingScene_PressObj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_PressMain);
    yoshisTropicalIslandEndingScene_PressObj->trans.x = 0.0f;
    yoshisTropicalIslandEndingScene_PressObj->work[0] = 60;
}

void MBSprSlotKill(s32 index);

void yoshisTropicalIslandEndingScene_PressKill(void) {
    MBSprSlotKill(yoshisTropicalIslandEndingScene_PressSpr[0]);
    MBSprSlotKill(yoshisTropicalIslandEndingScene_PressSpr[1]);
    omDelObj(yoshisTropicalIslandEndingScene_PressObj);
}

// Shows the ending of the board that was played.
void yoshisTropicalIslandEndingScene_Main(void) {
    CharDelay delay;

    if (yoshisTropicalIslandEndingScene_StarFuncTbl[yoshisTropicalIslandEndingScene_BoardNo] != NULL) {
        yoshisTropicalIslandEndingScene_StarFuncTbl[yoshisTropicalIslandEndingScene_BoardNo]();
    }
    yoshisTropicalIslandEndingScene_EndingFuncTbl[yoshisTropicalIslandEndingScene_BoardNo]();
    delay = (CharDelay) {{45, 25, 30, 45, 45, 30}};
    HuPrcSleep(delay.frames[GwPlayer[GwCommon.boardWork[0]].character]);
    CharFXPlay(0x99, GwPlayer[GwCommon.boardWork[0]].character);
    if (yoshisTropicalIslandEndingScene_BoardNo == 0) {
        MBModelMotionWait(yoshisTropicalIslandEndingScene_ModelObj[0]);
    } else {
        MBModelMotionWait(GwPlayer[GwCommon.boardWork[0]].player_obj);
    }
    yoshisTropicalIslandEndingScene_PressCreate();
    HuPrcSleep(0xF);
    PlayMusic(3);
    MBPlayerButtonWait();
    SetBoardFeatureFlag(yoshisTropicalIslandEndingScene_ClearFlagTbl[yoshisTropicalIslandEndingScene_BoardNo]);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void MBTexAnimSlotKillAll();

void yoshisTropicalIslandEndingScene_ExitMain(void) {
    MBTexAnimSlotKillAll();
    MBMotionEndShiftClose();
    MBSprSlotKillAll();
    omOvlGotoEx(0x64, 0, 0x1094);
}

void yoshisTropicalIslandEndingScene_ExitDelay(omObjData *arg0) {
    s32 timer;

    timer = yoshisTropicalIslandEndingScene_ExitTimer + 1;
    yoshisTropicalIslandEndingScene_ExitTimer = timer;
    if (timer >= 5) {
        arg0->func_ptr = yoshisTropicalIslandEndingScene_ExitMain;
    }
}

void yoshisTropicalIslandEndingScene_SlotKillAll(void);
void MBTrailPieceStop(void);
void yoshisTropicalIslandEndingScene_BackKill(void);

void yoshisTropicalIslandEndingScene_ExitFadeWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
    yoshisTropicalIslandEndingScene_BackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
    MBTrailPieceStop();
    yoshisTropicalIslandEndingScene_PressKill();
        yoshisTropicalIslandEndingScene_ExitTimer = 0;
        obj->func_ptr = yoshisTropicalIslandEndingScene_ExitDelay;
    }
}

void yoshisTropicalIslandEndingScene_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(0, 20);
        obj->func_ptr = yoshisTropicalIslandEndingScene_ExitFadeWait;
    }
}

void MBSprSlotInit(void);
void MBTexAnimSlotInit(void);

// Sets up the systems for models, players and effects.
void yoshisTropicalIslandEndingScene_SlotInit(void) {
    s32 effSlot;
    s32 i;
    void **trail;

    MBModelInit();
    MBPlayerModelInit();
    MBTexAnimSlotInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
    MBEffSlotInit();
    effSlot = MBEffSlotCreate(0x2A, 0x20);
    yoshisTropicalIslandEndingScene_EffSlot = effSlot;
    MBEffSlotScaleSet(effSlot, 12.0f, 12.0f, 12.0f);
    for (i = 0; i < 0x10; i++) {
        yoshisTropicalIslandEndingScene_ModelNo[i] = -1;
        yoshisTropicalIslandEndingScene_TaskObj[i] = NULL;
        yoshisTropicalIslandEndingScene_ModelObj[i] = NULL;
        trail = &yoshisTropicalIslandEndingScene_Trail[i];
        *trail = NULL;
    }
}

// Frees all models, objects and effects of a scene.
void yoshisTropicalIslandEndingScene_SlotKillAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    for (i = 0; i < 16; i++) {
        if (yoshisTropicalIslandEndingScene_ModelNo[i] != -1) {
            Hu3DModelKill(yoshisTropicalIslandEndingScene_ModelNo[i]);
            yoshisTropicalIslandEndingScene_ModelNo[i] = -1;
        }
        if (yoshisTropicalIslandEndingScene_TaskObj[i] != NULL) {
            omDelObj(yoshisTropicalIslandEndingScene_TaskObj[i]);
            yoshisTropicalIslandEndingScene_TaskObj[i] = NULL;
        }
        if (yoshisTropicalIslandEndingScene_ModelObj[i] != NULL) {
            MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[i]);
            yoshisTropicalIslandEndingScene_ModelObj[i] = NULL;
        }
        if (yoshisTropicalIslandEndingScene_Trail[i] != NULL) {
            MBTrailStop(yoshisTropicalIslandEndingScene_Trail[i]);
            yoshisTropicalIslandEndingScene_Trail[i] = NULL;
        }
    }
    MBCameraProcKill();
}

void yoshisTropicalIslandEndingScene_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
}

void yoshisTropicalIslandEndingScene_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
