// The unused minigame with the colored blocks: the blocks, and the drops that turn into them at the start.
#include "common.h"
#include "UnusedMinigame0.h"

// Creates the blocks, their models and the drops.
void unusedMinigame0_BlockInit(s16 colorNum) {
    unusedMinigame0_BlockState = 0;
    unusedMinigame0_ShapeInit();
    unusedMinigame0_BlockTblInit(colorNum);
    unusedMinigame0_DropInit();
    unusedMinigame0_BlockTblClean();
    unusedMinigame0_MapGet((MapColumn *) unusedMinigame0_BlockMap);
    Hu3DModelAttrChange(unusedMinigame0_BlockModels->low, 4, 4);
    Hu3DModelAttrChange(unusedMinigame0_BlockModels[1].low, 4, 4);
    Hu3DModelAttrChange(unusedMinigame0_BlockModels[2].low, 4, 4);
    Hu3DModelAttrChange(unusedMinigame0_DropModelLow, 4, 4);
}

// Gives the blocks a place and a color; block 47 is always in the corner of the chest.
void unusedMinigame0_BlockTblInit(s32 colorNum) {
    Block *block;
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 y;
    void *data;

    x = 0;
    y = 0;
    unusedMinigame0_RandSeed = unusedMinigame0_SeedTbl[colorNum][rand8() & 7];
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            unusedMinigame0_BlockTbl[j][i] = NULL;
        }
    }
    unusedMinigame0_BlockTbl[0][5] = &unusedMinigame0_Blocks[47];
    for (j = 0; j < 0x30; j++) {
        block = &unusedMinigame0_Blocks[j];
        if (j < 0x28) {
            while (1) {
                x = unusedMinigame0_RandMod(8);
                y = unusedMinigame0_RandMod(6);
                if (((BlockRow *) unusedMinigame0_BlockTbl + x)->cell[y] == NULL) {
                    ((BlockRow *) unusedMinigame0_BlockTbl + x)->cell[y] = &unusedMinigame0_Blocks[j];
                    break;
                }
            }
        } else if (j == 0x2F) {
            x = 0;
            y = 5;
        } else {
            for (i = 0; i < 6; i++) {
                for (k = 0; k < 8; k++) {
                    if (((BlockRow *) unusedMinigame0_BlockTbl + k)->cell[i] == NULL) {
                        x = k;
                        y = i;
                        ((BlockRow *) unusedMinigame0_BlockTbl + k)->cell[i] = &unusedMinigame0_Blocks[j];
                        i = 8;
                        k = 8;
                    }
                }
            }
        }
        block->gridX = x;
        block->gridZ = y;
        block->x = (x * 40.0) + -140.0;
        block->z = (y * 40.0) + -100.0;
        ((s32 *) block)[5] = unusedMinigame0_RandMod(colorNum);
        block->shade = 0;
        block->joinFlags = 0;
        block->turn = 0;
        block->shape = 0;
        block->shakeFlags = 1;
        block->isChecked = 0;
        block->state = 0;
        block->moveX = block->moveZ = 0.0f;
        block->moveTime = 0;
        block->parent = 0;
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            block = &unusedMinigame0_Blocks[j + (i * 8)];
            unusedMinigame0_BlockJoin(block, 0);
            if (block->shape == 0) {
                block->shade = 0x70;
            }
        }
    }
    for (j = 0; j < 3; j++) {
        unusedMinigame0_BlockDls[j] = HuMemDirectMalloc(0x1E00);
        ((s32 *) &unusedMinigame0_BlockModels)[j] = Hu3DDisplayListModelCreate(0x19, unusedMinigame0_BlockDls[j], 4);
    }
    unusedMinigame0_BlockDraw(0);
    Hu3DModelScaleSet(((s32 *) &unusedMinigame0_BlockModels)[0], 2.5f, 2.5f, 2.5f);
    Hu3DModelScaleSet(((s32 *) &unusedMinigame0_BlockModels)[1], 2.5f, 2.5f, 2.5f);
    Hu3DModelScaleSet(((s32 *) &unusedMinigame0_BlockModels)[2], 2.5f, 2.5f, 2.5f);
    data = DataRead(0x180007);
    *(s32 *) &unusedMinigame0_EffectAnim = SprAnimRead(data);
    HuMemDirectFree(data);
    *(s32 *) &unusedMinigame0_EffectSprite = SprCreate(0x20, 0);
    for (j = 0; j < 0x20; j++) {
        SprAnimSet(unusedMinigame0_EffectSprite, j, *(s32 *) &unusedMinigame0_EffectAnim, 0);
        SprAttrSet(unusedMinigame0_EffectSprite, j, 0x9000);
        HuSprAnmModeSet(unusedMinigame0_EffectSprite, j, 2);
        HuSprAnmSpeedSet((s16) unusedMinigame0_EffectSprite, (s16) j, 1.0f);
        unusedMinigame0_Effects[j].isOn = 0;
        (unusedMinigame0_Effects + j)->time = 0;
        unusedMinigame0_Effects[j].unk_08 = 0;
    }
}

