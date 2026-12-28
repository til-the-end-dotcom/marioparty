// Coin Block Bash: the blocks, the coins, and the flat pictures ("bills") that always face the camera.

#include "common.h"

s32 coinBlockBash_BufNo = 0;
s32 coinBlockBash_EndTime = 0;
char coinBlockBash_BlockName[][8] = { "bl00", "bl01", "bl02", "bl03", "bl04", "bl05", "bl06", "bl07", "bl08" };
char coinBlockBash_ShadowName[][8] = { "kg00", "kg01", "kg02", "kg03", "kg04", "kg05", "kg06", "kg07", "kg08" };
s32 coinBlockBash_CoinSe[] = { 252, 265, 252, 265 };
s16 coinBlockBash_TexFilterTbl[] = { 0, 12288, 8192 };

void coinBlockBash_BillKillAll(void);

void coinBlockBash_CoinInit(void);
void coinBlockBash_BlockInit(void);
void coinBlockBash_BillInit(u8 num);
void coinBlockBash_BillMain(void);

void coinBlockBash_BlockCoinInit(void) {
    coinBlockBash_BillInit(0x40);
    coinBlockBash_CoinInit();
    coinBlockBash_BlockInit();
    coinBlockBash_BillMain();
}

typedef struct {
    s32 block; s32 playerObj; s8 state; u8 kind; s8 getF; char pad_0B[5]; s32 time; char pad_14[4]; f32 radius;
    f32 x; f32 y; f32 z; f32 scaleX; f32 scaleY; f32 scaleZ; f32 speedX; f32 speedY; f32 speedZ; f32 angle;
} CoinInitWork;
typedef struct { s32 kind[9]; } CoinKindTbl;
typedef struct { s32 file[4]; } BillFileTbl;
extern s32 coinBlockBash_CoinNum;
extern s32 coinBlockBash_CoinShadow;
// Coin, coin bag, flash and hit on a block.
extern s32 coinBlockBash_BillAnim[];
extern CoinInitWork *coinBlockBash_CoinData;

// Four of the nine blocks have a coin bag.
void coinBlockBash_CoinInit(void) {
    CoinKindTbl types = { { 1, 0, 0, 0, 0, 0, 1, 1, 1 } };
    BillFileTbl files = { { 33, 55, 42, 0x270005 } };
    CoinInitWork *coin;
    void *data;
    s32 i;

    coinBlockBash_CoinData = HuMemDirectMalloc(9 * sizeof(CoinInitWork));
    for (i = 0; i < 4; i++) {
        data = DataRead(files.file[i]);
        coinBlockBash_BillAnim[i] = SprAnimRead(data);
        DataClose(data);
    }
    coinBlockBash_CoinShadow = ModelRead(0x350007, 0xDD) & 0xFFFF;
    for (i = 0; i < 9; i++) {
        coin = &coinBlockBash_CoinData[i];
        coin->state = 0;
        coin->getF = 0;
        coin->block = 0;
        coin->kind = types.kind[i];
        coin->x = coin->y = coin->z = 0.0f;
        coin->scaleX = coin->scaleY = 2.5f;
        coin->scaleZ = 1.0f;
        coin->speedX = coin->speedY = coin->speedZ = 0.0f;
        coin->radius = 30.0f;
        coin->time = 300;
        coin->playerObj = 0;
        coin->angle = 0.0f;
    }
    coinBlockBash_CoinNum = 9;
}

typedef struct BlockPart {
    char unk_00[0x18];
    char name[0x44];
} BlockPart;
typedef struct BlockHmf {
    char unk_00[0x6A];
    s16 partNum;
    char unk_6C[0x14];
    BlockPart *part;
} BlockHmf;
int strcmp(const u8 *a, const u8 *b);

