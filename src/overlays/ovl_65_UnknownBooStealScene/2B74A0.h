#include "common.h"

extern Object* unknownBooStealScene_TeresaObj;

void unknownBooStealScene_Main(void);
void unknownBooStealScene_ModelInit(void);
void unknownBooStealScene_BackInit(void);
void unknownBooStealScene_ExitWatch(omObjData *arg0);

typedef struct TeresaPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} TeresaPos; // size 0xC

typedef struct PlayerPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} PlayerPos; // size 0xC

typedef struct ThiefSprPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} ThiefSprPos; // size 0x8

typedef struct ThiefSprDir {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} ThiefSprDir; // size 0x8

typedef struct TargetList {
    /* 0x00 */ s32 flag[4];
} TargetList;

extern s32 mbCharNameMesTbl[];
extern Object *unknownBooStealScene_StarObj;
extern s32 unknownBooStealScene_MapViewNo;
extern s32 unknownBooStealScene_StarTrail;
extern TeresaPos unknownBooStealScene_TeresaPosTbl[];
extern PlayerPos unknownBooStealScene_PlayerPosTbl[];
extern ThiefSprPos unknownBooStealScene_ThiefSprPosTbl[];
extern ThiefSprDir unknownBooStealScene_ThiefSprDirTbl[];
extern TargetList unknownBooStealScene_NoTarget;
extern s32 D_800F95A0_UnknownBooStealScene;
extern f64 D_800F95A8_UnknownBooStealScene;
extern f64 D_800F95B0_UnknownBooStealScene;
extern f64 D_800F95B8_UnknownBooStealScene;
extern u8 unknownBooStealScene_BoardNo;
// Player who has met Boo.
extern u8 unknownBooStealScene_PlayerNo;
// 0 to 3 for turns before 10, 20, 40 and after that. Boo steals 5 coins more in each stage.
extern u8 unknownBooStealScene_TurnStage;
// The players in the order of their rank.
extern s32 unknownBooStealScene_RankPlayer[];
// Second entry of RankPlayer.
extern s32 unknownBooStealScene_RankPlayer1;
// Third entry of RankPlayer.
extern s32 unknownBooStealScene_RankPlayer2;
// Choice of a computer player: 0 = coins, 1 = star, 2 = nothing.
extern s32 unknownBooStealScene_ComChoice;
extern s32 unknownBooStealScene_ComTarget;
// Rank of the player that a computer player steals from.
extern s32 unknownBooStealScene_ComTargetRank;
extern u8 unknownBooStealScene_StarChanceTbl[][4];
extern u8 unknownBooStealScene_TargetTbl[][3];
extern u8 unknownBooStealScene_CoinBaseTbl[];