// Frees the memory of the blocks and the drops.
void unusedMinigame0_BlockKill(void) {
    typedef struct { void *cell[3]; } UnusedMinigame0_Ptr3;
    typedef struct { UnusedMinigame0_Ptr3 row[4]; } UnusedMinigame0_Page;
    typedef struct { UnusedMinigame0_Page pg[3]; } UnusedMinigame0_PtrSet;
    typedef struct { void *cell[4][3]; } Pg;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    Pg *set;

    for (i = 0; i < 3; i++) {
        HuMemDirectFree(unusedMinigame0_BlockDls[i]);
    }
    for (i = 0; i < 6; i++) {
        for (j = 1; j < 3; j++) {
            for (k = 0; k < 4; k++) {
                for (l = 0; l < 3; l++) {
                    set = (Pg *) &unusedMinigame0_Shapes[i];
                    HuMemDirectFree(set[j].cell[k][l]);
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        HuMemDirectFree(unusedMinigame0_DropDls[i]);
        for (j = 0; j < 4; j++) {
            HuMemDirectFree(((UnusedMinigame0_Ptr3 *) unusedMinigame0_WobbleVtxs + j)->cell[i]);
            HuMemDirectFree(((UnusedMinigame0_Ptr3 *) unusedMinigame0_SpreadVtxs + j)->cell[i]);
            HuMemDirectFree(((UnusedMinigame0_Ptr3 *) unusedMinigame0_SpareVtxs + j)->cell[i]);
        }
    }
}

// Sets up the six shapes of a block and copies them for the versions that are stretched.
void unusedMinigame0_ShapeInit(void) {
    typedef struct { s32 word[4]; } Row;
    typedef struct { Row *cell[3]; } UnusedMinigame0_Ptr3;
    typedef struct { UnusedMinigame0_Ptr3 row[4]; } UnusedMinigame0_Page;
    typedef struct { UnusedMinigame0_Page pg[3]; } UnusedMinigame0_PtrSet;
    typedef struct { Row *cell[4][3]; } Pg;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    Row *q;
    Pg *set;
    s32 m;

    (unusedMinigame0_ShapeDls)[0] = unusedMinigame0_ShapeDl0;
    ((Gfx **) unusedMinigame0_ShapeDls)[1] = unusedMinigame0_ShapeDl1;
    ((Gfx **) unusedMinigame0_ShapeDls)[2] = unusedMinigame0_ShapeDl2;
    ((Gfx **) unusedMinigame0_ShapeDls)[3] = unusedMinigame0_ShapeDl3;
    ((Gfx **) unusedMinigame0_ShapeDls)[4] = unusedMinigame0_ShapeDl4;
    ((Gfx **) unusedMinigame0_ShapeDls)[5] = unusedMinigame0_ShapeDl5;
    ((Row *(*)[3][4][3]) unusedMinigame0_Shapes)[0][0][0][0] = (Row *) unusedMinigame0_ShapeVtx0;
    ((Row *(*)[3][4][3]) unusedMinigame0_Shapes)[1][0][0][0] = (Row *) unusedMinigame0_ShapeVtx1;
    ((Row *(*)[3][4][3]) unusedMinigame0_Shapes)[2][0][0][0] = (Row *) unusedMinigame0_ShapeVtx2;
    ((Row *(*)[3][4][3]) unusedMinigame0_Shapes)[3][0][0][0] = (Row *) unusedMinigame0_ShapeVtx3;
    ((Row *(*)[3][4][3]) unusedMinigame0_Shapes)[4][0][0][0] = (Row *) unusedMinigame0_ShapeVtx4;
    ((Row *(*)[3][4][3]) unusedMinigame0_Shapes)[5][0][0][0] = (Row *) unusedMinigame0_ShapeVtx5;
    for (i = 0; i < 6; i++) {
        for (j = 1; j < 3; j++) {
            for (k = 0; k < 4; k++) {
                for (l = 0; l < 3; l++) {
                    q = HuMemDirectMalloc(unusedMinigame0_ShapeVtxNums[i] * sizeof(Row));
                    set = (Pg *) &unusedMinigame0_Shapes[i];
                    set[j].cell[k][l] = q;
                    for (m = 0; m < unusedMinigame0_ShapeVtxNums[i]; m++) {
                        (set[j].cell[k][l])[m] = ((Row *) unusedMinigame0_Shapes[i].base)[m];
                    }
                }
            }
        }
    }
}

// Marks the blocks that vanish when this one is hit, and counts how far the others move.
s32 unusedMinigame0_BlockVanishStart(s32 hitX, s32 hitZ) {
    Block *block;
    Block *near;
    Block *above;
    Block *other;
    Block *moved;
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 y;

    block = unusedMinigame0_BlockTbl[hitX][hitZ];
    if (block == NULL) {
        return 0;
    }
    block->parent = NULL;
    block->isChecked = 1;
    for (i = 0; i < 4; i++) {
        x = unusedMinigame0_BlockDirs[i][0] + block->gridX;
        if ((x >= 0) && (x < 8)) {
            y = unusedMinigame0_BlockDirs[i][1] + block->gridZ;
            if ((y >= 0) && (y < 6)) {
                near = unusedMinigame0_BlockTbl[x][y];
                if ((near != NULL) && (((s32 *) block)[5] == ((s32 *) near)[5])) {
                    near->parent = block;
                    unusedMinigame0_BlockJoin(near, 1);
                    block->state = 1;
                }
            }
        }
    }
    if (block->state != 0) {
        for (i = block->gridZ - 1; i >= 0; i--) {
            above = unusedMinigame0_BlockTbl[block->gridX][i];
            if (above != NULL) {
                above->moveZ += 1.0f;
            }
        }
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 6; j++) {
                other = unusedMinigame0_BlockTbl[i][j];
                if ((other != NULL) && (other->state == 0)) {
                    break;
                }
            }
            if (j == 6) {
                for (k = i; k < 8; k++) {
                    for (j = 0; j < 6; j++) {
                        moved = unusedMinigame0_BlockTbl[k][j];
                        if (moved != NULL) {
                            moved->moveX += 1.0f;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

// Follows the blocks of the same color that touch each other: marks them to vanish, or sets their shape.
void unusedMinigame0_BlockJoin(Block *block, s32 isVanish) {
    Block *near;
    Block *above;
    s32 i;
    s32 x;
    s32 y;

    if (block->isChecked == 0) {
        block->isChecked = 1;
        block->joinFlags = 0;
        for (i = 0; i < 4; i++) {
            x = unusedMinigame0_BlockDirs2[i][0] + block->gridX;
            if ((x >= 0) && (x < 8)) {
                y = unusedMinigame0_BlockDirs2[i][1] + block->gridZ;
                if ((y >= 0) && (y < 6)) {
                    near = unusedMinigame0_BlockTbl[x][y];
                    if ((near != NULL) && (near->state == 0) && (((s32 *) block)[5] == ((s32 *) near)[5])) {
                        if (near->isChecked == 0) {
                            near->parent = block;
                            unusedMinigame0_BlockJoin(near, isVanish);
                        }
                        block->joinFlags |= unusedMinigame0_JoinFlags[i];
                    }
                }
            }
        }
        if (isVanish != 0) {
            block->state = 1;
            for (i = block->gridZ - 1; i >= 0; i--) {
                above = unusedMinigame0_BlockTbl[block->gridX][i];
                if (above != NULL) {
                    above->moveZ += 1.0f;
                }
            }
        } else {
            block->shape = unusedMinigame0_ShapeTbl[block->joinFlags].shape;
            block->turn = unusedMinigame0_ShapeTbl[block->joinFlags].turn;
        }
    }
}

// The player hit a block from above; returns 1 if blocks vanish.
s32 unusedMinigame0_BlockHit(s16 x, s16 z) {
    if ((s16) unusedMinigame0_BlockVanishStart(x, z) == 0) {
        return 0;
    }
    unusedMinigame0_MapGet(&unusedMinigame0_BlockMap);
    unusedMinigame0_MapHit(&unusedMinigame0_BlockMap, x, z);
    if (unusedMinigame0_BlockTbl[x][z]->state != 0) {
        unusedMinigame0_BlockTime = 0x18;
        return 1;
    }
    unusedMinigame0_BlockTime = 0x10;
    unusedMinigame0_BlockTbl[x][z]->shakeFlags |= 1;
    return 0;
}

// One step of the blocks; returns 1 when all of them are there.
s32 unusedMinigame0_BlockMain(s16 isZBuf) {
    s32 pad[4];
    Block *block;
    s32 i;
    s32 j;

    switch (unusedMinigame0_BlockState) {
    case 0:
        unusedMinigame0_BufNo = (unusedMinigame0_BufNo + 1) % 3;
        if (unusedMinigame0_IsDropStart != 0) {
            Hu3DModelAttrChange(unusedMinigame0_DropModelLow, 4, 0);
            *(s32 *) &unusedMinigame0_DropSound = HuAudFXPlayPlayerChecked(0x1EB, 0);
            unusedMinigame0_IsDropStart = 0;
        }
        if ((unusedMinigame0_DropMain() << 0x10) != 0) {
            unusedMinigame0_BlockState = 1;
            Hu3DModelAttrChange(unusedMinigame0_DropModelLow, 4, 4);
            Hu3DModelAttrChange(unusedMinigame0_BlockModels[unusedMinigame0_BufNo].low, 4, 0);
            unusedMinigame0_BlockDraw(isZBuf);
            HuAudFXStop(unusedMinigame0_DropSound);
            HuAudFXPlayPlayerChecked(0x1F0, 2);
            unusedMinigame0_BlockTime = 0x10;
        }
        break;
    case 1:
        if ((unusedMinigame0_BlockTime > 0) || (isZBuf != unusedMinigame0_LastZBuf)) {
            unusedMinigame0_BufNo = (unusedMinigame0_BufNo + 1) % 3;
            if (unusedMinigame0_BlockTime >= 0x11) {
                for (j = 0; j < 6; j++) {
                    for (i = 0; i < 8; i++) {
                        block = &unusedMinigame0_Blocks[i + j * 8];
                        if (block->state != 2) {
                            if (block->state == 1) {
                                unusedMinigame0_BlockVanish(block);
                            } else if (block->moveZ > 0.0f || block->moveX > 0.0f) {
                                if (unusedMinigame0_BlockTime == 0x18) {
                                    if (block == ((BlockRow *) unusedMinigame0_BlockTbl + block->gridX)->cell[block->gridZ]) {
                                        ((BlockRow *) unusedMinigame0_BlockTbl + block->gridX)->cell[block->gridZ] = 0;
                                    }
                                    block->gridX -= block->moveX;
                                    block->gridZ += block->moveZ;
                                    ((BlockRow *) unusedMinigame0_BlockTbl + block->gridX)->cell[block->gridZ] = block;
                                    if (block->moveX != 0.0f) {
                                        block->shakeFlags |= 2;
                                    }
                                    if (block->moveZ != 0.0f) {
                                        block->shakeFlags |= 1;
                                    }
                                }
                                unusedMinigame0_BlockMove(block);
                            }
                        }
                    }
                }
            }
            unusedMinigame0_BlockShapeMain(unusedMinigame0_BlockTime);
            if (unusedMinigame0_BlockTime == 1) {
                unusedMinigame0_BlockTblClean();
            }
            unusedMinigame0_BlockDraw(isZBuf);
            unusedMinigame0_BlockTime--;
            Hu3DModelAttrChange(unusedMinigame0_BlockModels[(unusedMinigame0_BufNo + 2) % 3].low, 4, 4);
            Hu3DModelAttrChange(unusedMinigame0_BlockModels[(unusedMinigame0_BufNo + 1) % 3].low, 4, 4);
            Hu3DModelAttrChange(unusedMinigame0_BlockModels[unusedMinigame0_BufNo].low, 4, 0);
            unusedMinigame0_LastZBuf = isZBuf;
        }
        unusedMinigame0_EffectMain();
        break;
    }
    return unusedMinigame0_BlockState;
}

// Moves a block to its new place in eight steps.
void unusedMinigame0_BlockMove(Block *block) {
    block->x -= block->moveX * 5.0;
    block->z += block->moveZ * 5.0;
    block->moveTime++;
    if (block->moveTime >= 8) {
        block->moveX = block->moveZ = block->moveTime = 0.0f;
        HuAudFXPlayPlayerChecked(0x1EF, 2);
    }
}

// Removes a block and starts its effect.
void unusedMinigame0_BlockVanish(Block *block) {
    s32 i;

    if (block == unusedMinigame0_BlockTbl[block->gridX][block->gridZ]) {
        unusedMinigame0_BlockTbl[block->gridX][block->gridZ] = NULL;
    }
    block->state = 2;
    HuAudFXPlayPlayerChecked(0x1EE, 2);
    for (i = 0; i < 0x20; i++) {
        if (unusedMinigame0_Effects[i].isOn == 0) {
            break;
        }
    }
    if (i != 0x20) {
        unusedMinigame0_Effects[i].isOn = 1;
        unusedMinigame0_Effects[i].color = ((s32 *) block)[5];
        unusedMinigame0_Effects[i].time = 0;
        SprAttrReset(unusedMinigame0_EffectSprite, i, 0x8000);
        SprPos3DSet((s16) unusedMinigame0_EffectSprite, (s16) i, 0, block->x * 2.5, 100.0f, block->z * 2.5);
        HuSprAnmSet(unusedMinigame0_EffectSprite, i, 0, 0);
    }
}

// Takes the vanished blocks out of the table.
void unusedMinigame0_BlockTblClean(void) {
    s32 i;
    s32 j;
    Block *block;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            block = unusedMinigame0_BlockTbl[j][i];
            if (block != NULL) {
                if (block->state != 0) {
                    unusedMinigame0_BlockTbl[j][i] = NULL;
                }
                block->isChecked = 0;
            }
        }
    }
}

// Shakes the stretched shapes and changes the shade of the blocks.
void unusedMinigame0_BlockShapeMain(s32 time) {
    Block *block;
    s32 i;
    s32 j;

    if ((time == 24) | (time == 16)) {
        unusedMinigame0_ShakeAngle = 90;
        unusedMinigame0_ShakeSize = 8.0f;
        HuAudFXPlayPlayerChecked(0x1F0, 3);
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < unusedMinigame0_ShapeVtxNums[i]; j++) {
            if (unusedMinigame0_Shapes[i].base[j].v.ob[1] >= 0) {
                unusedMinigame0_Shapes[i].side[0][unusedMinigame0_BufNo][j].v.ob[0] = unusedMinigame0_Shapes[i].base[j].v.ob[0];
                unusedMinigame0_Shapes[i].side[0][unusedMinigame0_BufNo][j].v.ob[2] = unusedMinigame0_Shapes[i].base[j].v.ob[2] - sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].side[1][unusedMinigame0_BufNo][j].v.ob[0] = unusedMinigame0_Shapes[i].base[j].v.ob[0] + sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].side[1][unusedMinigame0_BufNo][j].v.ob[2] = unusedMinigame0_Shapes[i].base[j].v.ob[2];
                unusedMinigame0_Shapes[i].side[2][unusedMinigame0_BufNo][j].v.ob[0] = unusedMinigame0_Shapes[i].base[j].v.ob[0];
                unusedMinigame0_Shapes[i].side[2][unusedMinigame0_BufNo][j].v.ob[2] = unusedMinigame0_Shapes[i].base[j].v.ob[2] + sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].side[3][unusedMinigame0_BufNo][j].v.ob[0] = unusedMinigame0_Shapes[i].base[j].v.ob[0] - sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].side[3][unusedMinigame0_BufNo][j].v.ob[2] = unusedMinigame0_Shapes[i].base[j].v.ob[2];
                unusedMinigame0_Shapes[i].corner[0][unusedMinigame0_BufNo][j].v.ob[0] = unusedMinigame0_Shapes[i].base[j].v.ob[0] + sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].corner[0][unusedMinigame0_BufNo][j].v.ob[2] = unusedMinigame0_Shapes[i].base[j].v.ob[2] - sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].corner[1][unusedMinigame0_BufNo][j].v.ob[0] = unusedMinigame0_Shapes[i].base[j].v.ob[0] + sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].corner[1][unusedMinigame0_BufNo][j].v.ob[2] = unusedMinigame0_Shapes[i].base[j].v.ob[2] + sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].corner[2][unusedMinigame0_BufNo][j].v.ob[0] = unusedMinigame0_Shapes[i].base[j].v.ob[0] - sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].corner[2][unusedMinigame0_BufNo][j].v.ob[2] = unusedMinigame0_Shapes[i].base[j].v.ob[2] + sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].corner[3][unusedMinigame0_BufNo][j].v.ob[0] = unusedMinigame0_Shapes[i].base[j].v.ob[0] - sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
                unusedMinigame0_Shapes[i].corner[3][unusedMinigame0_BufNo][j].v.ob[2] = unusedMinigame0_Shapes[i].base[j].v.ob[2] - sindf(unusedMinigame0_ShakeAngle) * unusedMinigame0_ShakeSize;
            }
        }
    }
    if (time < 17 && unusedMinigame0_ShakeSize >= 0.0f) {
        unusedMinigame0_ShakeAngle = (unusedMinigame0_ShakeAngle + 90) % 360;
        unusedMinigame0_ShakeSize -= 0.5;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
            block = &unusedMinigame0_Blocks[i + j * 8];
            if (block->state != 2) {
                if (time == 16) {
                    unusedMinigame0_BlockJoin(block, 0);
                } else if (time == 1) {
                    block->shakeFlags = 0;
                }
                if (block->shape != 0 && block->shade > 0) {
                    block->shade -= 8;
                } else if (block->shape == 0 && block->shade < 112) {
                    block->shade += 8;
                }
            }
        }
    }
}

