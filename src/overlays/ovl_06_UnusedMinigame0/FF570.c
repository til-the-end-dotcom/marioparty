// An unused minigame for one player: the game, the player, the doors, the chest and the coins.
// Colored blocks fill a room. A ground pound removes a block with all blocks of its color that touch it, and the rest move together. The player has
// one minute to reach a door or the chest behind block 47.
#include "common.h"
#include "UnusedMinigame0.h"

extern Gfx unusedMinigame0_ShapeTris0[];
extern Gfx unusedMinigame0_ShapeTris1[];
extern Gfx unusedMinigame0_ShapeTris2[];
extern Gfx unusedMinigame0_ShapeTris3[];
extern Gfx unusedMinigame0_ShapeTris4[];
extern Gfx unusedMinigame0_ShapeTris5[];

s32 unusedMinigame0_WinMotions[] = { 15, 56, 57, 58, 59 };
s32 unusedMinigame0_LoseMotions[] = { 16, 60, 61, 62, 63 };

DoorDir unusedMinigame0_DoorDirs[] = {
    { 0.0f, -1.0f },
    { -1.0f, 0.0f },
    { 0.0f, -1.0f },
    { 0.0f, -1.0f },
    { 1.0f, 0.0f },
};

f32 unusedMinigame0_DoorAngles[] = { 180.0f, 90.0f, 0.0f, 0.0f, 270.0f };

ExitPoint unusedMinigame0_ExitPoints[] = {
    { 0.0f, 0.0f },
    { 20.0f, 0.0f },
    { 10.0f, 10.0f },
    { 0.0f, 0.0f },
    { -20.0f, 0.0f },
};

EnterMotion unusedMinigame0_EnterMotions[] = {
    { 1, 32 },
    { 1, 32 },
    { 1, 42 },
    { 1, 42 },
    { 1, 32 },
    { 1, 44 },
};

s16 unusedMinigame0_StageFiles[] = { 0, 1, 3, 4, 5, 2, 9, 10, 11, 12 };

CoinPoint unusedMinigame0_CoinPoints[] = {
    { 45, 0, 90 },
    { 10, 35, 180 },
    { -45, 0, 270 },
};

DoorCell unusedMinigame0_DoorCells[] = { // the two places in front of each door
    { 0, 0, 0, 0 },
    { 7, 2, 7, 3 },
    { 4, 5, 5, 5 },
    { 0, 0, 0, 0 },
    { 0, 2, 0, 3 },
};

s16 unusedMinigame0_MapDirs[][2] = {
    { 0, -1 },
    { 0, 1 },
    { -1, 0 },
    { 1, 0 },
};

s16 D_80102BF4_UnusedMinigame0[6] = { 0 };

DoorPoint unusedMinigame0_DoorPoints[] = {
    { 30.0f, -30.0f },
    { 40.0f, 0.0f },
    { 10.0f, 30.0f },
    { -30.0f, 30.0f },
    { -40.0f, 0.0f },
};

s16 unusedMinigame0_DoorWalls[] = { 4, 2, 8, 8, 1, 0 };

s16 unusedMinigame0_ComExitCells[][4] = {
    { 0, 5, 1, 5 },
    { 7, 2, 7, 3 },
    { 4, 5, 5, 5 },
    { 0, 2, 0, 3 },
};

ComExitPoint unusedMinigame0_ComExitPoints[] = {
    { -30.0f, 30.0f },
    { 40.0f, 0.0f },
    { 10.0f, 30.0f },
    { -40.0f, 0.0f },
};

DoorCorner unusedMinigame0_DoorCorners[][4] = {
    { 0 },
    {
        { -4.0f, 0.0f },
        { -4.0f, -27.0f },
        { 4.0f, -27.0f },
        { 4.0f, 0.0f },
    },
    {
        { 0.0f, -4.0f },
        { 27.0f, -3.0f },
        { 27.0f, 2.0f },
        { 0.0f, 4.0f },
    },
    { 0 },
    {
        { 4.0f, 0.0f },
        { 4.0f, 27.0f },
        { -4.0f, 27.0f },
        { -4.0f, 0.0f },
    },
};

f32 D_80102D14_UnusedMinigame0[3] = { 0 };

Vtx unusedMinigame0_ShapeVtx0[] = {
    { { { -14, -20, 20 }, 0, { 0 }, { 208, 0, 117, 255 } } },
    { { { -14, 20, 20 }, 0, { 0 }, { 208, 0, 117, 255 } } },
    { { { -20, 20, 14 }, 0, { 0 }, { 139, 0, 48, 255 } } },
    { { { -20, -20, 14 }, 0, { 0 }, { 139, 0, 48, 255 } } },
    { { { -20, -20, -14 }, 0, { 0 }, { 139, 0, 208, 255 } } },
    { { { -20, 20, -14 }, 0, { 0 }, { 139, 0, 208, 255 } } },
    { { { 14, -20, 20 }, 0, { 0 }, { 48, 0, 117, 255 } } },
    { { { 14, 20, 20 }, 0, { 0 }, { 48, 0, 117, 255 } } },
    { { { 20, -20, 14 }, 0, { 0 }, { 117, 0, 48, 255 } } },
    { { { 20, 20, 14 }, 0, { 0 }, { 117, 0, 48, 255 } } },
    { { { -20, 20, -14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, 14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 14, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, -20, -14 }, 0, { 0 }, { 117, 0, 208, 255 } } },
    { { { 20, 20, -14 }, 0, { 0 }, { 117, 0, 208, 255 } } },
    { { { -14, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 14, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, 14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -14, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, -14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 14, -20, -20 }, 0, { 0 }, { 48, 0, 139, 255 } } },
    { { { 14, 20, -20 }, 0, { 0 }, { 48, 0, 139, 255 } } },
    { { { -14, 20, -20 }, 0, { 0 }, { 208, 0, 139, 255 } } },
    { { { -14, -20, -20 }, 0, { 0 }, { 208, 0, 139, 255 } } },
};

Gfx unusedMinigame0_ShapeTris0[] = {
    gsSPVertex(0x0F000000, 24, 0),
    gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
    gsSP2Triangles(4, 3, 2, 0, 4, 2, 5, 0),
    gsSP2Triangles(0, 6, 7, 0, 0, 7, 1, 0),
    gsSP2Triangles(8, 9, 7, 0, 8, 7, 6, 0),
    gsSP1Triangle(10, 11, 12, 0),
    gsSP2Triangles(8, 13, 14, 0, 8, 14, 9, 0),
    gsSP1Triangle(11, 15, 12, 0),
    gsSP1Triangle(12, 16, 17, 0),
    gsSP1Triangle(12, 18, 10, 0),
    gsSP1Triangle(17, 19, 12, 0),
    gsSP1Triangle(12, 15, 16, 0),
    gsSP2Triangles(20, 21, 14, 0, 20, 14, 13, 0),
    gsSP2Triangles(22, 23, 4, 0, 22, 4, 5, 0),
    gsSP2Triangles(20, 23, 22, 0, 20, 22, 21, 0),
    gsSPEndDisplayList(),
};

Gfx unusedMinigame0_ShapeDl0[] = {
    gsSPDisplayList(unusedMinigame0_ShapeTris0),
    gsSPEndDisplayList(),
};