s16 coinBlockBash_NodeNoGet(BlockHmf *hmf, char *name) {
    BlockPart *part = hmf->part;
    s32 i;

    HmfStringHash(name);
    for (i = 0; i < hmf->partNum; i++, part++) {
        if (strcmp(part->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Finds the node that has the named part as a child.
HmfNodeData *coinBlockBash_ParentNodeGet(s16 modelNo, char *name) {
    HmfData *hmf = HmfModelData[modelNo].hmf;
    s16 nodeNo = coinBlockBash_NodeNoGet((BlockHmf *) hmf, name);
    s16 count;
    s16 i;
    s16 j;

    if (hmf->nodes != (HmfNodeData *) -1) {
        for (i = 0; i < hmf->nodeNum; i++) {
            count = hmf->nodes[i].childNum;
            for (j = 0; j < count; j++) {
                if (((s16 *) hmf->nodes[i].children)[j] == nodeNo) {
                    break;
                }
            }
            if (j != count) {
                break;
            }
        }
        if (i == hmf->nodeNum) {
            return (HmfNodeData *) -1;
        }
        return &hmf->nodes[i];
    }
    return (HmfNodeData *) -1;
}

typedef struct { void *unk_00; s16 *unk_04; } Name_800FEA5C;
typedef struct { void *block; char pad_04[0x18]; f32 x; f32 y; f32 z; char pad_28[0x1C]; } CoinPlaceWork;
typedef struct { void *node; void *shadowNode; CoinPlaceWork *coin; s8 state; s8 readyF; s16 billNo; s16 hitRest; char pad_12[2]; s32 time; char pad_18[4]; f32 radius; f32 x; f32 y; f32 z; } BlockInitWork;
extern s32 coinBlockBash_BlockModel;
extern s32 coinBlockBash_BlockNum;
HmfNodeData *Hu3DModelObjGroupGet(s16 arg0, s8 *arg1);
void coinBlockBash_NodeMeshSet(void *arg0, s32 arg1);
void coinBlockBash_NodePosSet(void *arg0, f32 arg1, f32 arg2, f32 arg3);

// Meshes of a block, from almost broken to new.
extern s32 coinBlockBash_BlockMeshNo[];
extern void *coinBlockBash_BlockData;
// Gives every block a coin or a coin bag at random.
void coinBlockBash_BlockInit(void) {
    s32 x;
    s32 z;
    s32 n;
    BlockInitWork *block;
    CoinPlaceWork *coin;
    f32 stepX;
    f32 stepZ;

    coinBlockBash_BlockModel = ModelRead(0x270002, 0xD9);
    for (x = 0; x < 5; x++) {
        coinBlockBash_BlockMeshNo[4 - x] = *Hu3DModelObjGroupGet(coinBlockBash_BlockModel, coinBlockBash_BlockName[x])->children;
    }
    coinBlockBash_BlockData = HuMemDirectMalloc(9 * sizeof(BlockInitWork));
    stepX = stepZ = 303.33334f;
    for (z = 0; z < 3; z++) {
        for (x = 0; x < 3; x++) {
            block = &((BlockInitWork *) coinBlockBash_BlockData)[x + z * 3];
            n = 0;
            if (z < 2) {
                do {
                    n = rand8() % 9;
                } while (((CoinPlaceWork *) coinBlockBash_CoinData)[n].block != NULL);
            } else {
                for (n = 0; n < 9; n++) {
                    if (((CoinPlaceWork *) coinBlockBash_CoinData)[n].block == NULL) {
                        break;
                    }
                }
            }
            coin = &((CoinPlaceWork *) coinBlockBash_CoinData)[n];
            block->coin = coin;
            coin->block = block;
            block->x = coin->x = stepX * (x + 0.5) + -480.0;
            block->z = coin->z = stepZ * (z + 0.5) + -470.0;
            block->y = coin->y = 270.0f;
            block->state = 0;
            block->billNo = -1;
            block->radius = 50.0f;
            block->hitRest = 10;
            block->time = 0;
            block->readyF = 1;
            block->node = coinBlockBash_ParentNodeGet(coinBlockBash_BlockModel, coinBlockBash_BlockName[x + z * 3]);
            block->shadowNode = coinBlockBash_ParentNodeGet(coinBlockBash_BlockModel, coinBlockBash_ShadowName[x + z * 3]);
            coinBlockBash_NodePosSet(block->node, block->x, block->y, block->z);
            coinBlockBash_NodePosSet(block->shadowNode, block->x, -5.0f, block->z);
        }
    }
    for (z = 0; z < 3; z++) {
        for (x = 0; x < 3; x++) {
            block = &((BlockInitWork *) coinBlockBash_BlockData)[x + z * 3];
            coinBlockBash_NodeMeshSet(block->node, coinBlockBash_BlockMeshNo[(block->hitRest - 1) >> 1]);
        }
    }
    coinBlockBash_BlockNum = 9;
}

void coinBlockBash_BlockMain(void);
void coinBlockBash_CoinMain(void);
s32 coinBlockBash_BlockEndMain(s32 arg0);

void coinBlockBash_BlockCoinMain(void) {
    coinBlockBash_BufNo = (coinBlockBash_BufNo + 1) % 3;
    coinBlockBash_BlockMain();
    coinBlockBash_CoinMain();
    if (coinBlockBash_EndTime != 0) {
        coinBlockBash_BlockEndMain(coinBlockBash_EndTime);
        coinBlockBash_EndTime += 1;
    }
    coinBlockBash_BillMain();
}

// state: 0 = still, 1 and 2 = was hit, 3 = breaks, 4 = gone. An angle of -361 means that the block does not fly away.
typedef struct { void *node; void *shadowNode; void *coin; u8 state; s8 readyF; s16 billNo; s16 hitRest; s32 time; f32 angle; f32 radius; Vec pos; } BlockWork;
void coinBlockBash_NodeScaleSet(void *arg0, f32 arg1, f32 arg2, f32 arg3);
void coinBlockBash_BillPosSet(s16 id, f32 x, f32 y, f32 z);
void coinBlockBash_BillScaleSet(s16 id, f32 x, f32 y, f32 z);
void coinBlockBash_BillKill(s16 id);

typedef struct { s32 dl; void *hmf; s8 modelF; char pad_09; u16 animNo; s16 frameNo; char pad_0E[2]; s8 attr; char pad_11[0x27]; } BillFrameWork;
extern BillFrameWork *coinBlockBash_BillData;
// Moves all blocks and counts those that are left.
void coinBlockBash_BlockMain(void) {
    s16 finished = 0;
    s32 x;
    s32 z;
    BlockWork *block;

    for (z = 0; z < 3; z++) {
        for (x = 0; x < 3; x++) {
            block = &((BlockWork *) coinBlockBash_BlockData)[x + z * 3];
            switch (block->state) {
                case 0:
                    break;
                case 1:
                    block->pos.y = cosdf(block->time) * 0.6 * 100.0 + 270.0;
                    coinBlockBash_NodePosSet(block->node, block->pos.x, block->pos.y, block->pos.z);
                    coinBlockBash_NodeScaleSet(block->shadowNode, 1.0 - cosdf(block->time) * 0.15, 1.0f, 1.0 - cosdf(block->time) * 0.15);
                    if (block->time >= 90) {
                        block->readyF = 1;
                        block->state = 2;
                    }
                case 2:
                    coinBlockBash_BillPosSet(block->billNo, block->pos.x, 270.0 - sindf(block->time * 0.5) * 1.5 * 100.0, block->pos.z);
                    coinBlockBash_BillScaleSet(block->billNo, 4.5f, 4.5f, 1.0f);
                    if (block->time >= 180) {
                        block->time = 0;
                        block->state = 0;
                        coinBlockBash_BillKill(block->billNo);
                        block->billNo = -1;
                    }
                    block->time += 18;
                    break;
                case 3:
                    if (block->angle != -361.0f) {
                        block->pos.x += sindf(block->angle) * 0.2 * 100.0;
                        block->pos.z += cosdf(block->angle) * 0.2 * 100.0;
                        if (block->pos.x <= -405.0) {
                            block->pos.x = -405.0f;
                        }
                        if (block->pos.z <= -395.0) {
                            block->pos.z = -395.0f;
                        }
                    }
                    block->pos.y = sindf(block->time * 12.8) * 0.625 * 100.0 + 270.0;
                    coinBlockBash_BillPosSet(block->billNo, block->pos.x, block->pos.y, block->pos.z);
                    coinBlockBash_BillScaleSet(block->billNo, 6.0f, 6.0f, 1.0f);
                    block->time++;
                    if (coinBlockBash_BillData[block->billNo].attr & 0x10) {
                        block->state = 4;
                        coinBlockBash_BillKill(block->billNo);
                        block->billNo = -1;
                    }
                    break;
                case 4:
                    finished++;
                    break;
            }
        }
    }
    coinBlockBash_BlockNum = 9 - finished;
}

void coinBlockBash_BillAttrSet(s16 arg0, s32 arg1);
void coinBlockBash_BillSpeedSet(s16 arg0, f32 arg1);
s32 coinBlockBash_BillCreate(s16 arg0, s8 arg1);
void coinBlockBash_BillAttrReset(s16 arg0, s32 arg1);
void coinBlockBash_BillAnimSet(s16 arg0, s16 arg1);
void coinBlockBash_BillColorSet(s16 id, u8 r, u8 g, u8 b, s32 a);
// state: 0 = in the block, 1 = falls, 2 = can be taken, 3 = blinks, 4 = taken, 5 = gone.
typedef struct {
    s32 block; omObjData *playerObj; u8 state; u8 kind; s8 getF; s16 billNo; s16 shadowNo; s32 time; s32 count; f32 radius;
    f32 x; f32 y; f32 z; f32 scaleX; f32 scaleY; f32 scaleZ; f32 speedX; f32 speedY; f32 speedZ; f32 angle;
} CoinWork;
// Lower half of BillAnim[2].
extern s16 coinBlockBash_FlashAnimLow;

// Moves all coins and counts those that are left.
void coinBlockBash_CoinMain(void) {
    s16 finished = 0;
    s32 i;
    s32 flash;
    f32 shadow;
    CoinWork *coin;

    for (i = 0; i < 9; i++) {
        coin = &((CoinWork *) coinBlockBash_CoinData)[i];
        switch (coin->state) {
            case 0:
                break;
            case 5:
                finished++;
                break;
            case 1:
            case 2:
            case 3:
                if (coin->state == 1) {
                    coin->speedY += -4.0;
                    coin->y += coin->speedY;
                    if (coin->time & 1) {
                        coinBlockBash_BillAttrSet(coin->billNo, 0x10);
                    } else {
                        coinBlockBash_BillAttrReset(coin->billNo, 0x10);
                    }
                    if (coin->y <= 15.0) {
                        coinBlockBash_BillAttrReset(coin->billNo, 0x10);
                        coin->getF = 1;
                        coin->y = 15.0f;
                        coin->state = 2;
                        coin->count = 0;
                    }
                } else if (coin->kind == 0) {
                    coin->count = (coin->count + 9) % 180;
                    coin->y = sindf(coin->count) * 1.2 * 100.0 + 15.0;
                    if (coin->count < 9) {
                        PlaySound(0x108);
                    }
                }
                coin->x += coin->speedX;
                coin->z += coin->speedZ;
                if (coin->x <= -480.0 || coin->x >= 430.0) {
                    coin->speedX = -coin->speedX;
                }
                if (coin->z <= -470.0 || coin->z >= 440.00000000000006) {
                    coin->speedZ = -coin->speedZ;
                }
                shadow = (1.0 - coin->y / 100.0 * 0.15) * 0.8;
                if (shadow <= 0.0) {
                    shadow = 0.01f;
                }
                coinBlockBash_BillPosSet(coin->billNo, coin->x, coin->y, coin->z);
                coinBlockBash_BillPosSet(coin->shadowNo, coin->x, 15.0f, coin->z);
                coinBlockBash_BillScaleSet(coin->billNo, coin->scaleX, coin->scaleY, 1.0f);
                coinBlockBash_BillScaleSet(coin->shadowNo, shadow, 0.8f, shadow);
                if (--coin->time < 61) {
                    coin->state = 3;
                    if (coin->time & 2) {
                        coinBlockBash_BillAttrSet(coin->billNo, 0x10);
                    } else {
                        coinBlockBash_BillAttrReset(coin->billNo, 0x10);
                    }
                    if (coin->time <= 0) {
                        coinBlockBash_BillKill(coin->billNo);
                        coinBlockBash_BillKill(coin->shadowNo);
                        coin->state = 5;
                        coin->getF = 0;
                    }
                }
                if (coinBlockBash_EndTime != 0) {
                    coinBlockBash_BillAnimSet(coin->billNo, coinBlockBash_FlashAnimLow);
                    coinBlockBash_BillAttrSet(coin->billNo, 0x20);
                    coinBlockBash_BillAttrReset(coin->billNo, 0x10);
                    coinBlockBash_BillScaleSet(coin->billNo, (coin->scaleX + 1.0) * 2.0, (coin->scaleY + 1.0) * 2.0, 1.0f);
                    coinBlockBash_BillColorSet(coin->billNo, 0xFF, 0xFF, 0xBE, 0xFF);
                    coinBlockBash_BillKill(coin->shadowNo);
                    coinBlockBash_BillSpeedSet(coin->billNo, 0.75f);
                    coin->state = 5;
                }
                break;
            case 4:
                coin->x = coin->playerObj->trans.x + sindf(coin->count * 20 + coin->angle) * 0.8 * 100.0;
                coin->y = coin->count * 0.04 * 100.0 + 15.0;
                coin->z = coin->playerObj->trans.z - cosdf(coin->count * 20 + coin->angle) * 0.8 * 100.0;
                if ((coin->count & 3) == 0) {
                    flash = coinBlockBash_BillCreate(coinBlockBash_FlashAnimLow, 0x28);
                    coinBlockBash_BillPosSet(flash, coin->x, coin->y, coin->z);
                    coinBlockBash_BillScaleSet(flash, (coin->scaleX + 1.0) * 2.0, (coin->scaleY + 1.0) * 2.0, 1.0f);
                    coinBlockBash_BillColorSet(flash, 0xFF, 0xFF, 0xBE, 0xFE);
                    coinBlockBash_BillSpeedSet(flash, 0.75f);
                }
                coinBlockBash_BillPosSet(coin->billNo, coin->x, coin->y, coin->z);
                if (++coin->count >= 24) {
                    coin->state = 5;
                    coinBlockBash_BillKill(coin->billNo);
                }
                break;
        }
    }
    coinBlockBash_CoinNum = 9 - finished;
}

typedef struct { char pad_00[8]; s8 state; u8 kind; char pad_0A[2]; s16 billNo; s16 shadowNo; char pad_10[0x24]; Vec speed; } CoinOutWork;
typedef struct { s32 node; s32 shadowNode; CoinOutWork *coin; s8 state; s8 readyF; s16 billNo; s16 hitRest; s32 time; f32 angle; f32 radius; Vec pos; } BlockHitPart;
// Lower half of CoinShadow.
extern s16 coinBlockBash_CoinShadowLow;
// Lower halves of BillAnim.
extern s16 coinBlockBash_CoinAnimLow[][2];
// Lower half of BillAnim[3].
extern s16 coinBlockBash_HitAnimLow;
void coinBlockBash_NodeHide(void *arg0);
s16 coinBlockBash_BillModelCreate(s16 arg0, s8 arg1);

// Returns 1 when the block breaks, 0 when it does not, and -1 when it was hit just before.
s16 coinBlockBash_BlockHit(omObjData *obj, s32 power, BlockHitPart *block) {
    CoinOutWork *coin;
    f32 angle;
    s16 rest;

    if (block->readyF == 0) {
        return -1;
    }
    rest = block->hitRest - power;
    block->hitRest = rest;
    block->readyF = 0;
    if (rest <= 0) {
        coinBlockBash_NodeHide((void *) block->node);
        coinBlockBash_NodeHide((void *) block->shadowNode);
        block->hitRest = 0;
        block->time = 0;
        if (power == 10) {
            block->angle = obj->rot.y;
            PlaySound(0x270);
        } else {
            block->angle = -361.0f;
            PlaySound(0x195);
        }
        block->state = 3;
        if (block->billNo != -1) {
            coinBlockBash_BillKill(block->billNo);
        }
        block->billNo = coinBlockBash_BillCreate(coinBlockBash_HitAnimLow, 8);
        coinBlockBash_BillAttrSet(block->billNo, 4);
        coinBlockBash_BillSpeedSet(block->billNo, 1.0f);
        angle = atan2df(obj->trans.x - block->pos.x, -(obj->trans.z - block->pos.z)) + 180.0;
        coin = block->coin;
        coin->billNo = coinBlockBash_BillCreate(coinBlockBash_CoinAnimLow[coin->kind][0], 8);
        coin->shadowNo = coinBlockBash_BillModelCreate(coinBlockBash_CoinShadowLow, 8);
        coin->state = 1;
        coin->speed.y = 28.0f;
        coin->speed.x = sindf(angle) * 0.05 * 100.0;
        coin->speed.z = cosdf(angle) * -0.05 * 100.0;
        return 1;
    }
    block->time = 0;
    block->state = 1;
    if (block->billNo != -1) {
        coinBlockBash_BillKill(block->billNo);
    }
    block->billNo = coinBlockBash_BillCreate(coinBlockBash_HitAnimLow, 8);
    coinBlockBash_BillAttrSet(block->billNo, 4);
    coinBlockBash_BillSpeedSet(block->billNo, 1.0f);
    if (block->billNo != -1) {
        coinBlockBash_BillData[block->billNo].frameNo = 4;
    }
    coinBlockBash_NodeMeshSet(block->node, coinBlockBash_BlockMeshNo[(block->hitRest - 1) >> 1]);
    PlaySound(0x194);
    return 0;
}

void coinBlockBash_BlockEndStart(void) {
    coinBlockBash_EndTime = 1;
}

typedef struct { void *node; void *shadowNode; char pad_08[4]; s8 state; s8 readyF; s16 billNo; s16 hitRest; s32 time; f32 angle; } BlockEndWork;
typedef struct { BlockEndWork *block; char pad_04[0x40]; } CoinBlockPtr;

// After the game, breaks one of the blocks that are left in every second frame.
s32 coinBlockBash_BlockEndMain(s32 time) {
    s32 indices[2];
    BlockEndWork *block;
    s32 i;

    if (!(time & 1)) {
        for (i = 0; i < 9; i++) {
            block = coinBlockBash_CoinData[i].block;
            if (block->readyF != 0) {
                break;
            }
        }
        if (i == 9) {
            return 1;
        }
        indices[0] = i;
        for (; i < 9; i++) {
            block = coinBlockBash_CoinData[i].block;
            if (block->readyF != 0) {
                break;
            }
        }
        indices[1] = i;
        for (time = 0; time < 2; time++) {
            if (indices[i] == 9) {
                return 1;
            }
            block = coinBlockBash_CoinData[indices[time]].block;
            block->readyF = 0;
            coinBlockBash_NodeHide(block->node);
            coinBlockBash_NodeHide(block->shadowNode);
            block->hitRest = 0;
            block->time = 0;
            block->angle = -361.0f;
            block->state = 3;
            if (block->billNo != -1) {
                coinBlockBash_BillKill(block->billNo);
            }
            block->billNo = coinBlockBash_BillCreate(coinBlockBash_HitAnimLow, 8);
            coinBlockBash_BillAttrSet(block->billNo, 4);
            coinBlockBash_BillSpeedSet(block->billNo, 1.0f);
        }
    }
    return 0;
}

// Lower half of BlockNum.
extern s16 coinBlockBash_BlockNumLow;

s16 coinBlockBash_BlockNumGet(void) {
    return coinBlockBash_BlockNumLow;
}

// Lower half of CoinNum.
extern s16 coinBlockBash_CoinNumLow;

s16 coinBlockBash_CoinNumGet(void) {
    return coinBlockBash_CoinNumLow;
}

typedef struct { char pad_00[0x28]; f32 rotY; char pad_2C[0x20]; u8 playerNo; } CoinPlayerObj;
typedef struct { char pad_00[4]; CoinPlayerObj *playerObj; s8 state; u8 kind; s8 getF; char pad_0B; s16 billNo; s16 shadowNo; char pad_10[4]; s32 count; char pad_18[0x10]; f32 scaleX; f32 scaleY; char pad_30[0x10]; f32 angle; } CoinTakeWork;

// Returns the kind of the coin, or -1.
s32 coinBlockBash_CoinTake(CoinTakeWork *coin, CoinPlayerObj *playerObj) {
    if (coin->getF == 0) {
        return -1;
    }
    coin->state = 4;
    coin->getF = 0;
    coin->count = 0;
    coinBlockBash_BillAttrReset(coin->billNo, 0x10);
    coinBlockBash_BillKill(coin->shadowNo);
    coin->playerObj = playerObj;
    coin->angle = playerObj->rotY;
    coin->scaleX = coin->scaleY = 2.5f;
    coinBlockBash_BillScaleSet(coin->billNo, coin->scaleX, coin->scaleY, 1.0f);
    HuAudFXPlayPlayerChecked(coinBlockBash_CoinSe[coin->kind], playerObj->playerNo);
    return coin->kind;
}

void coinBlockBash_BlockCoinKill(void) {
    HuMemDirectFree(coinBlockBash_CoinData);
    HuMemDirectFree(coinBlockBash_BlockData);
    coinBlockBash_BillKillAll();
}

typedef struct {
    /* 0x00 */ char pad_00[148];
    /* 0x94 */ f32 x;
    /* 0x98 */ f32 y;
    /* 0x9C */ f32 z;
} NodePosWork;

void coinBlockBash_NodePosSet(void *node, f32 x, f32 y, f32 z) {
    NodePosWork *work = node;

    work->x = x;
    work->y = y;
    work->z = z;
}

typedef struct {
    /* 0x00 */ char pad_00[100];
    /* 0x64 */ f32 scaleX;
    /* 0x68 */ char pad_68[16];
    /* 0x78 */ f32 scaleY;
    /* 0x7C */ char pad_7C[16];
    /* 0x8C */ f32 scaleZ;
} NodeScaleWork;

void coinBlockBash_NodeScaleSet(void *node, f32 x, f32 y, f32 z) {
    NodeScaleWork *work = node;

    work->scaleX = x;
    work->scaleY = y;
    work->scaleZ = z;
}

typedef struct {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ s16 *children;
} NodeChildWork;

void coinBlockBash_NodeMeshSet(void *node, s32 meshNo) {
    NodeChildWork *work = node;

    *work->children = meshNo;
}

typedef struct { char pad_00[0x94]; f32 x; f32 y; f32 z; } NodeHideWork;

// Moves the part far away.
void coinBlockBash_NodeHide(void *node) {
    NodeHideWork *work = node;

    work->x = 12700.0f;
    work->y = -fabs(work->y) - 100.0;
    work->z = 12700.0f;
}

extern s32 coinBlockBash_BillMax;
extern s32 coinBlockBash_BillModel;
extern void *coinBlockBash_BillDl[3];
extern void *coinBlockBash_BillVtx[3];
extern void *coinBlockBash_BillDrawDl[3];
extern void *coinBlockBash_BillMtx[3];
// attr: 1 = stands still, 2 = keeps the last picture, 4 = hides at the end, 0x10 = hidden, 0x20 = ends with the
// animation.
typedef struct BillWork {
    s32 dl;
    s32 hmf;
    s8 modelF;
    s16 animNo;
    s16 frameNo;
    s16 unk_0E;
    s8 attr;
    u8 a;
    u8 r;
    u8 g;
    u8 b;
    f32 time;
    f32 speed;
    Vec pos;
    Vec scale;
} BillWork;
typedef struct { char pad_00[0x1C]; f32 speed; char pad_20[0x18]; } BillSpeedWork;
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);

// Gets the memory for the pictures and their display lists.
void coinBlockBash_BillInit(u8 num) {
    BillWork *bill;
    s16 i;

    coinBlockBash_BillMax = num;
    for (i = 0; i < 3; i++) {
        coinBlockBash_BillVtx[i] = HuMemDirectMalloc(coinBlockBash_BillMax * 0x80);
        coinBlockBash_BillDl[i] = HuMemDirectMalloc(coinBlockBash_BillMax * 0x100);
        coinBlockBash_BillDrawDl[i] = HuMemDirectMalloc(coinBlockBash_BillMax * 0xA0);
        coinBlockBash_BillMtx[i] = HuMemDirectMalloc(coinBlockBash_BillMax * 0x40);
    }
    coinBlockBash_BillModel = Hu3DDisplayListModelCreate(0x19, coinBlockBash_BillDrawDl[0], 4);
    coinBlockBash_BillData = HuMemDirectMalloc(coinBlockBash_BillMax * sizeof(BillWork));
    for (i = 0; i < coinBlockBash_BillMax; i++) {
        bill = &coinBlockBash_BillData[i];
        bill->dl = -1;
        bill->modelF = 0;
        bill->attr = 0;
        bill->animNo = 0;
        bill->a = bill->r = bill->g = bill->b = 255;
        bill->time = 0.0f;
        bill->frameNo = 0;
        bill->unk_0E = 0;
        bill->speed = 1.0f;
        bill->pos.x = bill->pos.y = bill->pos.z = 0.0f;
        bill->scale.x = bill->scale.y = 0.0f;
    }
}

// Returns the number of a new picture, or -1.
s32 coinBlockBash_BillCreate(s16 animNo, s8 attr) {
    s16 i;

    for (i = 0; i < coinBlockBash_BillMax; i++) {
        if (coinBlockBash_BillData[i].dl == -1) {
            break;
        }
    }
    if (i == coinBlockBash_BillMax) {
        return -1;
    }
    coinBlockBash_BillData[i].dl = 0;
    coinBlockBash_BillData[i].animNo = animNo;
    coinBlockBash_BillData[i].attr = attr;
    return i;
}

// Shows a model instead of a picture.
s16 coinBlockBash_BillModelCreate(s16 modelNo, s8 attr) {
    s16 i;

    for (i = 0; i < coinBlockBash_BillMax; i++) {
        if (coinBlockBash_BillData[i].dl == -1) {
            break;
        }
    }
    if (i == coinBlockBash_BillMax) {
        return -1;
    }

    coinBlockBash_BillData[i].animNo = -1;
    coinBlockBash_BillData[i].attr = attr;
    coinBlockBash_BillData[i].modelF = 1;
    coinBlockBash_BillData[i].hmf = HmfModelData[modelNo].hmf;
    coinBlockBash_BillData[i].dl = **(s32 **) HmfModelData[modelNo].hmf;
    return i;
}

// Gives the picture another animation, which starts from the beginning.
void coinBlockBash_BillAnimSet(s16 no, s16 animNo) {
    BillWork *bill;

    if (no != -1) {
        bill = &coinBlockBash_BillData[no];
        bill->dl = 0;
        bill->animNo = animNo;
        bill->b = 0xFF;
        bill->g = 0xFF;
        bill->r = 0xFF;
        bill->a = 0xFF;
        bill->time = 0.0f;
        bill->frameNo = 0;
        bill->unk_0E = 0;
        bill->speed = 1.0f;
    }
}

void coinBlockBash_BillSpeedSet(s16 no, f32 speed) {
    BillSpeedWork *bill;

    if (no != -1) {
        bill = &coinBlockBash_BillData[no];
        bill->speed = speed;
    }
}

void coinBlockBash_BillPosSet(s16 no, f32 x, f32 y, f32 z) {
    BillWork *bill;

    if (no != -1) {
        bill = &coinBlockBash_BillData[no];
        bill->pos.x = x;
        bill->pos.y = y;
        bill->pos.z = z;
    }
}

void coinBlockBash_BillScaleSet(s16 no, f32 x, f32 y, f32 z) {
    BillWork *bill;

    if (no != -1) {
        bill = &coinBlockBash_BillData[no];
        bill->scale.x = x;
        bill->scale.y = y;
        bill->scale.z = z;
    }
}

void coinBlockBash_BillAttrSet(s16 no, s32 attr) {
    BillWork *bill;

    if (no != -1) {
        bill = &coinBlockBash_BillData[no];
        bill->attr = attr | (u8) bill->attr;
    }
}

void coinBlockBash_BillAttrReset(s16 no, s32 attr) {
    BillFrameWork *bill;

    if (no != -1) {
        bill = &coinBlockBash_BillData[no];
        bill->attr = (u8) bill->attr & ~attr;
    }
}

void coinBlockBash_BillColorSet(s16 no, u8 r, u8 g, u8 b, s32 a) {
    BillWork *bill;

    if (no != -1) {
        bill = &coinBlockBash_BillData[no];
        bill->r = r;
        bill->g = g;
        bill->b = b;
        bill->a = a;
    }
}

// Makes the number free for another picture.
void coinBlockBash_BillKill(s16 no) {
    BillWork *bill;

    if (no != -1) {
        bill = &coinBlockBash_BillData[no];
        bill->dl = -1;
        bill->hmf = 0;
        bill->modelF = 0;
        bill->attr = 0;
        bill->animNo = 0;
        bill->a = bill->r = bill->g = bill->b = 255;
        bill->time = 0.0f;
        bill->frameNo = 0;
        bill->unk_0E = 0;
        bill->pos.x = bill->pos.y = bill->pos.z = 0.0f;
        bill->scale.x = bill->scale.y = bill->scale.z = 0.0f;
        bill->speed = 1.0f;
    }
}

typedef struct BillImage {
    void *pixels;
    s16 width;
    s16 height;
    s16 centerX;
    s16 centerY;
} BillImage;
typedef struct BillFrame {
    s16 unk_00;
    s16 time;
    s16 unk_04;
    s16 unk_06;
} BillFrame;
typedef struct BillAnimData {
    u16 frameNum;
    BillFrame *frames;
} BillAnimData;
typedef struct BillSprite {
    BillImage *images;
    BillAnimData **anims;
    s32 unk_08;
    u16 *palette;
    s32 unk_10;
    s32 unk_14;
    u16 pixelBits;
} BillSprite;
extern BillSprite *HuSprResTbl[];

// Makes the display list of every picture and runs the animations.
void coinBlockBash_BillDlMake(void) {
    Vtx *vtx = coinBlockBash_BillVtx[coinBlockBash_BufNo];
    Gfx *gfx = coinBlockBash_BillDl[coinBlockBash_BufNo];
    BillWork *bill;
    BillSprite *sprite;
    BillImage *frame;
    BillAnimData *anim;
    s16 no;
    s16 i;
    s16 width;
    s16 height;
    s16 x;
    s16 y;
    s16 bottom;

    for (no = 0; no < coinBlockBash_BillMax; no++) {
        bill = &coinBlockBash_BillData[no];
        if (bill->dl == -1 || bill->modelF != 0) {
            continue;
        }
        if (bill->attr & 0x10) {
            bill->dl = 0;
            continue;
        }
        bill->dl = (s32)gfx;
        gDPPipeSync(gfx++);
        sprite = HuSprResTbl[(u16)bill->animNo];
        if (sprite->pixelBits & 0x8000) {
            gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            gDPSetBlendColor(gfx++, 0, 0, 0, 0);
            gDPSetPrimColor(gfx++, 0, 0, bill->r, bill->g, bill->b, bill->a);
        } else if (bill->a == 0xFF) {
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2);
            gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        } else {
            gDPSetBlendColor(gfx++, 0, 0, 0, 0);
            gDPSetPrimColor(gfx++, 0, 0, bill->r, bill->g, bill->b, bill->a);
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            gDPSetCombineLERP(gfx++, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
        }
        gDPSetTextureFilter(gfx++, coinBlockBash_TexFilterTbl[(bill->attr & 0x18) >> 3]);
        frame = &sprite->images[bill->frameNo];
        width = frame->width;
        height = frame->height;
        if (sprite->pixelBits & 0x8000) {
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            gDPLoadTextureBlock_4b(gfx++, frame->pixels, G_IM_FMT_I, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, ((width) <= 2 ? 1 : (width) <= 4 ? 2 : (width) <= 8 ? 3 : (width) <= 16 ? 4 : (width) <= 32 ? 5 : (width) <= 64 ? 6 : (width) <= 128 ? 7 : (width) <= 256 ? 8 : 9), ((height) <= 2 ? 1 : (height) <= 4 ? 2 : (height) <= 8 ? 3 : (height) <= 16 ? 4 : (height) <= 32 ? 5 : (height) <= 64 ? 6 : (height) <= 128 ? 7 : (height) <= 256 ? 8 : 9), G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            if (sprite->pixelBits <= 16) {
                gDPLoadTLUT_pal16(gfx++, 0, sprite->palette);
                gDPLoadTextureBlock_4b(gfx++, frame->pixels, G_IM_FMT_CI, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, ((width) <= 2 ? 1 : (width) <= 4 ? 2 : (width) <= 8 ? 3 : (width) <= 16 ? 4 : (width) <= 32 ? 5 : (width) <= 64 ? 6 : (width) <= 128 ? 7 : (width) <= 256 ? 8 : 9), ((height) <= 2 ? 1 : (height) <= 4 ? 2 : (height) <= 8 ? 3 : (height) <= 16 ? 4 : (height) <= 32 ? 5 : (height) <= 64 ? 6 : (height) <= 128 ? 7 : (height) <= 256 ? 8 : 9), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTLUT_pal256(gfx++, sprite->palette);
                gDPLoadTextureBlock(gfx++, frame->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, ((width) <= 2 ? 1 : (width) <= 4 ? 2 : (width) <= 8 ? 3 : (width) <= 16 ? 4 : (width) <= 32 ? 5 : (width) <= 64 ? 6 : (width) <= 128 ? 7 : (width) <= 256 ? 8 : 9), ((height) <= 2 ? 1 : (height) <= 4 ? 2 : (height) <= 8 ? 3 : (height) <= 16 ? 4 : (height) <= 32 ? 5 : (height) <= 64 ? 6 : (height) <= 128 ? 7 : (height) <= 256 ? 8 : 9), G_TX_NOLOD, G_TX_NOLOD);
            }
        }
        gSPVertex(gfx++, osVirtualToPhysical(vtx), 4, 0);
        gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
        bottom = -height;
        x = -frame->centerX;
        y = frame->centerY;
        vtx->n.ob[0] = x;
        vtx->n.ob[1] = y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = 0;
        vtx->n.tc[1] = 0;
        vtx->n.a = 0xFF;
        vtx++;
        vtx->n.ob[0] = x;
        vtx->n.ob[1] = bottom + y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = 0;
        vtx->n.tc[1] = (-bottom - 1) << 5;
        vtx->n.a = 0xFF;
        vtx++;
        vtx->n.ob[0] = width + x;
        vtx->n.ob[1] = bottom + y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = (width - 1) << 5;
        vtx->n.tc[1] = (-bottom - 1) << 5;
        vtx->n.a = 0xFF;
        vtx++;
        vtx->n.ob[0] = width + x;
        vtx->n.ob[1] = y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = (width - 1) << 5;
        vtx->n.tc[1] = 0;
        vtx->n.a = 0xFF;
        vtx++;
        gDPSetTextureFilter(gfx++, coinBlockBash_TexFilterTbl[(u8)Hu3DFilterMode]);
        gSPEndDisplayList(gfx++);
        if (bill->attr & 0x1) {
            continue;
        }
        anim = *sprite->anims;
        for (i = 0; i < 2; i++) {
            bill->time += bill->speed;
            if (anim->frames[bill->frameNo].time < bill->time) {
                bill->frameNo++;
                bill->time = 0.0f;
                if (bill->frameNo + 1 >= anim->frameNum) {
                    if (bill->attr & 0x4) {
                        coinBlockBash_BillAttrSet(no, 0x10);
                        break;
                    }
                    if (bill->attr & 0x20) {
                        coinBlockBash_BillKill(no);
                        break;
                    }
                    if ((bill->attr & 0x2) || anim->frames[bill->frameNo].time != -1) {
                        bill->frameNo--;
                        break;
                    }
                    bill->frameNo = 0;
                }
            }
        }
    }
}

typedef struct BillCameraMtx {
    char unk_000[0xF8];
    struct {
        Mtx proj;
        Mtx lookAt;
    } mtxs[8];
} BillCameraMtx;
typedef struct HmfHead {
    Gfx **dispList;
    void *vtx;
    Vtx *vtxBuf[4];
} HmfHead;
extern void guMtxL2F(float mf[4][4], Mtx *m);

// Turns every picture to the camera and draws it.
void coinBlockBash_BillMain(void) {
    Mtx view;
    f32 mtx[4][4];
    f32 inverse[4][4];
    f32 scale[4][4];
    Gfx *gfx;
    Mtx *billMtx;
    s32 i;
    coinBlockBash_BillDlMake();
    *(Gfx **)HmfModelData[coinBlockBash_BillModel].hmf->dispList = coinBlockBash_BillDrawDl[coinBlockBash_BufNo];
    gfx = coinBlockBash_BillDrawDl[coinBlockBash_BufNo];
    billMtx = coinBlockBash_BillMtx[coinBlockBash_BufNo];
    view = ((BillCameraMtx *)gCameraList)->mtxs[Hu3DCamBufNo].lookAt;
    gSPClearGeometryMode(gfx++, G_CULL_BACK | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER);
    for (i = 0; i < coinBlockBash_BillMax; i++) {
        BillWork *bill = &coinBlockBash_BillData[i];

        if (bill->dl != -1 && !(bill->attr & 0x10)) {
            guMtxL2F(mtx, &view);
            MtxTranslate(mtx, bill->pos.x, bill->pos.y, bill->pos.z);
            MtxScale(mtx, bill->scale.x, bill->scale.y, bill->scale.z);
            if (bill->modelF == 0) {
                scale[0][0] = bill->scale.x;
                scale[1][1] = bill->scale.y;
                scale[2][2] = bill->scale.z;
                scale[3][3] = 1.0f;
                scale[0][1] = scale[0][2] = scale[0][3] = scale[1][0] = scale[1][2] = scale[1][3] = scale[2][0] = scale[2][1] = scale[2][3] = scale[3][0] = scale[3][1] = scale[3][2] = 0.0f;
                MtxReset(mtx, inverse);
                MtxMult(scale, inverse, mtx);
            } else {
                gSPSegment(gfx++, 1, osVirtualToPhysical(((HmfHead *)bill->hmf)->vtxBuf[Hu3DBufNo]));
            }
            HuMtxF2L(mtx, billMtx);
            gSPMatrix(gfx++, osVirtualToPhysical(billMtx++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(gfx++, bill->dl);
        }
    }
    gSPMatrix(gfx++, osVirtualToPhysical(&view), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPEndDisplayList(gfx++);
}

void coinBlockBash_BillKillAll(void) {
    s32 i;

    HuMemDirectFree(coinBlockBash_BillData);
    for (i = 0; i < 3; i++) {
        HuMemDirectFree(coinBlockBash_BillDl[i]);
        HuMemDirectFree(coinBlockBash_BillVtx[i]);
        HuMemDirectFree(coinBlockBash_BillDrawDl[i]);
        HuMemDirectFree(coinBlockBash_BillMtx[i]);
    }
}