// Builds the display list of the blocks.
void unusedMinigame0_BlockDraw(s32 isZBuf) {
    Mtx m;
    Gfx *gfx;
    Mtx *mtx;
    s32 i;
    Block *block;

    gfx = (Gfx *) unusedMinigame0_BlockDls[unusedMinigame0_BufNo];
    mtx = (Mtx *) &unusedMinigame0_BlockMtxs[unusedMinigame0_BufNo];
    gDPPipeSync(gfx++);
    if ((s16) isZBuf == 0) {
        gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_NOOP2);
    } else {
        gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    }
    gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    for (i = 0; i < 48; i++) {
        block = &unusedMinigame0_Blocks[i];
        if (block->state == 0) {
            switch (*(s32 *) &block->color) {
                case 0:
                    gDPSetPrimColor(gfx++, 0, 0, 255 - block->shade, 0, 0, block->shade * 0.5 + 112.0);
                    break;
                case 1:
                    gDPSetPrimColor(gfx++, 0, 0, 0, 56.0 - block->shade * 0.5, 255 - block->shade, block->shade * 0.5 + 112.0);
                    break;
                case 2:
                    gDPSetPrimColor(gfx++, 0, 0, 0, 255 - block->shade, 0, block->shade * 0.5 + 112.0);
                    break;
                case 3:
                    gDPSetPrimColor(gfx++, 0, 0, 255 - block->shade, 255 - block->shade, 0, block->shade * 0.5 + 112.0);
                    break;
                case 4:
                    gDPSetPrimColor(gfx++, 0, 0, 255 - block->shade, 128.0 - block->shade * 0.5, 0, block->shade * 0.5 + 112.0);
                    break;
            }
            switch (block->shakeFlags) {
                case 0:
                    gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_Shapes[block->shape].base));
                    break;
                case 1:
                    gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_Shapes[block->shape].side[block->turn][unusedMinigame0_BufNo]));
                    break;
                case 2:
                    gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_Shapes[block->shape].side[(block->turn + 1) & 3][unusedMinigame0_BufNo]));
                    break;
                case 3:
                    gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_Shapes[block->shape].corner[block->turn][unusedMinigame0_BufNo]));
                    break;
            }
            guMtxIdent(mtx);
            guRotate(&m, block->turn * 90, 0.0f, 1.0f, 0.0f);
            guMtxCatL(mtx, &m, mtx);
            guTranslate(&m, block->x, 20.0f, block->z);
            guMtxCatL(mtx, &m, mtx);
            gSPMatrix(gfx++, osVirtualToPhysical(mtx++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
            gSPDisplayList(gfx++, unusedMinigame0_ShapeDls[block->shape]);
            gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
        }
    }
    gSPEndDisplayList(gfx++);
}