Vtx unusedMinigame0_ShapeVtx1[] = {
    { { { 14, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 14, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, 14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, -20, 14 }, 0, { 0 }, { 117, 0, 48, 255 } } },
    { { { 20, 20, 14 }, 0, { 0 }, { 117, 0, 48, 255 } } },
    { { { 14, 20, 20 }, 0, { 0 }, { 48, 0, 117, 255 } } },
    { { { 14, -20, 20 }, 0, { 0 }, { 48, 0, 117, 255 } } },
    { { { 20, 20, -14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, 14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, -14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, -20, -14 }, 0, { 0 }, { 117, 0, 208, 255 } } },
    { { { 20, 20, -14 }, 0, { 0 }, { 117, 0, 208, 255 } } },
    { { { -20, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 14, -20, -20 }, 0, { 0 }, { 48, 0, 139, 255 } } },
    { { { 14, 20, -20 }, 0, { 0 }, { 48, 0, 139, 255 } } },
    { { { -20, -20, 20 }, 0, { 0 }, { 0, 0, 127, 255 } } },
    { { { -20, 20, 20 }, 0, { 0 }, { 0, 0, 127, 255 } } },
    { { { -20, -20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
    { { { -20, 20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
};

Gfx unusedMinigame0_ShapeTris1[] = {
    gsSPVertex(0x0F000000, 20, 0),
    gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
    gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
    gsSP1Triangle(2, 8, 0, 0),
    gsSP2Triangles(9, 3, 0, 0, 10, 9, 0, 0),
    gsSP2Triangles(4, 11, 12, 0, 4, 12, 5, 0),
    gsSP1Triangle(0, 13, 10, 0),
    gsSP2Triangles(14, 15, 12, 0, 14, 12, 11, 0),
    gsSP2Triangles(16, 7, 6, 0, 16, 6, 17, 0),
    gsSP2Triangles(14, 18, 19, 0, 14, 19, 15, 0),
    gsSPEndDisplayList(),
};

Gfx unusedMinigame0_ShapeDl1[] = {
    gsSPDisplayList(unusedMinigame0_ShapeTris1),
    gsSPEndDisplayList(),
};

Vtx unusedMinigame0_ShapeVtx2[] = {
    { { { 14, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 14, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, 14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, -14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, -14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 14, -20, -20 }, 0, { 0 }, { 48, 0, 139, 255 } } },
    { { { 14, 20, -20 }, 0, { 0 }, { 48, 0, 139, 255 } } },
    { { { 20, 20, -14 }, 0, { 0 }, { 117, 0, 208, 255 } } },
    { { { 20, -20, -14 }, 0, { 0 }, { 117, 0, 208, 255 } } },
    { { { -20, -20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
    { { { -20, 20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
    { { { 20, -20, 20 }, 0, { 0 }, { 127, 0, 0, 255 } } },
    { { { 20, 20, 20 }, 0, { 0 }, { 127, 0, 0, 255 } } },
};

Gfx unusedMinigame0_ShapeTris2[] = {
    gsSPVertex(0x0F000000, 16, 0),
    gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
    gsSP2Triangles(4, 3, 0, 0, 5, 4, 0, 0),
    gsSP1Triangle(2, 6, 0, 0),
    gsSP1Triangle(0, 7, 5, 0),
    gsSP2Triangles(8, 9, 10, 0, 8, 10, 11, 0),
    gsSP2Triangles(8, 12, 13, 0, 8, 13, 9, 0),
    gsSP2Triangles(14, 11, 10, 0, 14, 10, 15, 0),
    gsSPEndDisplayList(),
};

Gfx unusedMinigame0_ShapeDl2[] = {
    gsSPDisplayList(unusedMinigame0_ShapeTris2),
    gsSPEndDisplayList(),
};

Vtx unusedMinigame0_ShapeVtx3[] = {
    { { { -20, 20, 14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, -14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, -20, 20 }, 0, { 0 }, { 0, 0, 127, 255 } } },
    { { { 20, -20, 20 }, 0, { 0 }, { 0, 0, 127, 255 } } },
    { { { 20, 20, 20 }, 0, { 0 }, { 0, 0, 127, 255 } } },
    { { { -20, 20, 20 }, 0, { 0 }, { 0, 0, 127, 255 } } },
    { { { 20, -20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
    { { { -20, -20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
    { { { -20, 20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
    { { { 20, 20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
};

Gfx unusedMinigame0_ShapeTris3[] = {
    gsSPVertex(0x0F000000, 14, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(3, 0, 2, 0),
    gsSP1Triangle(2, 4, 3, 0),
    gsSP1Triangle(2, 1, 5, 0),
    gsSP2Triangles(6, 7, 8, 0, 6, 8, 9, 0),
    gsSP2Triangles(10, 11, 12, 0, 10, 12, 13, 0),
    gsSPEndDisplayList(),
};

Gfx unusedMinigame0_ShapeDl3[] = {
    gsSPDisplayList(unusedMinigame0_ShapeTris3),
    gsSPEndDisplayList(),
};

Vtx unusedMinigame0_ShapeVtx4[] = {
    { { { -20, 20, -14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, 14 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, -20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
    { { { -20, -20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
    { { { -20, 20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
    { { { 20, 20, -20 }, 0, { 0 }, { 0, 0, 129, 255 } } },
};

Gfx unusedMinigame0_ShapeTris4[] = {
    gsSPVertex(0x0F000000, 10, 0),
    gsSP2Triangles(0, 1, 2, 0, 2, 3, 0, 0),
    gsSP2Triangles(1, 4, 2, 0, 2, 4, 5, 0),
    gsSP2Triangles(6, 7, 8, 0, 6, 8, 9, 0),
    gsSPEndDisplayList(),
};

Gfx unusedMinigame0_ShapeDl4[] = {
    gsSPDisplayList(unusedMinigame0_ShapeTris4),
    gsSPEndDisplayList(),
};

Vtx unusedMinigame0_ShapeVtx5[] = {
    { { { -20, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { 20, 20, 20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
    { { { -20, 20, -20 }, 0, { 0 }, { 0, 127, 0, 255 } } },
};

Gfx unusedMinigame0_ShapeTris5[] = {
    gsSPVertex(0x0F000000, 4, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 1, 3, 0),
    gsSPEndDisplayList(),
};

Gfx unusedMinigame0_ShapeDl5[] = {
    gsSPDisplayList(unusedMinigame0_ShapeTris5),
    gsSPEndDisplayList(),
};

DropVtx unusedMinigame0_DropShape[] = { // 17 vertices, then the display list
    { 0, { 0, 1 }, -20, { 0 }, 0, 0x4000FF },
    { -14, { 0, 1 }, -20, { 0 }, 0, 0x4000FF },
    { -17, { 0, 1 }, -17, { 0 }, 0, 0x4000FF },
    { -20, { 0, 1 }, -14, { 0 }, 0, 0x4000FF },
    { -20, { 0, 1 }, 0, { 0 }, 0, 0x4000FF },
    { -20, { 0, 1 }, 14, { 0 }, 0, 0x4000FF },
    { -17, { 0, 1 }, 17, { 0 }, 0, 0x4000FF },
    { -14, { 0, 1 }, 20, { 0 }, 0, 0x4000FF },
    { 0, { 0, 1 }, 20, { 0 }, 0, 0x4000FF },
    { 14, { 0, 1 }, 20, { 0 }, 0, 0x4000FF },
    { 17, { 0, 1 }, 17, { 0 }, 0, 0x4000FF },
    { 20, { 0, 1 }, 14, { 0 }, 0, 0x4000FF },
    { 20, { 0, 1 }, 0, { 0 }, 0, 0x4000FF },
    { 20, { 0, 1 }, -14, { 0 }, 0, 0x4000FF },
    { 17, { 0, 1 }, -17, { 0 }, 0, 0x4000FF },
    { 14, { 0, 1 }, -20, { 0 }, 0, 0x4000FF },
    { 0, { 0, 5 }, 0, { 0 }, 0, 0x4000FF },
    { 257, { 16, 34 }, 3840, { 0 }, 0x6000220, 0x20420 },
    { 1540, { 6, 32 }, 6, { 8, 32 }, 0x6080A20, 0xA0C20 },
    { 1548, { 14, 32 }, 14, { 16, 32 }, 0x6101220, 0x121420 },
    { 1556, { 22, 32 }, 22, { 24, 32 }, 0x6181A20, 0x1A1C20 },
    { 1564, { 30, 32 }, 30, { 0, 32 }, 0xDF000000, 0 },
};

ShapeTurn unusedMinigame0_ShapeTbl[] = { // shape and turn for the sides that touch the same color
    { 0, 0 },
    { 1, 0 },
    { 1, 1 },
    { 2, 0 },
    { 1, 2 },
    { 3, 0 },
    { 2, 1 },
};

s32 unusedMinigame0_SeedTbl[][8] = { // the rows for three colors or more are in ShapeVtxNums
    { 4, 0, 1, 3, 2, 3, 3, 1 },
    { 4, 3, 2, 2, 4, 2, 4, 1 },
};

s32 D_80103680_UnusedMinigame0[] = { 5, 0 };

s32 unusedMinigame0_ShapeVtxNums[] = { // for the six shapes; after them come the seeds
    24, 20, 16, 14, 10, 4, 0x41C64E6D, 0x45651696, 0xAF63BE8C, 0x3008C321, 0xDE13587, 0xDAEB6AAC, 0x4CD63358,
    0x7F9DFF74, 0xBE50FA40, 0x2E70BBC0, 0x5DA877A1, 0xF1F3C5CD, 0x81F204CD, 0xC8482322, 0x7542D60B, 0x30FAC1EE,
    0x9CB973E6, 0x21D0B74, 0x8C093124, 0xB7EADCAA, 0x8F213E84, 0x18A2628A, 0xEE21BB86, 0xDF297FA7,
};

s32 unusedMinigame0_BlockState = 0;
s32 unusedMinigame0_BufNo = 0;
s32 unusedMinigame0_RandSeed = 0x41C64E6D;

s16 unusedMinigame0_BlockDirs[][2] = {
    { -1, 0 },
    { 1, 0 },
    { 0, -1 },
    { 0, 1 },
};

s16 unusedMinigame0_BlockDirs2[][2] = {
    { -1, 0 },
    { 1, 0 },
    { 0, -1 },
    { 0, 1 },
};

s16 unusedMinigame0_JoinFlags[] = { 1, 4, 8, 2 };
s16 unusedMinigame0_BlockTime = 0;
s32 unusedMinigame0_IsDropStart = 1;
s32 unusedMinigame0_DropSound = 0;
s16 unusedMinigame0_LastZBuf = 0;
s16 D_80103742_UnusedMinigame0 = 0;
s16 D_80103744_UnusedMinigame0 = 0;
s32 unusedMinigame0_PushAngle = 0;
s32 unusedMinigame0_ReadyNum = 0;
s32 unusedMinigame0_LandSound = -1;
f32 unusedMinigame0_PushSize = 1.6f;

s16 unusedMinigame0_CellDirs[][2] = {
    { -1, 0 },
    { 1, 0 },
    { 0, -1 },
    { 0, 1 },
};

s16 unusedMinigame0_CellDirs2[][2] = {
    { -1, 0 },
    { 1, 0 },
    { 0, -1 },
    { 0, 1 },
};

s16 D_80103778_UnusedMinigame0[4] = { 0 };
u8 unusedMinigame0_FinishMes[] = "\x82\x65\x82\x68\x82\x6D\x82\x68\x82\x72\x82\x67"; // "ＦＩＮＩＳＨ"

// Sets up the minigame.
void unusedMinigame0_OvlEntry(void) {
    omObjData *obj;
    omObjData *playerObj;
    omObjData *chestObj;
    s16 i;
    u16 floorNo;
    u16 playerNum;
    u8 view;
    u8 chestNo;

    Hu3DAnimInit(0x32);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    view = omCameraViewAdd();
    ScissorSet(view, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    unusedMinigame0_GameState = 0;
    unusedMinigame0_IsBlocksReady = 0;
    unusedMinigame0_GameWait = 0x78;
    unusedMinigame0_Result = 0;
    unusedMinigame0_IsStopped = 1;
    unusedMinigame0_TimeLeft = 0x708;
    unusedMinigame0_IsZBuf = 0;
    unusedMinigame0_IsChestFound = 0;
    unusedMinigame0_IsIsland = _CheckFlag(FLAG_ISLAND);
    unusedMinigame0_WorkNum = 0;
    unusedMinigame0_ChestNum = 0;
    for (i = 0; i < 0x100; i++) {
        unusedMinigame0_Works[i] = 0;
    }
    unusedMinigame0_CoinNum = 0;
    MgFloorObjNum = 0;
    unusedMinigame0_MainObj = omAddObj(1, 0, 0, -1, unusedMinigame0_MainInit);
    unusedMinigame0_CameraObj = omAddObj(2, 0, 0, -1, unusedMinigame0_CameraInit);
    MgStageObjSet(MgFloorObjNum);
    obj = omAddObj(3, 0xA, 0, -1, unusedMinigame0_StageInit);
    floorNo = MgFloorObjNum;
    MgFloorObjNum = floorNo + 1;
    MgFloorObjs[floorNo] = obj;
    playerObj = omAddObj(4, 0xA, 0x32, -1, unusedMinigame0_PlayerInit);
    playerNum = MgPlayerNum;
    MgPlayerNum = playerNum + 1;
    MgPlayerObjs[playerNum] = playerObj;
    chestObj = omAddObj(5, 1, 0, -1, unusedMinigame0_ChestInit);
    chestNo = unusedMinigame0_ChestNum;
    unusedMinigame0_ChestNum = chestNo + 1;
    unusedMinigame0_ChestObjs[chestNo] = chestObj;
    unusedMinigame0_TimerObj = omAddObj(0, 0, 0, -1, unusedMinigame0_TimerInit);
    unusedMinigame0_BlockInit(3);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 64.0f, 192.0f);
    GMesPreload(unusedMinigame0_FinishMes, 1);
}

// Starts the music and the fade in.
void unusedMinigame0_MainInit(omObjData *obj) {
    obj->func_ptr = unusedMinigame0_Main;
    mgPlayStat = 0;
    SetFadeInTypeAndTime(0, 0x10);
    PlayMusic(0x1F);
}

// Runs the minigame: the start, the time, the result and the end.
void unusedMinigame0_Main(omObjData *obj) {
    switch (unusedMinigame0_GameState) {
    case 0:
        if (--unusedMinigame0_GameWait == 0) {
            unusedMinigame0_GameState++;
            unusedMinigame0_GameWait = 0;
        }
        break;
    case 1:
        if (unusedMinigame0_IsBlocksReady != 0) {
            if (unusedMinigame0_GameWait == 0) {
                GMesCreate(0);
                unusedMinigame0_GameWait = 0x3C;
            } else if (--unusedMinigame0_GameWait == 0) {
                unusedMinigame0_GameState++;
                unusedMinigame0_IsStopped = 0;
                mgPlayStat = 1;
            }
        }
        break;
    case 2:
        if (unusedMinigame0_IsStopped == 0) {
            unusedMinigame0_TimeLeft--;
        }
        if ((unusedMinigame0_TimeLeft == 0) || (unusedMinigame0_Result != 0)) {
            if (unusedMinigame0_IsIsland == 0) {
                unusedMinigame0_GameState++;
                GMesCreate((unusedMinigame0_Result == 0) ? 0x10 : 2);
            } else {
                unusedMinigame0_GameState = 6;
                GMesCreate(2);
            }
            if (unusedMinigame0_IsChestFound == 0) {
                HuAudSeqFadeOut(0x28);
            }
            mgPlayStat = 2;
        }
        break;
    case 3:
        if (GMesStatAllGet() == 2) {
            unusedMinigame0_GameState++;
            if (unusedMinigame0_Result != 0) {
                if (unusedMinigame0_IsChestFound != 0) {
                    PlayMusic(0x33);
                    unusedMinigame0_GameWait = 0x24;
                } else {
                    GwPlayer[unusedMinigame0_PlayerNo].coins_mg++;
                    PlayMusic(0x35);
                    unusedMinigame0_GameWait = 0x5A;
                    unusedMinigame0_GameState++;
                }
            } else {
                PlayMusic(0x34);
                unusedMinigame0_GameWait = 0x12;
            }
        }
        break;
    case 4:
        if (--unusedMinigame0_GameWait == 0) {
            if (unusedMinigame0_Result != 0) {
                CharFXPlay(0x450, GwPlayer[unusedMinigame0_PlayerNo].character + 1);
                unusedMinigame0_GameWait = 0x5A;
                unusedMinigame0_GameState++;
            } else {
                CharFXPlay(0x449, GwPlayer[unusedMinigame0_PlayerNo].character + 1);
                unusedMinigame0_GameWait = 0x48;
                unusedMinigame0_GameState++;
            }
        }
        break;
    case 5:
        if (--unusedMinigame0_GameWait == 0) {
            unusedMinigame0_GameState = -1;
            unusedMinigame0_Result = -1;
            if (unusedMinigame0_IsIsland != 0) {
                HuAudFXAllFadeOut(0x28);
            }
            InitFadeOut(0, 0x14);
        }
        break;
    case 6:
        if (GMesStatAllGet() == 2) {
            unusedMinigame0_GameState = 5;
            unusedMinigame0_GameWait = 0x3C;
        }
        break;
    }
    if (unusedMinigame0_GameState != 0) {
        unusedMinigame0_IsBlocksReady = unusedMinigame0_BlockMain(unusedMinigame0_IsZBuf);
    }
    if (omSysExitReq != 0) {
        unusedMinigame0_Result = -1;
    }
    ((void (*)(void)) unusedMinigame0_Exit)();
}

// Leaves the overlay.
void unusedMinigame0_Exit(omObjData *obj) {
    if (unusedMinigame0_Result < 0 && WipeStatGet() == 0) {
        unusedMinigame0_WorkKill();
        unusedMinigame0_BlockKill();
        HuAudSeqStop();
        omOvlReturnEx(1);
    }
}

// Shows the clock.
void unusedMinigame0_TimerInit(omObjData *obj) {
    obj->work[0] = GMesCreate(8, unusedMinigame0_TimeLeft / 30, 160, 24);
    obj->func_ptr = unusedMinigame0_TimerMain;
}

// Shows the time that is left.
void unusedMinigame0_TimerMain(omObjData *obj) {
    if ((unusedMinigame0_TimeLeft == 0) || (unusedMinigame0_Result != 0)) {
        obj->func_ptr = NULL;
        GMesTimerEnd();
        return;
    }
    GMesTimerValueSet((unusedMinigame0_TimeLeft + 0x1D) / 30);
}

// Object function: creates the player; the first one who is no opponent.
void unusedMinigame0_PlayerInit(omObjData *obj) {
    CraneObjWork *objWork;
    PlayerData *work;
    s16 playerNo;
    s16 playerNo2;
    s32 model;
    s32 no;
    s32 dir;
    s32 head;
    u8 charNo;

    playerNo = 0;
    if (GwPlayer->group != 0) {
        playerNo2 = 1;
        do {
            playerNo2 = playerNo + 1;
            playerNo = playerNo2;
        } while (GwPlayer[playerNo2].group != 0);
    }
    unusedMinigame0_PlayerNo = playerNo;
    if (GwPlayer[playerNo].flags & 1) {
        unusedMinigame0_ComRouteInit();
    }
    charNo = GwPlayer[unusedMinigame0_PlayerNo].character;
    dir = CharFileNoTbl[charNo].motionDir;
    model = CharFileNoTbl[charNo].model[0];
    head = CharFileNoTbl[charNo].model[1];
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, dir, model, unusedMinigame0_PlayerNo, 0x699, 0x699);
    MgPhysicsInit();
    MgPlayerSubModelCreate((s32) obj, 9, dir | head, 0x699, 600.0f);
    HuMtxTransF((f32 (*)[4]) HmfModelData[obj->model[1]].mtx[0], 0.0f, 15.0f, 0.0f);
    MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 0);
    obj->model[3] = LoadFormFile(0x19, 0x289);
    obj->model[4] = LoadFormFile(0x1A, 0x289);
    obj->model[7] = LoadFormFile(0x1E, 0xA8D);
    obj->model[8] = LoadFormFile(0x1D, 0xA8D);
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegister(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegister(obj, 8, dir | 9, 1, 0x1D);
    MgPlayerMotionRegister(obj, 9, dir | 0xA, 1, 0x27);
    MgPlayerMotionRegister(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegister(obj, 0x12, dir | 0x1C, 2, 0);
    MgPlayerMotionRegister(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x60, 1, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x61, 1, 0);
    MgPlayerMotionRegister(obj, 0x20, dir | 0x67, 0, 0);
    no = (s32) (unusedMinigame0_Rand() * 2) >> 0x10;
    MgPlayerMotionRegister(obj, 0xD, dir | unusedMinigame0_WinMotions[no], 2, 0);
    MgPlayerMotionRegister(obj, 0xE, dir | unusedMinigame0_LoseMotions[no], 1, 0x78);
    MgPlayerMotionRegister(obj, 0xB, dir | 0xB, 1, 0);
    MgPlayerMotionRegister(obj, 0x23, dir | 0x93, 1, 0);
    obj->func_ptr = unusedMinigame0_PlayerMain;
    MgObjTransSet((s32) obj, 300.0f, 0.0f, -400.0f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    work = obj->data;
    work->stateFlags |= 0x8000;
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    objWork = unusedMinigame0_WorkCreate(obj);
    objWork->pos.x = obj->trans.x;
    objWork->pos.y = obj->trans.y;
    objWork->pos.z = obj->trans.z;
    MgStickSpeedDiv = 4.0f;
}

// Turns an angle toward another one, by step at most.
f32 unusedMinigame0_AngleStep(f32 angle, f32 goal, f32 step) {
    if (angle != goal) {
        if (((((f64 (*)(f64, f64)) fmod)(angle - goal, 360.0) < 0.0) ? (((f64 (*)(f64, f64)) fmod)(angle - goal, 360.0) + 360.0) : ((f64 (*)(f64, f64)) fmod)(angle - goal, 360.0)) <= 180.0) {
            angle -= step;
            if (angle < 0.0) {
                angle += 360.0;
            }
            if (((((f64 (*)(f64, f64)) fmod)(angle - goal, 360.0) < 0.0) ? (((f64 (*)(f64, f64)) fmod)(angle - goal, 360.0) + 360.0) : ((f64 (*)(f64, f64)) fmod)(angle - goal, 360.0)) > 180.0) {
                angle = goal;
            }
        } else {
            angle += step;
            if (angle >= 360.0) {
                angle -= 360.0;
            }
            if (((((f64 (*)(f64, f64)) fmod)(angle - goal, 360.0) < 0.0) ? (((f64 (*)(f64, f64)) fmod)(angle - goal, 360.0) + 360.0) : ((f64 (*)(f64, f64)) fmod)(angle - goal, 360.0)) <= 180.0) {
                angle = goal;
            }
        }
    }
    return angle;
}

// One step of the player. Modes: 0 comes in, 1 plays, 2 leaves by a door, 3 found the chest, 4 the time is up.
void unusedMinigame0_PlayerMain(omObjData *obj) {
    f32 dx;
    f32 dz;
    PlayerData *player;
    RunWork *w;
    RunWork *cam;
    f32 dist;
    f32 len;
    f32 val;
    f32 angle;
    s8 pad;
    s32 x;
    s32 z;
    s32 oldFlags;
    s16 i;
    s16 rest;

    player = obj->data;
    w = (RunWork *) unusedMinigame0_WorkPtrGet(obj);
    if (w->init >= 0) {
        w->init |= 0x80C0;
        w->flags = 1;
        w->radius = w->height = 4;
        w->start.x = HmfModelData[obj->model[0]].posX;
        w->start.y = HmfModelData[obj->model[0]].posY;
        w->start.z = HmfModelData[obj->model[0]].posZ;
        w->step = 0;
        w->time = unusedMinigame0_EnterMotions[GwPlayer[player->playerNo].character].time;
        w->goalX = w->goalZ = 0;
        w->routeNo = 0;
        w->stuck = 0;
        w->hitNo = -1;
        w->doorTime = 0;
        w->doorNo = 0;
        player->velY = 0;
        MgPlayerMotionSet(obj, unusedMinigame0_EnterMotions[GwPlayer[player->playerNo].character].motion);
        MgPlayerSePlay((s32) player, 0);
        return;
    }
    pad = player->padNo;
    switch (w->mode) {
        case 0:
            switch (w->step) {
                case 0:
                    obj->trans.x += -unusedMinigame0_DoorDirs[0].x * 0.4 * 10.0;
                    obj->trans.z += -unusedMinigame0_DoorDirs[0].z * 0.4 * 10.0;
                    if (Hu3DMotionTimeGet(obj->model[0]) == 0.0f) {
                        MgPlayerSePlay((s32) player, 0);
                    }
                    if (--w->time == 0) {
                        w->step++;
                        w->time = 16;
                        w->goalX = 2;
                        unusedMinigame0_DoorOrders[0] = 2;
                        MgPlayerMotionSet(obj, 0);
                    } else {
                        unusedMinigame0_CameraSet(300.0f, obj->trans.x, obj->trans.y + 80.0, obj->trans.z, -10.0f, obj->rot.y + 180.0, 0.0f);
                    }
                    break;
                case 1:
                    if (w->time != 0) {
                        if (--w->time == 0) {
                            w->old.y = w->jump = 24.0f;
                            MgPlayerMotionSet(obj, 9);
                            HuAudFXPlayPlayerChecked(0x145, 0);
                            unusedMinigame0_CameraPointAdd(300.0f, 0.0f, 0.0f, 200.0f, -90.0f, 0.0f, 0.0f, 0x20);
                            unusedMinigame0_CameraPointAdd(1006.0f, 0.0f, 0.0f, 0.0f, -90.0f, 0.0f, 0.0f, 0x20);
                            omVibrate(unusedMinigame0_PlayerNo, 2, 2, 0x14);
                        }
                    } else {
                        obj->trans.z += 4.0;
                        obj->trans.y += w->old.y;
                        w->old.y += -4.0;
                        if (w->old.y < 0.0 && obj->trans.y < 0.0) {
                            w->start.y = 0.0f;
                            if (--w->goalX == 0) {
                                w->step++;
                                w->time = 32;
                                w->old.x = w->start.x;
                                w->old.z = w->start.z;
                                MgPlayerMotionSet(obj, 0xB);
                                w->angle = atan2df(0.0 - w->start.x, 0.0 - w->start.z);
                            } else {
                                w->old.y = w->jump = w->jump / 2.0;
                            }
                        }
                    }
                    break;
                case 2:
                    if (obj->rot.y != w->angle) {
                        if (obj->rot.y > w->angle) {
                            obj->rot.y -= 4.0;
                            if (obj->rot.y < w->angle) {
                                obj->rot.y = w->angle;
                            }
                        } else {
                            obj->rot.y += 4.0;
                            if (obj->rot.y > w->angle) {
                                obj->rot.y = w->angle;
                            }
                        }
                    }
                    if (--w->time == 0) {
                        w->step++;
                        MgPlayerMotionSet(obj, 0x23);
                    }
                    break;
                case 3:
                    if (unusedMinigame0_IsBlocksReady != 0) {
                        w->mode++;
                        player->angle = obj->rot.y;
                        HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, obj->rot.y, 0.0f);
                        obj->rot.y = 0.0f;
                        MgPlayerMotionSet(obj, 0);
                    }
                    break;
            }
            break;
        case 1:
            oldFlags = player->stateFlags;
            w->old.x = obj->trans.x;
            w->old.z = obj->trans.z;
            if (GwPlayer[unusedMinigame0_PlayerNo].flags & 1) {
                ContStkY[pad] = 0;
                ContStkX[pad] = 0;
                ContBtnTrg[pad] = 0;
                ContBtn[pad] = 0;
                if (!(w->flags & 2)) {
                    if (!(w->flags & 8)) {
                        x = unusedMinigame0_ComRoute[w->routeNo].x;
                        z = unusedMinigame0_ComRoute[w->routeNo].z;
                        w->routeNo++;
                        if (w->routeNo <= unusedMinigame0_ComRouteNum) {
                            w->goalX = (x - 4) * 10.0 * 10.0 + 50.0;
                            w->goalZ = (z - 3) * 10.0 * 10.0 + 50.0;
                        } else {
                            w->flags |= 8;
                            w->exitNo = unusedMinigame0_ComExitGet(&w->goalX, &w->goalZ);
                        }
                    }
                    w->flags |= 2;
                } else if (!(w->flags & 4)) {
                    if (!(w->flags & 0x80) && w->stuck < 16) {
                        dx = w->goalX;
                        dx -= obj->trans.x;
                        dz = w->goalZ;
                        dz -= obj->trans.z;
                    } else if (!(w->flags & 8)) {
                        if (w->goalX > 0) {
                            dx = 100.0f;
                        } else {
                            dx = -100.0f;
                        }
                        dx -= obj->trans.x;
                        dz = 0.0 - obj->trans.z;
                    } else {
                        dx = unusedMinigame0_ExitPoints[w->exitNo].x * 10.0 - obj->trans.x;
                        dz = unusedMinigame0_ExitPoints[w->exitNo].z * 10.0 - obj->trans.z;
                    }
                    dist = sqrtf(dx * dx + dz * dz) / 10.0;
                    if (dist > 8.0) {
                        dist = 8.0f;
                    }
                    len = dist * 6.0 + 24.0;
                    angle = atan2df(dx, -dz);
                    ContStkX[pad] = sindf(angle) * len;
                    ContStkY[pad] = cosdf(angle) * len;
                    if (dist < 2.0) {
                        w->flags |= 4;
                    }
                    if (w->flags & 0x10) {
                        ContBtn[pad] = ContBtnTrg[pad] = 0x8000;
                    }
                    if (w->flags & 0x80) {
                        w->stuck++;
                    } else {
                        w->stuck = 0;
                    }
                } else if ((w->flags & 4) && !(w->flags & 8)) {
                    if (!(player->actionFlags & 0x20)) {
                        ContBtn[pad] = ContBtnTrg[pad] = 0x8000;
                    } else if (!(player->actionFlags & 0x200) && obj->trans.y >= 200.0) {
                        ContBtn[pad] = ContBtnTrg[pad] = 0x2000;
                    }
                }
            }
            MgPlayerMain(obj);
            if (obj->trans.y >= 100.0 && (player->blinkFrame == 0 || player->blinkFrame == 1)) {
                HuAudFXStop(player->hitPlayerNo);
                if (player->blinkFrame == 0) {
                    player->hitPlayerNo = HuSndSePlayPlayer(GwPlayer[unusedMinigame0_PlayerNo].character + 0x1F7, 0);
                } else {
                    player->hitPlayerNo = HuSndSePlayPlayer(GwPlayer[unusedMinigame0_PlayerNo].character + 0x1FE, 0);
                }
                player->blinkFrame = 14;
            }
            if (~oldFlags & player->stateFlags & 0x80) {
                if (unusedMinigame0_IsStopped == 0) {
                    unusedMinigame0_BlockHit((obj->trans.x / 100.0 + 4.0), obj->trans.z / 100.0 + 3.0);
                    w->flags &= 0xFFF9;
                }
            }
            if (unusedMinigame0_IsStopped == 0 && unusedMinigame0_TimeLeft == 0) {
                w->flags |= 0x40;
                unusedMinigame0_IsStopped = 1;
            }
            if ((w->flags & 0x40) && !(player->actionFlags & 0x220)) {
                w->mode = 4;
                w->step = 0;
                w->time = 0;
                unusedMinigame0_IsZBuf = 1;
                Hu3DModelTaskModeSet(obj->model[0], 0);
                Hu3DModelTaskModeSet(obj->model[9], 0);
                for (i = 0; i < 3; i++) {
                    HmfModelData[((s32 *) unusedMinigame0_BlockModels)[i]].hmf->objs->attr |= 0x10000;
                    HmfModelData[((s32 *) unusedMinigame0_BlockModels)[i]].attr |= 0x80;
                }
                HuMtxIdentF(HmfModelData[obj->model[0]].mtx[0]);
                obj->rot.y = player->angle;
                if (obj->rot.y < 0.0f) {
                    obj->rot.y += 360.0;
                }
                val = atan2df(0.0 - obj->trans.x, 0.0 - obj->trans.z);
                angle = (unusedMinigame0_BlockHeightGet(obj->trans.x / 10.0, obj->trans.z / 10.0) + 8.0) * 10.0;
                unusedMinigame0_CameraPointAdd(300.0f, 0.0f, angle, 0.0f, -90.0f, 0.0f, 0.0f, 0x20);
                unusedMinigame0_CameraPointAdd(300.0f, obj->trans.x, angle, obj->trans.z, -20.0f, val, 0.0f, 0);
            }
            i = unusedMinigame0_WallPosFix(obj);
            if (i != 0 && !(player->actionFlags & 0x220) && obj->trans.y == 0.0) {
                i = unusedMinigame0_DoorFind(obj->trans.x, obj->trans.z, i);
                if (i > 0 && unusedMinigame0_IsDoorOpen[i] != 0) {
                    if (w->doorNo < 0) {
                        w->doorTime = 0;
                        w->doorNo = i;
                    } else if (unusedMinigame0_IsStopped == 0) {
                        if (++w->doorTime >= 4) {
                            w->mode = 2;
                            w->step = 1;
                            w->time = 16;
                            w->exitNo = i;
                            MgPlayerMotionSet(obj, 1);
                            MgPlayerSePlay((s32) player, 0);
                            mgPlayStat = 2;
                            HuMtxIdentF(HmfModelData[obj->model[0]].mtx[0]);
                            obj->rot.x = 0.0f;
                            obj->rot.y = unusedMinigame0_DoorAngles[i];
                            obj->rot.z = 0.0f;
                            unusedMinigame0_CameraPointAdd(300.0f, 0.0f, 0.0f, 0.0f, -90.0f, 0.0f, 0.0f, 0x14);
                            unusedMinigame0_CameraPointAdd(400.0f, obj->trans.x, obj->trans.y + 80.0, obj->trans.z, -5.0f, obj->rot.y - 180.0, 0.0f, 0);
                            unusedMinigame0_IsStopped = 1;
                            unusedMinigame0_IsZBuf = 1;
                            Hu3DModelTaskModeSet(obj->model[0], 0);
                            Hu3DModelTaskModeSet(obj->model[9], 0);
                            for (i = 0; i < 3; i++) {
                                HmfModelData[((s32 *) unusedMinigame0_BlockModels)[i]].hmf->objs->attr |= 0x10000;
                                HmfModelData[((s32 *) unusedMinigame0_BlockModels)[i]].attr |= 0x80;
                            }
                            unusedMinigame0_Result = 1;
                        }
                    }
                } else {
                    w->doorNo = -1;
                }
            } else {
                w->doorNo = -1;
            }
            if (unusedMinigame0_IsStopped == 0 && obj->trans.y < 100.0) {
                i = unusedMinigame0_ChestHitCheck(obj, obj->trans.x - w->old.x, obj->trans.z - w->old.z, (f32) w->radius * 10.0);
                if (i >= 0 && unusedMinigame0_ChestObjs[i]->work[0] == 0 && w->hitNo < 0 && obj->trans.y < 100.0) {
                    w->flags |= 0x20;
                    w->hitNo = i;
                    GwPlayer[unusedMinigame0_PlayerNo].coins_mg += 10;
                    unusedMinigame0_IsStopped = unusedMinigame0_IsChestFound = 1;
                    omVibrate(unusedMinigame0_PlayerNo, 0x14, 0, 0x14);
                }
            }
            if ((w->flags & 0x20) && !(player->actionFlags & 0x220)) {
                unusedMinigame0_DoorOrders[1] = unusedMinigame0_DoorOrders[2] = unusedMinigame0_DoorOrders[4] = 2;
                unusedMinigame0_CameraPointAdd(300.0f, 0.0f, 0.0f, 0.0f, -90.0f, 0.0f, 0.0f, 0x28);
                unusedMinigame0_CameraPointAdd(400.0f, -300.0f, 80.0f, 200.0f, -5.0f, 180.0f, 0.0f, 0);
                unusedMinigame0_IsZBuf = 1;
                HuMtxIdentF(HmfModelData[obj->model[0]].mtx[0]);
                Hu3DModelTaskModeSet(obj->model[0], 0);
                Hu3DModelTaskModeSet(obj->model[9], 0);
                for (i = 0; i < 3; i++) {
                    HmfModelData[((s32 *) unusedMinigame0_BlockModels)[i]].hmf->objs->attr |= 0x10000;
                    HmfModelData[((s32 *) unusedMinigame0_BlockModels)[i]].attr |= 0x80;
                }
                w->mode = 3;
                w->step = 0;
                w->time = 16;
            }
            break;
        case 2:
            switch (w->step) {
                case 0:
                    obj->trans.x += unusedMinigame0_DoorDirs[w->exitNo].x * 0.8 * 10.0;
                    obj->trans.z += unusedMinigame0_DoorDirs[w->exitNo].z * 0.8 * 10.0;
                    obj->rot.y = unusedMinigame0_AngleStep(obj->rot.y, unusedMinigame0_DoorAngles[w->doorNo], 20.0f);
                    if (--w->time == 0) {
                        w->step++;
                        w->time = 16;
                        MgPlayerMotionSet(obj, 0);
                    }
                    if (Hu3DMotionTimeGet(obj->model[0]) == 0.0f) {
                        MgPlayerSePlay((s32) player, 0);
                    }
                    break;
                case 1:
                    if (--w->time == 0) {
                        w->step++;
                        if (unusedMinigame0_IsChestFound != 0) {
                            w->time = 120;
                        } else {
                            w->time = 32;
                        }
                        MgPlayerMotionSet(obj, 1);
                        MgPlayerSePlay((s32) player, 0);
                    }
                    break;
                case 2:
                    obj->trans.x += -unusedMinigame0_DoorDirs[w->exitNo].x * 0.4 * 10.0;
                    obj->trans.z += -unusedMinigame0_DoorDirs[w->exitNo].z * 0.4 * 10.0;
                    if (--w->time == 0) {
                        MgPlayerMotionSet(obj, 0);
                        w->step++;
                        w->time = 32;
                        w->turn = ((f64 (*)(f64, f64)) fmod)(unusedMinigame0_DoorAngles[w->doorNo] + 180.0, 360.0);
                    }
                    if (Hu3DMotionTimeGet(obj->model[0]) == 0.0f) {
                        MgPlayerSePlay((s32) player, 0);
                    }
                    break;
                case 3:
                    obj->rot.y = unusedMinigame0_AngleStep(obj->rot.y, w->turn, 20.0f);
                    if (--w->time == 0) {
                        w->step++;
                        w->time = 8;
                        unusedMinigame0_DoorOrders[w->exitNo] = 2;
                    }
                    break;
                case 4:
                    if (--w->time == 0) {
                        w->step = -1;
                        HmfModelData[obj->model[0]].attr |= 4;
                    }
                    break;
            }
            break;
        case 3:
            switch (w->step) {
                case 0:
                    dx = -300.0 - obj->trans.x;
                    dz = 200.0 - obj->trans.z;
                    len = sqrtf(dx * dx + dz * dz);
                    if (len < 10.0) {
                        MgPlayerMotionSet(obj, 0);
                        if (--w->time == 0) {
                            w->step++;
                            unusedMinigame0_ChestObjs[w->hitNo]->work[2] = 1;
                            HuAudSeqFadeOut(0x28);
                        }
                    } else {
                        obj->trans.x += dx / len * 6.0;
                        obj->trans.z += dz / len * 6.0;
                        MgPlayerMotionSet(obj, 1);
                        MgPlayerSePlay((s32) player, 0);
                    }
                    dx = unusedMinigame0_ChestObjs[0]->trans.x - obj->trans.x;
                    dz = unusedMinigame0_ChestObjs[0]->trans.z - obj->trans.z;
                    atan2df(dx, dz);
                    obj->rot.y = unusedMinigame0_AngleStep(obj->rot.y, 0.0f, 10.0f);
                    break;
                case 1:
                    if (unusedMinigame0_GameState == 4) {
                        w->step++;
                        w->time = 66;
                        w->turn = 8;
                        MgPlayerMotionSet(obj, 0xD);
                        w->angle = obj->rot.y;
                    }
                    break;
                case 2:
                    if (w->turn != 0) {
                        w->turn--;
                        rest = 8 - w->turn;
                        obj->rot.y = w->angle + (f32) rest / 8.0 * (180.0 - w->angle);
                    }
                    if (--w->time == 0) {
                        w->mode = 2;
                        w->step = 0;
                        w->time = 24;
                        w->goalX = 3;
                        unusedMinigame0_DoorOrders[3] = 1;
                        MgPlayerMotionSet(obj, 1);
                        MgPlayerSePlay((s32) player, 0);
                        w->doorNo = 3;
                    }
                    break;
            }
            break;
        case 4:
            obj->rot.y = unusedMinigame0_AngleStep(obj->rot.y, atan2df(0.0 - obj->trans.x, 0.0 - obj->trans.z), 20.0f);
            MgPlayerMotionSet(obj, 0xE);
            break;
    }
    w->flags &= 0xFF6F;
    cam = MgFloorObjs[0]->data;
    dx = obj->trans.x / 10.0;
    dz = obj->trans.z / 10.0;
    unusedMinigame0_DoorEdgesSet(MgFloorObjs[0]);
    if ((s16) unusedMinigame0_CircleHitCheck(&dx, &dz, w->radius) != 0) {
        w->flags |= 0x80;
    }
    obj->trans.x = dx * 10.0;
    obj->trans.z = dz * 10.0;
    if (obj->trans.y < 100.0) {
        unusedMinigame0_BlockEdgesSet(dx, dz);
        if ((s16) unusedMinigame0_CircleHitCheck(&dx, &dz, sindf((100.0 - obj->trans.y) / 100.0 * 90.0) * w->radius) != 0) {
            w->flags |= 0x10;
        }
        obj->trans.x = dx * 10.0;
        obj->trans.z = dz * 10.0;
    }
    val = unusedMinigame0_BlockHeightGet(dx, dz);
    cam->start.x = val * 10.0;
    if (obj->trans.y < val * 10.0) {
        obj->trans.y = val * 10.0;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, val * 10.0, obj->trans.z);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    if (w->mode != 1) {
        MgPlayerMotionUpdate(obj);
    }
}

// Object function: creates the room, its doors and the three coins at the doors.
void unusedMinigame0_StageInit(omObjData *obj) {
    StageWork *work;
    omObjData *coinObj;
    s16 i;
    u16 objNo;

    obj->func_ptr = unusedMinigame0_StageMain;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    for (i = 0; i < 0xA; i++) {
        obj->model[i] = ModelRead(unusedMinigame0_StageFiles[i] | 0x180000, 0xA9);
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        if (i == 1) {
            Hu3DModelPosSet(obj->model[1], 0.0f, 400.0f, 0.0f);
        }
        if (i >= 6) {
            Hu3DModelColorChangeInit(obj->model[i]);
            Hu3DModelTPLvlSet(obj->model[i], 0);
            HmfModelData[obj->model[i]].attr |= 4;
        }
        Hu3DModelDynamicFree(obj->model[i]);
    }
    unusedMinigame0_DoorOrders[0] = 1;
    unusedMinigame0_IsDoorOpen[0] = 1;
    for (i = 1; i < 5; i++) {
        unusedMinigame0_DoorOrders[i] = 0;
        unusedMinigame0_IsDoorOpen[i] = 0;
    }
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 1;
    work->no = 0;
    MgObjBoxSet(obj, 0.0f, -2000.0f, -2000.0f, 2000.0f, 2000.0f);
    for (i = 0; i < 3; i++) {
        coinObj = omAddObj(5, 2, 0, -1, unusedMinigame0_CoinInit);
        objNo = MgObjNum;
        MgObjNum = objNo + 1;
        MgObjs[objNo] = coinObj;
        coinObj->trans.x = unusedMinigame0_CoinPoints[i].x * 10.0;
        coinObj->trans.y = 40.0f;
        coinObj->trans.z = unusedMinigame0_CoinPoints[i].z * 10.0;
        coinObj->rot.y = unusedMinigame0_CoinPoints[i].angle;
        coinObj->work[3] = 0;
    }
}

// Opens the doors that no block covers and closes the others.
void unusedMinigame0_StageMain(omObjData *obj) {
    HmfNodeData *node;
    void *mtx;
    f32 y;
    s16 i;
    u8 mdl;

    for (i = 0; i < 5; i++) {
        mdl = obj->model[i + 1];
        node = HmfModelData[mdl].hmf->nodes;
        if (((unusedMinigame0_IsStopped == 0) & (i != 0)) && i != 3) {
            if (unusedMinigame0_BlockMap[unusedMinigame0_DoorCells[i].x0][unusedMinigame0_DoorCells[i].z0] == 0 && unusedMinigame0_BlockMap[unusedMinigame0_DoorCells[i].x1][unusedMinigame0_DoorCells[i].z1] == 0) {
                unusedMinigame0_DoorOrders[i] = 1;
            } else {
                unusedMinigame0_DoorOrders[i] = 2;
            }
        }
        switch (unusedMinigame0_DoorOrders[i]) {
        case 0:
            break;
        case 1:
            if (i == 0) {
                y = HmfModelData[mdl].posY;
                if (y == 0.0) {
                    PlaySound(0x19A);
                }
                if (y < 400.0) {
                    y += 25.0;
                    if (y >= 400.0) {
                        y = 400.0f;
                        unusedMinigame0_DoorOrders[i] = 0;
                    }
                    Hu3DModelPosSet(mdl, 0.0f, y, 0.0f);
                }
            } else {
                if (unusedMinigame0_IsDoorOpen[i] == 0) {
                    HmfModelData[obj->model[i + 5]].attr &= ~4;
                }
                y = node->rot.y;
                if (y == 0.0) {
                    if (i != 3) {
                        PlaySound(0x1F2);
                    } else {
                        PlaySound(0x198);
                    }
                }
                if (y < 120.0) {
                    y += 10.0;
                    if (y >= 100.0) {
                        y = 100.0f;
                        unusedMinigame0_DoorOrders[i] = 0;
                    }
                    node->rot.y = y;
                    mtx = node->mtx[0];
                    guTranslateF(mtx, node->basePos.x, node->basePos.y, node->basePos.z);
                    MtxRotate(mtx, 0.0f, node->rot.y, 0.0f);
                }
                Hu3DModelTPLvlSet(obj->model[i + 5], y * 2.125);
            }
            unusedMinigame0_IsDoorOpen[i] = 1;
            break;
        case 2:
            if (i == 0) {
                y = HmfModelData[mdl].posY;
                if (y > 0.0) {
                    y -= 25.0;
                    if (y <= 0.0) {
                        y = 0.0f;
                        unusedMinigame0_DoorOrders[0] = 0;
                        PlaySound(0x19E);
                    }
                    Hu3DModelPosSet(mdl, 0.0f, y, 0.0f);
                }
            } else {
                y = node->rot.y;
                if (y > 0.0) {
                    y -= 10.0;
                    if (y <= 0.0) {
                        y = 0.0f;
                        unusedMinigame0_DoorOrders[i] = 0;
                        PlaySound(0x1F4);
                    }
                    node->rot.y = y;
                    mtx = node->mtx[0];
                    guTranslateF(mtx, node->basePos.x, node->basePos.y, node->basePos.z);
                    MtxRotate(mtx, 0.0f, node->rot.y, 0.0f);
                    HmfModelData[obj->model[i + 5]].attr |= 4;
                }
                Hu3DModelTPLvlSet(obj->model[i + 5], y * 2.125);
            }
            unusedMinigame0_IsDoorOpen[i] = 0;
            break;
        }
    }
}

// Object function: creates the chest and its ten coins.
void unusedMinigame0_ChestInit(omObjData *obj) {
    f32 pos[2];
    omObjData *coinObj;
    s16 i;
    u16 objNo;

    pos[0] = -35.0f;
    pos[1] = 25.0f;
    obj->func_ptr = unusedMinigame0_ChestMain;
    obj->trans.x = pos[0] * 10.0;
    obj->trans.y = 0.0f;
    obj->trans.z = pos[1] * 10.0;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.y = 180.0f;
    obj->model[0] = ModelRead(0x180006, 0x99);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], 2.0f, 2.0f, 2.0f);
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    obj->work[0] = 0;
    obj->work[2] = 0;
    obj->work[3] = unusedMinigame0_CoinNum;
    for (i = 0; i < 0xA; i++) {
        coinObj = omAddObj(5, 2, 0, -1, unusedMinigame0_CoinInit);
        objNo = MgObjNum;
        MgObjNum = objNo + 1;
        MgObjs[objNo] = coinObj;
        coinObj->trans.x = obj->trans.x;
        coinObj->trans.y = obj->trans.y + 40.0;
        coinObj->trans.z = obj->trans.z;
        coinObj->work[1] = i * 4;
        coinObj->work[3] = 1;
    }
}

// Opens the chest, lets it blink and ends the minigame.
void unusedMinigame0_ChestMain(omObjData *obj) {
    u8 time;
    u8 time2;

    switch (obj->work[0]) {
    case 0:
        if (obj->work[2] != 0) {
            obj->work[0]++;
            obj->work[1] = 0x20;
            HmfModelData[obj->model[0]].motionSpeed = 1.0f;
            PlaySound(0x196);
            return;
        }
        return;
    case 1:
        time = obj->work[1] - 1;
        obj->work[1] = time;
        if (!time) {
            obj->work[0]++;
            obj->work[1] = 0x10;
            obj->work[2] |= 0x80;
            return;
        }
        break;
    case 2:
        time2 = obj->work[1] - 1;
        obj->work[1] = time2;
        if (!time2) {
            obj->work[0] = 0xFF;
        } else {
            (&HmfModelData[obj->model[0]])->attr ^= 4;
        }
        if (obj->work[1] == 6) {
            unusedMinigame0_Result = 1;
        }
        break;
    }
}

// Object function: creates a coin; work[3] is 1 for one from the chest.
void unusedMinigame0_CoinInit(omObjData *obj) {
    CoinData *coin;

    obj->data = HuMemAllocTag(0x6C, 0x7918);
    memset(obj->data, 0, 0x6C);
    obj->func_ptr = unusedMinigame0_CoinMain;
    coin = obj->data;
    MgObjSpriteModelSet((s32) obj, 0x21, 0x289, 8);
    if (obj->work[3] != 0) {
        (&HmfModelData[obj->model[0]])->attr |= 4;
    } else {
        HmfModelObjAttrSet(obj->model[0], 0x70000000, 0);
    }
    MgObjSpriteModelAdd(obj, 1, 0x2A, 0x68D, 8);
    HmfSprAlphaSet(coin->sprNo, 0xC0);
    HmfSprColorSet(coin->sprNo, 0xFF, 0xFF, 0xBE);
    MgObjScaleSet(obj, 1.5f, 1.5f, 1.5f);
    obj->work[0] = 0;
    unusedMinigame0_CoinNum++;
}

// A coin flies around the player who comes near; those of the chest follow when it is open.
void unusedMinigame0_CoinMain(omObjData *obj) {
    CoinView *coin;
    omObjData *target;
    f32 dx;
    f32 dy;
    f32 dz;
    u8 sprNo;

    coin = obj->data;
    target = *MgPlayerObjs;
    if (obj->work[3] == 0) {
        dx = gCameraList->pos.x - obj->trans.x;
        dy = gCameraList->pos.y - obj->trans.y;
        dz = gCameraList->pos.z - obj->trans.z;
        obj->rot.x = atan2df(dy, sqrtf(dx * dx + dz * dz));
    }
    switch (obj->work[0]) {
    case 0:
        if (obj->work[3] == 0) {
            dx = target->trans.x - obj->trans.x;
            dz = target->trans.z - obj->trans.z;
            if (sqrtf(dx * dx + dz * dz) < 100.0) {
                obj->work[0]++;
                obj->work[1] = 32;
                dx = target->trans.x - obj->trans.x;
                dz = target->trans.z - obj->trans.z;
                coin->angle = -atan2df(dz, -dx);
                coin->radius = sqrtf(dx * dx + dz * dz);
                coin->startY = obj->trans.y;
            }
        } else if (unusedMinigame0_ChestObjs[0]->work[2] & 0x80) {
            if (obj->work[1] == 0) {
                obj->work[0]++;
                obj->work[1] = 32;
                dx = target->trans.x - obj->trans.x;
                dz = target->trans.z - obj->trans.z;
                coin->angle = -atan2df(dz, -dx);
                coin->radius = sqrtf(dx * dx + dz * dz);
                coin->startY = obj->trans.y;
                HmfModelData[obj->model[0]].attr &= ~4;
            } else {
                obj->work[1]--;
            }
        }
        break;
    case 1:
        dz = (f32) obj->work[1] / 32.0 * coin->radius;
        obj->trans.x = cosdf(coin->angle) * dz + target->trans.x;
        obj->trans.z = sindf(coin->angle) * dz + target->trans.z;
        obj->trans.y = coin->startY + sindf((f32) (32 - obj->work[1]) * 4.21875) * 10.0 * 10.0;
        coin->angle += 22.5;
        if (--obj->work[1] == 0) {
            obj->work[0]++;
            PlaySound(0xFC);
            HmfModelData[obj->model[0]].attr |= 4;
            HmfModelData[obj->model[1]].attr &= ~4;
            sprNo = coin->sprNo;
            HmfSprFrameSet(sprNo, 0);
            HmfSprAttrChange(sprNo, 6, 6);
            Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelScaleSet(obj->model[1], 3.0f, 3.0f, 3.0f);
            Hu3DModelScaleSet(obj->model[1], 6.0f, 6.0f, 6.0f);
            coin->blinkTime = 0;
        }
        break;
    }
}

// Plans the blocks that the computer player hits: first some random ones, then the best ones.
void unusedMinigame0_ComRouteInit(void) {
    MapColumn map[8];
    s16 hitX;
    s16 hitZ;
    ComNodeView *node;
    s16 randNum;
    s16 i;

    randNum = 5 - (GwPlayer[unusedMinigame0_PlayerNo].cpu_difficulty >> 1);
    unusedMinigame0_ComNodes = HuMemDirectMalloc(0x927C0);
    unusedMinigame0_ComLeafs = HuMemDirectMalloc(0x9C40);
    unusedMinigame0_MapGet(map);
    i = 0;
    if (randNum > 0) {
        while (1) {
            if (!((unusedMinigame0_MapRandHitGet((MapView *) map, &hitX, &hitZ) << 0x10) != 0)) {
                break;
            }
            unusedMinigame0_MapHit(map, hitX, hitZ);
            unusedMinigame0_ComRoute[unusedMinigame0_ComRouteNum].x = hitX;
            unusedMinigame0_ComRoute[unusedMinigame0_ComRouteNum].z = hitZ;
            unusedMinigame0_ComRouteNum++;
            i++;
            if (i >= randNum) {
                break;
            }
        }
    }
    if (i == randNum) {
        while (1) {
            ((void (*)()) unusedMinigame0_ComTreeInit)(map);
            node = unusedMinigame0_ComBestGet();
            if (node == NULL) {
                break;
            }
            unusedMinigame0_ComRoute[unusedMinigame0_ComRouteNum].x = node->hitX;
            unusedMinigame0_ComRoute[unusedMinigame0_ComRouteNum].z = node->hitZ;
            unusedMinigame0_MapCopy(&node->unk_00[1], map);
            unusedMinigame0_ComRouteNum++;
        }
    }
    HuMemDirectFree(unusedMinigame0_ComNodes);
    HuMemDirectFree(unusedMinigame0_ComLeafs);
}

// Copies a map without the marks.
void unusedMinigame0_MapCopy(u8 (*src)[6], u8 (*dst)[6]) {
    s16 i;
    s16 j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            dst[j][i] = src[j][i] & 0x7F;
        }
    }
}

// Direction of a neighbor with the same color, or -1.
s32 unusedMinigame0_MapNearGet(MapView *map, s16 mapX, s16 mapZ, u8 color) {
    s32 i;
    u32 x;
    u32 y;

    if (color != 0) {
        if (color & 0x80) {
            return -1;
        }
        for (i = 0; i < 4; i++) {
            x = mapX + unusedMinigame0_MapDirs[i][0];
            if (x < 8) {
                y = mapZ + unusedMinigame0_MapDirs[i][1];
                if ((y < 6) && (((u8 (*)[6]) map)[x][y] == color)) {
                    return (s16) i;
                }
            }
        }
    }
    return -1;
}

// Changes a place to a random one of the blocks that would vanish with it.
void unusedMinigame0_MapRandCellGet(MapView *map, CellX *cellX, CellZ *cellZ) {
    u8 stack[48][2];
    u8 seen[48][2];
    s16 x;
    s16 y;
    s16 n;
    s16 m;
    s32 d;
    s16 k;
    u8 color;

    color = ((u8 (*)[6]) map)[*(s16 *) cellX][*(s16 *) cellZ];
    m = 0;
    stack[0][0] = *(s16 *) cellX;
    stack[0][1] = *(s16 *) cellZ;
    n = 1;
    x = *(s16 *) cellX;
    y = *(s16 *) cellZ;
    do {
        ((u8 (*)[6]) map)[x][y] |= 0x80;
        d = unusedMinigame0_MapNearGet(map, x, y, color);
        if ((s16) d < 0) {
            if (--n >= 0) {
                x = stack[n][0];
                y = stack[n][1];
            }
        } else {
            x += unusedMinigame0_MapDirs[(s16) d][0];
            y += unusedMinigame0_MapDirs[(s16) d][1];
            stack[n][0] = x;
            stack[n][1] = y;
            n++;
            seen[m][0] = x;
            seen[m][1] = y;
            m++;
        }
    } while (n >= 0);
    k = (unusedMinigame0_Rand() * m) >> 16;
    *(s16 *) cellX = seen[k][0];
    *(s16 *) cellZ = seen[k][1];
}

// Builds the tree of the next four hits.
void unusedMinigame0_ComTreeInit(s32 map) {
    ComNode *node;

    unusedMinigame0_ComNodeNum = 0;
    unusedMinigame0_ComLeafNum = 0;
    unusedMinigame0_ComDepth = 0;
    unusedMinigame0_ComNodeNum = 1;
    node = unusedMinigame0_ComNodes;
    node->parent = NULL;
    node->childNum = 0;
    node->blockNum = 0x30;
    unusedMinigame0_MapCopy(map, &node->map);
    unusedMinigame0_ComNodeAdd(node);
}

// Adds every possible hit to a node of the tree.
void unusedMinigame0_ComNodeAdd(ComNode *node) {
    s16 hitX;
    s16 hitZ;
    ComNode *next;
    s16 i;
    s16 z;
    s32 x;
    u16 leafNo;
    u16 leafNo2;
    u16 no;
    u8 *nextMap;
    u8 *map;

    next = NULL;
    unusedMinigame0_ComDepth++;
    z = 0;
    map = &node->map;
    do {
        for (i = 0; i < 8; i++) {
            x = i;
            if ((s16) unusedMinigame0_MapNearGet((MapView *) map, x, z, *(u8 *) ((s32) node + (x * 6) + z + 1)) >= 0) {
                no = unusedMinigame0_ComNodeNum;
                unusedMinigame0_ComNodeNum = no + 1;
                next = &unusedMinigame0_ComNodes[(s16) no];
                nextMap = &next->map;
                unusedMinigame0_MapCopy(map, nextMap);
                next->blockNum = unusedMinigame0_MapHit(nextMap, x, z);
                hitX = i;
                hitZ = z;
                unusedMinigame0_MapRandCellGet((MapView *) map, (CellX *) &hitX, (CellZ *) &hitZ);
                next->hitX = hitX;
                next->hitZ = hitZ;
                next->parent = node;
                next->childNum = 0;
                node->childNum++;
                if (unusedMinigame0_ComDepth < 4) {
                    unusedMinigame0_ComNodeAdd(next);
                } else {
                    leafNo = unusedMinigame0_ComLeafNum;
                    unusedMinigame0_ComLeafNum = leafNo + 1;
                    *(s32 *) ((s32) unusedMinigame0_ComLeafs + ((s16) leafNo * 4)) = next;
                }
            }
        }
        z++;
    } while (z < 6);
    if (next == NULL) {
        leafNo2 = unusedMinigame0_ComLeafNum;
        unusedMinigame0_ComLeafNum = leafNo2 + 1;
        *(s32 *) ((s32) unusedMinigame0_ComLeafs + ((s16) leafNo2 * 4)) = node;
    }
    unusedMinigame0_ComDepth--;
}

// First hit on the way to the leaf with the fewest blocks.
ComNodeView *unusedMinigame0_ComBestGet(void) {
    ComNodeView *p;
    s32 i;
    u8 min;
    s32 best;
    s8 v;

    min = -1;
    best = 0;
    for (i = 0; i < unusedMinigame0_ComLeafNum; i++) {
        p = ((ComNodeView **) unusedMinigame0_ComLeafs)[i];
        v = *(s8 *) p;
        if (v < min) {
            min = v;
            best = i;
        }
    }
    p = ((ComNodeView **) unusedMinigame0_ComLeafs)[best];
    if (p->parent == NULL) {
        return NULL;
    }
    for (; ((ComNodeView *) p->parent)->parent != NULL; p = (ComNodeView *) p->parent) {
    }
    return p;
}

// Chooses a random block that can vanish; returns 0 if there is none.
s32 unusedMinigame0_MapRandHitGet(MapView *map, s16 *hitX, s16 *hitZ) {
    u8 cells[48][2];
    s16 x;
    s16 y;
    s16 n;
    s32 no;

    n = 0;
    for (y = 0; y < 6; y++) {
        for (x = 0; x < 8; x++) {
            if ((s16) unusedMinigame0_MapNearGet(map, x, y, ((u8 (*)[6]) map)[x][y]) >= 0) {
                cells[n][0] = x;
                cells[n][1] = y;
                n++;
            }
        }
    }
    if (n != 0) {
        no = (s32) (unusedMinigame0_Rand() * n) >> 0x10;
        *hitX = cells[no][0];
        *hitZ = cells[no][1];
        return 1;
    }
    return 0;
}