// Colors the effects of the vanished blocks and ends them.
void unusedMinigame0_EffectMain(void) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (unusedMinigame0_Effects[i].isOn == 1) {
            unusedMinigame0_Effects[i].time++;
            if (unusedMinigame0_Effects[i].time == 1) {
                switch (unusedMinigame0_Effects[i].color) {
                case 0:
                    HuSprColorAlphaSet(unusedMinigame0_EffectSprite, (s16) i, 0xFF, 0x40, 0x40, 0xE4);
                    break;
                case 1:
                    HuSprColorAlphaSet(unusedMinigame0_EffectSprite, (s16) i, 0x40, 0x40, 0xFF, 0xE4);
                    break;
                case 2:
                    HuSprColorAlphaSet(unusedMinigame0_EffectSprite, (s16) i, 0x40, 0xFF, 0x40, 0xE4);
                    break;
                case 3:
                    HuSprColorAlphaSet(unusedMinigame0_EffectSprite, (s16) i, 0xFF, 0xFF, 0x40, 0xE4);
                    break;
                case 4:
                    HuSprColorAlphaSet(unusedMinigame0_EffectSprite, (s16) i, 0xFF, 0xA0, 0x40, 0xE4);
                    break;
                }
            } else if (unusedMinigame0_Effects[i].time > 0x10) {
                SprAttrSet(unusedMinigame0_EffectSprite, i, 0x8000);
                HuSprAnmSet(unusedMinigame0_EffectSprite, i, 0, 0);
                unusedMinigame0_Effects[i].isOn = 0;
                unusedMinigame0_Effects[i].time = 0;
            }
        }
    }
}

// Creates the drops that turn into the blocks; they start at the walls near the corners.
void unusedMinigame0_DropInit(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 far;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            unusedMinigame0_WobbleVtxs[i][j] = HuMemDirectMalloc(0x110);
            D_8010B0A0_UnusedMinigame0[i][j] = 0;
            unusedMinigame0_SpreadVtxs[i][j] = HuMemDirectMalloc(0x110);
            unusedMinigame0_SpareVtxs[i][j] = HuMemDirectMalloc(0x110);
        }
        for (k = 0; k < 17; k++) {
            for (j = 0; j < 3; j++) {
                unusedMinigame0_WobbleVtxs[i][j][k] = unusedMinigame0_DropShape[k];
                unusedMinigame0_SpreadVtxs[i][j][k] = unusedMinigame0_DropShape[k];
                unusedMinigame0_SpareVtxs[i][j][k] = unusedMinigame0_DropShape[k];
            }
            unusedMinigame0_WobbleAngles[i][k] = 0;
            unusedMinigame0_WobbleSpeeds[i][k] = unusedMinigame0_RandMod(0x20) + 0x10;
        }
    }
    for (i = 0; i < 48; i++) {
        unusedMinigame0_Blocks[i].drop = (DropView *) &unusedMinigame0_Drops[i];
        unusedMinigame0_Drops[i].no = i;
        unusedMinigame0_Drops[i].kind = rand8() & 3;
        unusedMinigame0_Drops[i].state = 0;
        unusedMinigame0_Drops[i].time = 0;
        far = 0;
        switch (i & 7) {
            case 0:
                far = 1;
            case 4:
                if (far) {
                    unusedMinigame0_Drops[i].x = -170.0f;
                    unusedMinigame0_Drops[i].z = 100.0f;
                } else {
                    unusedMinigame0_Drops[i].x = -140.0f;
                    unusedMinigame0_Drops[i].z = 130.0f;
                }
                unusedMinigame0_Drops[i].y = 100.0f;
                unusedMinigame0_Drops[i].startX = -140.0f;
                unusedMinigame0_Drops[i].startZ = 100.0f;
                break;
            case 1:
                far = 1;
            case 5:
                if (far) {
                    unusedMinigame0_Drops[i].x = 170.0f;
                    unusedMinigame0_Drops[i].z = 100.0f;
                } else {
                    unusedMinigame0_Drops[i].x = 140.0f;
                    unusedMinigame0_Drops[i].z = 130.0f;
                }
                unusedMinigame0_Drops[i].y = 100.0f;
                unusedMinigame0_Drops[i].startX = 140.0f;
                unusedMinigame0_Drops[i].startZ = 100.0f;
                break;
            case 2:
                far = 1;
            case 6:
                if (far) {
                    unusedMinigame0_Drops[i].x = -170.0f;
                    unusedMinigame0_Drops[i].z = -100.0f;
                } else {
                    unusedMinigame0_Drops[i].x = -140.0f;
                    unusedMinigame0_Drops[i].z = -130.0f;
                }
                unusedMinigame0_Drops[i].y = 100.0f;
                unusedMinigame0_Drops[i].startX = -140.0f;
                unusedMinigame0_Drops[i].startZ = -100.0f;
                break;
            case 3:
                far = 1;
            case 7:
                if (far) {
                    unusedMinigame0_Drops[i].x = 170.0f;
                    unusedMinigame0_Drops[i].z = -100.0f;
                } else {
                    unusedMinigame0_Drops[i].x = 140.0f;
                    unusedMinigame0_Drops[i].z = -130.0f;
                }
                unusedMinigame0_Drops[i].y = 100.0f;
                unusedMinigame0_Drops[i].startX = 140.0f;
                unusedMinigame0_Drops[i].startZ = -100.0f;
                break;
        }
        unusedMinigame0_Drops[i].velX = unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX;
        unusedMinigame0_Drops[i].velZ = unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ;
        unusedMinigame0_Drops[i].goalAngle = atan2df(unusedMinigame0_Drops[i].velX, unusedMinigame0_Drops[i].velZ) + 90.0f;
    }
    for (i = 0; i < 8; i++) {
        unusedMinigame0_Drops[i].state = 1;
    }
    (unusedMinigame0_DropDls)[0] = HuMemDirectMalloc(0x1800);
    (unusedMinigame0_DropDls)[1] = HuMemDirectMalloc(0x1800);
    (unusedMinigame0_DropDls)[2] = HuMemDirectMalloc(0x1800);
    unusedMinigame0_DropModel = Hu3DDisplayListModelCreate(0x19, (s32) unusedMinigame0_DropDls[0], 4);
    unusedMinigame0_DropDraw();
    Hu3DModelScaleSet(unusedMinigame0_DropModelLow, 2.5f, 2.5f, 2.5f);
}

// Builds the display list of the drops.
void unusedMinigame0_DropDraw(void) {
    Mtx m;
    Gfx *gfx;
    Mtx *mtx;
    s32 i;
    s32 j;
    s32 n;
    f32 scale;

    n = 0;
    *HmfModelData[unusedMinigame0_DropModel].hmf->dispList = (Gfx *) unusedMinigame0_DropDls[unusedMinigame0_BufNo];
    gfx = (Gfx *) unusedMinigame0_DropDls[unusedMinigame0_BufNo];
    mtx = (Mtx *) &unusedMinigame0_DropMtxs[unusedMinigame0_BufNo];
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    for (i = 0; i < 48; i++) {
        switch (*(s32 *) &unusedMinigame0_Blocks[i].color) {
            case 0:
                gDPSetPrimColor(gfx++, 0, 0, 255, 0, 0, 112);
                break;
            case 1:
                gDPSetPrimColor(gfx++, 0, 0, 0, 0, 255, 112);
                break;
            case 2:
                gDPSetPrimColor(gfx++, 0, 0, 0, 255, 0, 112);
                break;
            case 3:
                gDPSetPrimColor(gfx++, 0, 0, 255, 255, 0, 112);
                break;
            case 4:
                gDPSetPrimColor(gfx++, 0, 0, 255, 128, 0, 112);
                break;
        }
        switch (unusedMinigame0_Drops[i].state) {
            case 0:
                continue;
            case 1:
                gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_WobbleVtxs[unusedMinigame0_Drops[i].kind][unusedMinigame0_BufNo]));
                guMtxIdent(mtx);
                if ((i & 7) < 4) {
                    guScale(&m, 2.0f * sindf(unusedMinigame0_Drops[i].time * 180 * 0.25 * 0.5) + 1.0f, 1.0f, 1.0 - sindf(unusedMinigame0_Drops[i].time * 180 * 0.25 * 0.5) * 0.75);
                    guMtxCatL(mtx, &m, mtx);
                    guRotate(&m, 90.0f, 0.0f, 0.0f, 1.0f);
                } else {
                    guScale(&m, 1.0 - sindf(unusedMinigame0_Drops[i].time * 180 * 0.25 * 0.5) * 0.75, 1.0f, 2.0f * sindf(unusedMinigame0_Drops[i].time * 180 * 0.25 * 0.5) + 1.0f);
                    guMtxCatL(mtx, &m, mtx);
                    guRotate(&m, 90.0f, 1.0f, 0.0f, 0.0f);
                }
                guMtxCatL(mtx, &m, mtx);
                guTranslate(&m, unusedMinigame0_Drops[i].x, unusedMinigame0_Drops[i].y, unusedMinigame0_Drops[i].z);
                guMtxCatL(mtx, &m, mtx);
                gSPMatrix(gfx++, osVirtualToPhysical(mtx++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(gfx++, &unusedMinigame0_DropShape[17]);
                break;
            case 2:
                gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_WobbleVtxs[unusedMinigame0_Drops[i].kind][unusedMinigame0_BufNo]));
                guMtxIdent(mtx);
                guRotate(&m, (unusedMinigame0_Drops[i].goalAngle + 90.0f) * sindf(unusedMinigame0_Drops[i].time * 90 * 0.25 * 0.5), 0.0f, 1.0f, 0.0f);
                guMtxCatL(mtx, &m, mtx);
                if ((i & 7) < 4) {
                    guRotate(&m, 90.0 - unusedMinigame0_Drops[i].time * 90 * 0.25 * 0.5, 0.0f, 0.0f, 1.0f);
                } else {
                    guRotate(&m, 90.0 - unusedMinigame0_Drops[i].time * 90 * 0.25 * 0.5, 1.0f, 0.0f, 0.0f);
                }
                guMtxCatL(mtx, &m, mtx);
                guTranslate(&m, unusedMinigame0_Drops[i].x, unusedMinigame0_Drops[i].y, unusedMinigame0_Drops[i].z);
                guMtxCatL(mtx, &m, mtx);
                gSPMatrix(gfx++, osVirtualToPhysical(mtx++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(gfx++, &unusedMinigame0_DropShape[17]);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_WobbleVtxs[unusedMinigame0_Drops[i].kind][unusedMinigame0_BufNo]));
                scale = (unusedMinigame0_Drops[i].speed - 1.0f) * 0.125;
                if (scale < 0.2) {
                    scale = 0.2f;
                }
                guMtxIdent(mtx);
                guScale(&m, (sindf((unusedMinigame0_Drops[i].time & 0xF) * 360 * 0.0625 - 90.0) + 1.0f) * scale + 1.0f, 1.0f, 1.0 - (sindf((unusedMinigame0_Drops[i].time & 0xF) * 360 * 0.0625 - 90.0) + 1.0f) * 0.25);
                guMtxCatL(mtx, &m, mtx);
                guRotate(&m, unusedMinigame0_Drops[i].angle + 90.0f, 0.0f, 1.0f, 0.0f);
                guMtxCatL(mtx, &m, mtx);
                guTranslate(&m, unusedMinigame0_Drops[i].x, 1.0f, unusedMinigame0_Drops[i].z);
                guMtxCatL(mtx, &m, mtx);
                gSPMatrix(gfx++, osVirtualToPhysical(mtx++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(gfx++, &unusedMinigame0_DropShape[17]);
                break;
            case 7:
                for (j = 0; j < 16; j++) {
                    unusedMinigame0_SpreadVtxs[n][unusedMinigame0_BufNo][j].x = unusedMinigame0_DropShape[j].x * unusedMinigame0_Drops[i].time * 0.25 + unusedMinigame0_WobbleVtxs[unusedMinigame0_Drops[i].kind][unusedMinigame0_BufNo][j].x * (4 - unusedMinigame0_Drops[i].time) * 0.25;
                    unusedMinigame0_SpreadVtxs[n][unusedMinigame0_BufNo][j].z = unusedMinigame0_DropShape[j].z * unusedMinigame0_Drops[i].time * 0.25 + unusedMinigame0_WobbleVtxs[unusedMinigame0_Drops[i].kind][unusedMinigame0_BufNo][j].z * (4 - unusedMinigame0_Drops[i].time) * 0.25;
                }
                gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_SpreadVtxs[n][unusedMinigame0_BufNo]));
                n = (n + 1) & 7;
                guMtxIdent(mtx);
                guTranslate(&m, unusedMinigame0_Drops[i].x, 2.0f, unusedMinigame0_Drops[i].z);
                guMtxCatL(mtx, &m, mtx);
                gSPMatrix(gfx++, osVirtualToPhysical(mtx++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(gfx++, &unusedMinigame0_DropShape[17]);
                break;
            case 8:
                gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_ShapeVtx0));
                guMtxIdent(mtx);
                guScale(&m, 1.0f, unusedMinigame0_Drops[i].time * 0.125, 1.0f);
                guMtxCatL(mtx, &m, mtx);
                guTranslate(&m, unusedMinigame0_Drops[i].x, unusedMinigame0_Drops[i].time * 20 * 0.125, unusedMinigame0_Drops[i].z);
                guMtxCatL(mtx, &m, mtx);
                gSPMatrix(gfx++, osVirtualToPhysical(mtx++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(gfx++, unusedMinigame0_ShapeDl0);
                break;
            case 9:
                gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_Shapes[0].side[0][unusedMinigame0_BufNo]));
                guMtxIdent(mtx);
                guTranslate(&m, unusedMinigame0_Drops[i].x, 20.0f, unusedMinigame0_Drops[i].z);
                guMtxCatL(mtx, &m, mtx);
                gSPMatrix(gfx++, osVirtualToPhysical(mtx++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(gfx++, unusedMinigame0_ShapeDl0);
                break;
            case 10:
                gSPSegment(gfx++, 0x0F, osVirtualToPhysical(unusedMinigame0_ShapeVtx0));
                guMtxIdent(mtx);
                guTranslate(&m, unusedMinigame0_Drops[i].x, 20.0f, unusedMinigame0_Drops[i].z);
                guMtxCatL(mtx, &m, mtx);
                gSPMatrix(gfx++, osVirtualToPhysical(mtx++), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(gfx++, unusedMinigame0_ShapeDl0);
                break;
        }
        gSPPopMatrix(gfx++, G_MTX_MODELVIEW);
    }
    gSPEndDisplayList(gfx++);
}

// One step of the drops: they come down a wall, wander, go to their place and grow into a block. Returns 1 at the end.
s32 unusedMinigame0_DropMain(void) {
    s32 i;
    s32 j;
    s32 angle;
    f32 d;
    f32 dist;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            unusedMinigame0_WobbleVtxs[i][unusedMinigame0_BufNo][j].x = unusedMinigame0_DropShape[j].x + unusedMinigame0_DropShape[j].x * (sindf(unusedMinigame0_WobbleAngles[i][j]) + 1.0f) * 0.225;
            unusedMinigame0_WobbleVtxs[i][unusedMinigame0_BufNo][j].z = unusedMinigame0_DropShape[j].z + (unusedMinigame0_DropShape + j)->z * (-sindf(unusedMinigame0_WobbleAngles[i][j]) - 1.0f) * -0.225;
            unusedMinigame0_WobbleVtxs[i][unusedMinigame0_BufNo][j].x *= 0.85;
            unusedMinigame0_WobbleVtxs[i][unusedMinigame0_BufNo][j].z *= 0.85;
            angle = (unusedMinigame0_WobbleAngles[i][j] + unusedMinigame0_WobbleSpeeds[i][j]) % 360;
            if ((s32) fabs(angle - unusedMinigame0_WobbleAngles[i][(j + 15) & 15]) < 270) {
                unusedMinigame0_WobbleAngles[i][j] = angle;
            }
        }
    }
    for (i = 0; i < 48; i++) {
        switch (unusedMinigame0_Drops[i].state) {
            case 0:
                continue;
            case 1:
                if (unusedMinigame0_Drops[i].time < 8) {
                    unusedMinigame0_Drops[i].y = 100.0f - sindf(unusedMinigame0_Drops[i].time * 90 * 0.25 * 0.5) * 90.0f;
                } else if (unusedMinigame0_Drops[i].time > 8) {
                    unusedMinigame0_Drops[i].state = 2;
                    if (i + 8 < 48) {
                        unusedMinigame0_Drops[i + 8].state = 1;
                    }
                    unusedMinigame0_Drops[i].time = 0;
                }
                break;
            case 2:
                if ((i & 7) < 4) {
                    if (i & 1) {
                        unusedMinigame0_Drops[i].x = unusedMinigame0_Drops[i].time * unusedMinigame0_Drops[i].startX * 0.25 * 0.5 + (8 - unusedMinigame0_Drops[i].time) * 170 * 0.25 * 0.5;
                    } else {
                        unusedMinigame0_Drops[i].x = unusedMinigame0_Drops[i].time * unusedMinigame0_Drops[i].startX * 0.25 * 0.5 + (8 - unusedMinigame0_Drops[i].time) * -170 * 0.25 * 0.5;
                    }
                } else {
                    if ((i & 3) < 2) {
                        unusedMinigame0_Drops[i].z = unusedMinigame0_Drops[i].time * unusedMinigame0_Drops[i].startZ * 0.25 * 0.5 + (8 - unusedMinigame0_Drops[i].time) * 130 * 0.25 * 0.5;
                    } else {
                        unusedMinigame0_Drops[i].z = unusedMinigame0_Drops[i].time * unusedMinigame0_Drops[i].startZ * 0.25 * 0.5 + (8 - unusedMinigame0_Drops[i].time) * -130 * 0.25 * 0.5;
                    }
                }
                unusedMinigame0_Drops[i].y = unusedMinigame0_Drops[i].time * 0.25 * 0.5 + (8 - unusedMinigame0_Drops[i].time) * 10 * 0.25 * 0.5;
                if (unusedMinigame0_Drops[i].time > 8) {
                    unusedMinigame0_Drops[i].state = 3;
                    unusedMinigame0_Drops[i].wait = (rand8() & 0xF) + 4;
                    unusedMinigame0_Drops[i].time = 0;
                    unusedMinigame0_Drops[i].speed = 0.0f;
                    switch (i & 3) {
                        case 0:
                            unusedMinigame0_Drops[i].velX = rand8() & 0x1F;
                            unusedMinigame0_Drops[i].velZ = -(rand8() % 24);
                            break;
                        case 1:
                            unusedMinigame0_Drops[i].velX = -(f32) (rand8() & 0x1F);
                            unusedMinigame0_Drops[i].velZ = -(rand8() % 24);
                            break;
                        case 2:
                            unusedMinigame0_Drops[i].velX = rand8() & 0x1F;
                            unusedMinigame0_Drops[i].velZ = rand8() % 24;
                            break;
                        case 3:
                            unusedMinigame0_Drops[i].velX = -(f32) (rand8() & 0x1F);
                            unusedMinigame0_Drops[i].velZ = rand8() % 24;
                            break;
                    }
                    unusedMinigame0_Drops[i].turnSpeed = ((rand8() & 7) + 1) * 0.5;
                    if (rand8() & 1) {
                        unusedMinigame0_Drops[i].turnSpeed = -unusedMinigame0_Drops[i].turnSpeed;
                    }
                    unusedMinigame0_Drops[i].goalAngle = unusedMinigame0_Drops[i].angle = atan2df(unusedMinigame0_Drops[i].velX, unusedMinigame0_Drops[i].velZ);
                    unusedMinigame0_Drops[i].velX *= 0.1;
                    unusedMinigame0_Drops[i].velZ *= 0.1;
                    unusedMinigame0_Drops[i].speed = kmc_sqrtf(unusedMinigame0_Drops[i].velX * unusedMinigame0_Drops[i].velX + unusedMinigame0_Drops[i].velZ * unusedMinigame0_Drops[i].velZ);
                }
                break;
            case 3:
                if (unusedMinigame0_Drops[i].time > unusedMinigame0_Drops[i].wait) {
                    unusedMinigame0_Drops[i].startX = unusedMinigame0_Drops[i].x;
                    unusedMinigame0_Drops[i].startZ = unusedMinigame0_Drops[i].z;
                    d = unusedMinigame0_Drops[i].goalAngle - unusedMinigame0_Drops[i].angle;
                    dist = kmc_sqrtf((unusedMinigame0_Blocks[unusedMinigame0_Drops[i].no].x - unusedMinigame0_Drops[i].startX) * (unusedMinigame0_Blocks[unusedMinigame0_Drops[i].no].x - unusedMinigame0_Drops[i].startX) + (unusedMinigame0_Blocks[unusedMinigame0_Drops[i].no].z - unusedMinigame0_Drops[i].startZ) * (unusedMinigame0_Blocks[unusedMinigame0_Drops[i].no].z - unusedMinigame0_Drops[i].startZ));
                    unusedMinigame0_Drops[i].goalAngle = atan2df(unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX, unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ);
                    if (dist > 45.0f) {
                        unusedMinigame0_Drops[i].speed = 450.0 / dist;
                        unusedMinigame0_Drops[i].state = 4;
                        if ((d <= 180.0f && d > 0.0f) || d < -180.0f) {
                            unusedMinigame0_Drops[i].turnSpeed = 4.0f;
                        } else if ((d > 180.0f || d >= -180.0f) && d <= 0.0f) {
                            unusedMinigame0_Drops[i].turnSpeed = -4.0f;
                        }
                        unusedMinigame0_Drops[i].velZ = cosdf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                        unusedMinigame0_Drops[i].velX = sindf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                    } else if (dist > 5.0f) {
                        unusedMinigame0_Drops[i].state = 5;
                        if ((d <= 180.0f && d > 0.0f) || d < -180.0f) {
                            unusedMinigame0_Drops[i].turnSpeed = 8.0f;
                        } else if (d > 180.0f || (d >= -180.0f && d <= 0.0f)) {
                            unusedMinigame0_Drops[i].turnSpeed = -8.0f;
                        }
                        unusedMinigame0_Drops[i].speed = kmc_sqrtf(unusedMinigame0_Drops[i].velX * unusedMinigame0_Drops[i].velX + unusedMinigame0_Drops[i].velZ * unusedMinigame0_Drops[i].velZ) * 0.8;
                        unusedMinigame0_Drops[i].velZ = cosdf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                        unusedMinigame0_Drops[i].velX = sindf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                    } else {
                        unusedMinigame0_Drops[i].state = 7;
                        unusedMinigame0_Drops[i].x = unusedMinigame0_Blocks[i].x;
                        unusedMinigame0_Drops[i].z = unusedMinigame0_Blocks[i].z;
                        unusedMinigame0_Drops[i].velX = 0.0f;
                        unusedMinigame0_Drops[i].velZ = 0.0f;
                        unusedMinigame0_Drops[i].time = 0;
                        break;
                    }
                    unusedMinigame0_Drops[i].time = 0;
                } else {
                    if ((unusedMinigame0_Drops[i].time & 3) == 0) {
                        unusedMinigame0_Drops[i].turnSpeed = ((rand8() & 7) + 1) * 0.5;
                        if (rand8() & 1) {
                            unusedMinigame0_Drops[i].turnSpeed = -unusedMinigame0_Drops[i].turnSpeed;
                        }
                    }
                }
                unusedMinigame0_Drops[i].angle += unusedMinigame0_Drops[i].turnSpeed;
                unusedMinigame0_Drops[i].velZ = cosdf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                unusedMinigame0_Drops[i].velX = sindf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                if (unusedMinigame0_Drops[i].x + unusedMinigame0_Drops[i].velX > -140.0f && unusedMinigame0_Drops[i].x + unusedMinigame0_Drops[i].velX < 140.0f) {
                    unusedMinigame0_Drops[i].x += unusedMinigame0_Drops[i].velX;
                }
                if (unusedMinigame0_Drops[i].z + unusedMinigame0_Drops[i].velZ > -100.0f && unusedMinigame0_Drops[i].z + unusedMinigame0_Drops[i].velZ < 100.0f) {
                    unusedMinigame0_Drops[i].z += unusedMinigame0_Drops[i].velZ;
                }
                break;
            case 4:
                unusedMinigame0_Drops[i].startX = unusedMinigame0_Drops[i].x;
                unusedMinigame0_Drops[i].startZ = unusedMinigame0_Drops[i].z;
                unusedMinigame0_Drops[i].goalAngle = (s32) (atan2df(unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX, unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ) + 360.0f) % 360;
                d = unusedMinigame0_Drops[i].goalAngle - unusedMinigame0_Drops[i].angle;
                dist = kmc_sqrtf((unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX) * (unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX) + (unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ) * (unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ));
                if (dist > 45.0f) {
                    unusedMinigame0_Drops[i].speed = 450.0 / dist;
                    if ((d <= 180.0f && d > 0.0f) || d < -180.0f) {
                        unusedMinigame0_Drops[i].turnSpeed = unusedMinigame0_Drops[i].speed * unusedMinigame0_Drops[i].speed * 0.03125 + 4.5;
                    } else if (d > 180.0f || (d >= -180.0f && d <= 0.0f)) {
                        unusedMinigame0_Drops[i].turnSpeed = -4.5 - unusedMinigame0_Drops[i].speed * unusedMinigame0_Drops[i].speed * 0.03125;
                    }
                    if (unusedMinigame0_Drops[i].time > 15) {
                        unusedMinigame0_Drops[i].state = 6;
                    }
                } else if (dist > 5.0f) {
                    unusedMinigame0_Drops[i].state = 5;
                    if ((d <= 180.0f && d > 0.0f) || d < -180.0f) {
                        unusedMinigame0_Drops[i].turnSpeed = 9.0f;
                    } else if (d > 180.0f || (d >= -180.0f && d <= 0.0f)) {
                        unusedMinigame0_Drops[i].turnSpeed = -9.0f;
                    }
                    unusedMinigame0_Drops[i].speed = kmc_sqrtf(unusedMinigame0_Drops[i].velX * unusedMinigame0_Drops[i].velX + unusedMinigame0_Drops[i].velZ * unusedMinigame0_Drops[i].velZ) * 0.8;
                } else {
                    unusedMinigame0_Drops[i].state = 7;
                    unusedMinigame0_Drops[i].x = unusedMinigame0_Blocks[i].x;
                    unusedMinigame0_Drops[i].z = unusedMinigame0_Blocks[i].z;
                    unusedMinigame0_Drops[i].velX = 0.0f;
                    unusedMinigame0_Drops[i].velZ = 0.0f;
                    unusedMinigame0_Drops[i].time = 0;
                    break;
                }
                unusedMinigame0_Drops[i].angle = (s32) (unusedMinigame0_Drops[i].angle + unusedMinigame0_Drops[i].turnSpeed + 360.0f) % 360;
                unusedMinigame0_Drops[i].velZ = cosdf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                unusedMinigame0_Drops[i].velX = sindf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                if (unusedMinigame0_Drops[i].x + unusedMinigame0_Drops[i].velX > -140.0f && unusedMinigame0_Drops[i].x + unusedMinigame0_Drops[i].velX < 140.0f) {
                    unusedMinigame0_Drops[i].x += unusedMinigame0_Drops[i].velX;
                }
                if (unusedMinigame0_Drops[i].z + unusedMinigame0_Drops[i].velZ > -100.0f && unusedMinigame0_Drops[i].z + unusedMinigame0_Drops[i].velZ < 100.0f) {
                    unusedMinigame0_Drops[i].z += unusedMinigame0_Drops[i].velZ;
                }
                break;
            case 5:
                unusedMinigame0_Drops[i].startX = unusedMinigame0_Drops[i].x;
                unusedMinigame0_Drops[i].startZ = unusedMinigame0_Drops[i].z;
                unusedMinigame0_Drops[i].goalAngle = (s32) (atan2df(unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX, unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ) + 360.0f) % 360;
                d = unusedMinigame0_Drops[i].goalAngle - unusedMinigame0_Drops[i].angle;
                dist = kmc_sqrtf((unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX) * (unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX) + (unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ) * (unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ));
                if ((d <= 180.0f && d > 0.0f) || d < -180.0f) {
                    unusedMinigame0_Drops[i].turnSpeed = 9.0f;
                } else if (d > 180.0f || (d >= -180.0f && d <= 0.0f)) {
                    unusedMinigame0_Drops[i].turnSpeed = -9.0f;
                }
                if (dist <= 5.0f) {
                    unusedMinigame0_Drops[i].state = 7;
                    unusedMinigame0_Drops[i].x = unusedMinigame0_Blocks[i].x;
                    unusedMinigame0_Drops[i].z = unusedMinigame0_Blocks[i].z;
                    unusedMinigame0_Drops[i].velX = 0.0f;
                    unusedMinigame0_Drops[i].velZ = 0.0f;
                    unusedMinigame0_Drops[i].time = 0;
                } else {
                    if (unusedMinigame0_Drops[i].time > 31) {
                        unusedMinigame0_Drops[i].state = 6;
                    }
                    if (unusedMinigame0_Drops[i].speed > 0.5) {
                        unusedMinigame0_Drops[i].speed *= 0.9;
                    }
                    unusedMinigame0_Drops[i].angle = (s32) (unusedMinigame0_Drops[i].angle + unusedMinigame0_Drops[i].turnSpeed + 360.0f) % 360;
                    unusedMinigame0_Drops[i].velZ = cosdf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                    unusedMinigame0_Drops[i].velX = sindf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                    unusedMinigame0_Drops[i].x += unusedMinigame0_Drops[i].velX;
                    unusedMinigame0_Drops[i].z += unusedMinigame0_Drops[i].velZ;
                }
                break;
            case 6:
                unusedMinigame0_Drops[i].startX = unusedMinigame0_Drops[i].x;
                unusedMinigame0_Drops[i].startZ = unusedMinigame0_Drops[i].z;
                unusedMinigame0_Drops[i].goalAngle = atan2df(unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX, unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ);
                unusedMinigame0_Drops[i].angle = (s32) (unusedMinigame0_Drops[i].goalAngle + 360.0f) % 360;
                dist = kmc_sqrtf((unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX) * (unusedMinigame0_Blocks[i].x - unusedMinigame0_Drops[i].startX) + (unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ) * (unusedMinigame0_Blocks[i].z - unusedMinigame0_Drops[i].startZ));
                if (dist <= 5.0f) {
                    unusedMinigame0_Drops[i].state = 7;
                    unusedMinigame0_Drops[i].x = unusedMinigame0_Blocks[i].x;
                    unusedMinigame0_Drops[i].z = unusedMinigame0_Blocks[i].z;
                    unusedMinigame0_Drops[i].velX = 0.0f;
                    unusedMinigame0_Drops[i].velZ = 0.0f;
                    unusedMinigame0_Drops[i].time = 0;
                } else {
                    if (dist > 36.0f) {
                        unusedMinigame0_Drops[i].speed = 540.0 / dist;
                    } else if (unusedMinigame0_Drops[i].speed > 1.0) {
                        unusedMinigame0_Drops[i].speed *= 0.9;
                    }
                    unusedMinigame0_Drops[i].velZ = cosdf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                    unusedMinigame0_Drops[i].velX = sindf(unusedMinigame0_Drops[i].angle) * unusedMinigame0_Drops[i].speed;
                    unusedMinigame0_Drops[i].x += unusedMinigame0_Drops[i].velX;
                    unusedMinigame0_Drops[i].z += unusedMinigame0_Drops[i].velZ;
                }
                break;
            case 7:
                if (unusedMinigame0_Drops[i].time > 4) {
                    unusedMinigame0_Drops[i].state = 8;
                    unusedMinigame0_Drops[i].time = 0;
                }
                break;
            case 8:
                if (unusedMinigame0_Drops[i].time > 7) {
                    unusedMinigame0_Drops[i].state = 10;
                    unusedMinigame0_PushAngle = 90;
                    unusedMinigame0_PushSize = 1.6f;
                    if (HuSndSeStateGet(unusedMinigame0_LandSound) == 0 || unusedMinigame0_LandSound == -1) {
                        unusedMinigame0_LandSound = HuAudFXPlayPlayerChecked(0x1F1, 3);
                    }
                    unusedMinigame0_LandSound ^= 1;
                    unusedMinigame0_ReadyNum++;
                }
                break;
            case 9:
                if (unusedMinigame0_Drops[i].time > 15) {
                    unusedMinigame0_Drops[i].state = 10;
                    unusedMinigame0_Drops[i].time = 0;
                }
                break;
            case 10:
                if (unusedMinigame0_ReadyNum == 48) {
                    return 1;
                }
                break;
        }
        if (unusedMinigame0_Drops[i].state != 10) {
            unusedMinigame0_Drops[i].time++;
        }
    }
    for (j = 0; j < 24; j++) {
        if (unusedMinigame0_Shapes[0].base[j].v.ob[1] >= 0) {
            unusedMinigame0_Shapes[0].side[0][unusedMinigame0_BufNo][j].v.ob[0] = unusedMinigame0_Shapes[0].base[j].v.ob[0];
            unusedMinigame0_Shapes[0].side[0][unusedMinigame0_BufNo][j].v.ob[2] = unusedMinigame0_Shapes[0].base[j].v.ob[2] - sindf(unusedMinigame0_PushAngle) * unusedMinigame0_PushSize;
        }
    }
    unusedMinigame0_DropDraw();
    unusedMinigame0_PushAngle = (unusedMinigame0_PushAngle + 90) % 360;
    unusedMinigame0_PushSize -= 0.1;
    if (unusedMinigame0_PushSize < 0.0f) {
        unusedMinigame0_PushSize = 1.6f;
    }
    return 0;
}

// Random number from 0 to max - 1, from a seed of this game.
s32 unusedMinigame0_RandMod(s32 max) {
    unusedMinigame0_RandSeed = (unusedMinigame0_RandSeed * 0x41C64E6D) + 0x3039;
    return ((((u32) unusedMinigame0_RandSeed >> 0x10) + ((u32) (unusedMinigame0_RandSeed << 0x10) >> 0x1F)) % max);
}

// Writes the colors of the blocks into a map; 0 is an empty place.
void unusedMinigame0_MapGet(MapColumn *map) {
    s32 i;
    s32 j;
    u8 *block;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
            block = (u8 *) unusedMinigame0_BlockTbl[i][j];
            if (block == NULL) {
                ((u8 (*)[6]) map)[i][j] = 0;
            } else {
                ((u8 (*)[6]) map)[i][j] = block[0x17] + 1;
            }
        }
    }
}

// Removes the blocks from a map that vanish when one is hit; returns how many are left.
s32 unusedMinigame0_MapHit(u8 (*map)[6], s32 hitX, s32 hitZ) {
    MapCell *cell;
    MapCell *other;
    MapCell *q;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u32 x;
    u32 y;

    for (j = 0; j < 6; j++) {
        for (i = 0; i < 8; i++) {
            cell = &unusedMinigame0_MapCells[i][j];
            cell->kind = map[i][j] & 0x7F;
            if (cell->kind != 0) {
                cell->cleared = 0;
                cell->seen = 0;
            } else {
                cell->cleared = 1;
                cell->seen = 1;
            }
            cell->dx = cell->dy = 0;
            map[i][j] = 0;
        }
    }
    cell = &unusedMinigame0_MapCells[hitX][hitZ];
    cell->seen = 1;
    for (i = 0; i < 4; i++) {
        x = hitX + unusedMinigame0_CellDirs[i][0];
        if (x < 8) {
            y = hitZ + unusedMinigame0_CellDirs[i][1];
            if (y < 6) {
                other = &unusedMinigame0_MapCells[x][y];
                if (*(s32 *) &other->cleared == 0) {
                    other->seen = 1;
                    if (cell->kind == other->kind) {
                        unusedMinigame0_CellJoin(hitX + unusedMinigame0_CellDirs[i][0], hitZ + unusedMinigame0_CellDirs[i][1]);
                        cell->cleared = 1;
                    }
                }
            }
        }
    }
    if (cell->cleared != 0) {
        for (i = hitZ - 1; i >= 0; i--) {
            q = &unusedMinigame0_MapCells[hitX][i];
            q->dy++;
        }
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 6; j++) {
                if (unusedMinigame0_MapCells[i][j].cleared == 0) {
                    break;
                }
            }
            if (j == 6) {
                for (m = i; m < 8; m++) {
                    for (k = 0; k < 6; k++) {
                        q = &unusedMinigame0_MapCells[m][k];
                        q->dx++;
                    }
                }
            }
        }
    }
    count = 0;
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 8; i++) {
            cell = &unusedMinigame0_MapCells[i][j];
            if (cell->cleared == 0) {
                map[i - cell->dx][j + cell->dy] = cell->kind;
                count++;
            }
        }
    }
    return count;
}

// Marks the cells of the same color that touch each other.
void unusedMinigame0_CellJoin(s32 cellX, s32 cellZ) {
    typedef struct { s32 color; s16 cleared; s16 seen; s32 dx; s32 dy; } MapCell;
    MapCell *cell;
    MapCell *near;
    MapCell *above;
    s32 i;
    s32 j;
    s32 x;
    s32 y;

    cell = &((MapCell (*)[6]) &unusedMinigame0_CellBase->cells)[cellX][cellZ];
    cell->cleared = 1;
    for (j = cellZ - 1; j >= 0; j--) {
        above = &((MapCell (*)[6]) &unusedMinigame0_CellBase->cells)[cellX][j];
        above->dy++;
    }
    for (i = 0; i < 4; i++) {
        x = cellX + unusedMinigame0_CellDirs2[i][0];
        if ((x >= 0) && (x < 8)) {
            y = cellZ + unusedMinigame0_CellDirs2[i][1];
            if ((y >= 0) && (y < 6)) {
                near = &((MapCell (*)[6]) &unusedMinigame0_CellBase->cells)[x][y];
                if (*(s32 *) &near->cleared == 0) {
                    near->seen = 1;
                    if (cell->color == near->color) {
                        unusedMinigame0_CellJoin(cellX + unusedMinigame0_CellDirs2[i][0], cellZ + unusedMinigame0_CellDirs2[i][1]);
                    }
                }
            }
        }
    }
}
