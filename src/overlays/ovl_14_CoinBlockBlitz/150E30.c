// Coin Block Blitz: the main function, and the creation of the stage, the blocks, the coins and the players.

#include "common.h"
void coinBlockBlitz_CoinVanishAll(void);
void coinBlockBlitz_Dummy(void);
extern f32 MgJumpSpeed;
extern s8 ContStkY[];

typedef struct { omObjData *obj; char pad_04[4]; u16 fallWait; u16 state; char pad_0C[8]; f32 fallSpeed; f32 fallAccel; char pad_1C[4]; } BlockEntry;
extern BlockEntry coinBlockBlitz_BlockTbl[];

// 1 = all nine blocks are gone.
s32 coinBlockBlitz_BlockEndCheck(void) {
    BlockEntry *block;
    s32 i;

    for (i = 0; i < 9; i++) {
        block = &coinBlockBlitz_BlockTbl[i];
        if (block->state != 3 && block->state != 4) {
            return 0;
        }
    }
    return 1;
}

typedef struct { char pad_00[0x58]; s8 playerNo; } PlayerNoWork;

// Outside Minigame Island, a player with two or more coins gets only half of them.
void coinBlockBlitz_CoinAdd(void) {
    omObjData *player;
    PlayerNoWork *work;
    u32 coins;
    s32 i;

    for (i = 0; i < MgPlayerNum; i++) {
        player = MgPlayerObjs[i];
        work = player->data;
        coins = player->work[1];
        if (_CheckFlag(FLAG_ISLAND) == 0 && player->work[1] >= 2) {
            coins >>= 1;
        }
        GwPlayer[work->playerNo].coins_mg += coins;
    }
}

typedef struct { char pad_00[0x3C]; f32 angle; s32 speed; char pad_44[9]; u8 unk_4D; char pad_4E[0x65]; s8 runSe; } EndWork;
extern s32 coinBlockBlitz_StartState;
extern s32 coinBlockBlitz_StartWait;
extern u32 coinBlockBlitz_TimeLeft;
extern u32 coinBlockBlitz_EndTimer;
extern s32 coinBlockBlitz_FinishMesF;
extern s32 coinBlockBlitz_EndStartF;
extern s32 coinBlockBlitz_ExitState;
extern u16 coinBlockBlitz_TimeCheckF;
// Never set, so it is 0.
extern u16 coinBlockBlitz_TimeCheck;
extern u16 coinBlockBlitz_EndType;
s32 coinBlockBlitz_PlayerStandCheck(s32 arg0);

// Runs the phases of the minigame.
void coinBlockBlitz_Main(void) {
    EndWork *work;
    omObjData *player;
    s32 i;

    coinBlockBlitz_Dummy();
    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case 0:
            switch (coinBlockBlitz_StartState) {
                case 0:
                    if (WipeStatGet() == 0) {
                        if (coinBlockBlitz_StartWait-- == 0) {
                            GMesCreate(0);
                            coinBlockBlitz_StartState = 1;
                        }
                    }
                    break;
                case 1:
                    if (GMesStatAllGet() == 0) {
                        GMesCreate(8, 30, 160, 24);
                        MgPlayStatGameSet();
                    }
                    break;
            }
            GMesTimerValueSet(coinBlockBlitz_TimeLeft / 30);
            break;
        case 1:
            if (coinBlockBlitz_TimeCheckF == 0 && coinBlockBlitz_TimeLeft == coinBlockBlitz_TimeCheck) {
                coinBlockBlitz_TimeCheckF++;
            }
            if (coinBlockBlitz_EndType == 0) {
                GMesTimerValueSet(coinBlockBlitz_TimeLeft / 30);
                coinBlockBlitz_TimeLeft--;
            }
            if (coinBlockBlitz_TimeLeft == 0) {
                coinBlockBlitz_EndType = 2;
            }
            if (coinBlockBlitz_BlockEndCheck() != 0) {
                coinBlockBlitz_EndType = 1;
            }
            if (coinBlockBlitz_EndType != 0) {
                if (coinBlockBlitz_EndStartF == 0) {
                    coinBlockBlitz_EndStartF = 1;
                    HuAudSeqFadeOut(0x28);
                    coinBlockBlitz_EndTimer = 210;
                }
                for (i = 0; i < MgPlayerNum; i++) {
                    if ((u8) coinBlockBlitz_PlayerStandCheck((u16) i) == 0) {
                        break;
                    }
                }
                if (i >= MgPlayerNum || coinBlockBlitz_EndTimer-- == 0) {
                    for (i = 0; i < MgPlayerNum; i++) {
                        player = MgPlayerObjs[i];
                        work = player->data;
                        work->speed = 0;
                        ContStkX[i] = ContStkY[i] = 0;
                        HuAudFXStop(work->runSe);
                    }
                    coinBlockBlitz_EndTimer = 0;
                    MgPlayStatFinishSet();
                }
            }
            break;
        case 2:
            if (coinBlockBlitz_FinishMesF == 0) {
                coinBlockBlitz_FinishMesF = 1;
                if (_CheckFlag(FLAG_ISLAND) != 0) {
                    GMesCreate(2);
                } else if (coinBlockBlitz_EndType == 1) {
                    GMesCreate(2);
                } else if (coinBlockBlitz_EndType == 2) {
                    GMesCreate(16);
                }
                coinBlockBlitz_CoinVanishAll();
            } else if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                if (coinBlockBlitz_EndTimer == 0) {
                    GMesTimerEnd();
                    if (_CheckFlag(FLAG_ISLAND) == 0) {
                        switch (coinBlockBlitz_EndType) {
                            case 1:
                                PlayMusic(0x36);
                                break;
                            case 2:
                                for (i = 0; i < MgPlayerNum; i++) {
                                    player = MgPlayerObjs[i];
                                    if (player->work[1] != 0) {
                                        break;
                                    }
                                }
                                if (i < MgPlayerNum) {
                                    PlayMusic(0x3C);
                                } else {
                                    PlayMusic(0x34);
                                }
                                break;
                        }
                    }
                    coinBlockBlitz_CoinAdd();
                    for (i = 0; i < MgPlayerNum; i++) {
                        player = MgPlayerObjs[i];
                        work = player->data;
                        if (_CheckFlag(FLAG_ISLAND) == 0) {
                            if (player->work[1] != 0) {
                                MgPlayerMotionSet(player, 13);
                            } else {
                                MgPlayerMotionSet(player, 14);
                            }
                            work->angle = CRot.y;
                            HuMtxRotXYZF(HmfModelData[player->model[0]].mtx[0], 0.0f, work->angle, 0.0f);
                        }
                    }
                }
                if (_CheckFlag(FLAG_ISLAND) != 0) {
                    if (++coinBlockBlitz_EndTimer < 20) {
                        break;
                    }
                    MgPlayStatExitSet();
                } else {
                    switch (coinBlockBlitz_EndType) {
                        case 1:
                            if (++coinBlockBlitz_EndTimer < 105) {
                                break;
                            }
                            MgPlayStatExitSet();
                            break;
                        case 2:
                            if (++coinBlockBlitz_EndTimer < 120) {
                                break;
                            }
                            MgPlayStatExitSet();
                            break;
                    }
                }
            }
            break;
        case 3:
            switch (coinBlockBlitz_ExitState) {
                case 0:
                    if (_CheckFlag(FLAG_ISLAND) == 0 || GMesWait() != 1) {
                        InitFadeOut(0, 20);
                        coinBlockBlitz_ExitState = 1;
                    }
                    break;
                case 1:
                    if (WipeStatGet() == 0) {
                        Hu3DBGColorSet(0, 0, 0);
                        omOvlReturnEx(1);
                    }
                    break;
            }
            break;
    }
}

typedef struct {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 floorNo;
} StageWork;

// Loads the models of the stage.
void coinBlockBlitz_StageCreate(omObjData *obj) {
    StageWork *work;

    *obj->model = ModelRead(0x260000, 0x699);
    obj->trans.y = obj->trans.z = 0.0f;
    obj->trans.x = 0.0f;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = coinBlockBlitz_Main;
    work->unk_04 = 1;
    MgFloorSlowdownSet(obj, 0.5f);
    work->floorNo = 0;
}

void coinBlockBlitz_BlockMain(omObjData *);

// The block falls to its place at the start.
void coinBlockBlitz_BlockFallMain(omObjData *obj) {
    BlockEntry *block = &coinBlockBlitz_BlockTbl[obj->work[0]];
    f32 scale;

    if (block->fallWait != 0) {
        block->fallWait--;
        return;
    }
    obj->trans.y -= block->fallSpeed;
    block->fallSpeed += block->fallAccel;
    if (obj->trans.y < 250.0f) {
        if (obj->work[0] == 3) {
            PlayMusic(0x1B);
        }
        PlaySound(0x26F);
        obj->trans.y = 250.0f;
        obj->func_ptr = coinBlockBlitz_BlockMain;
    }
    scale = 0.60000002384185791 - (obj->trans.y - 250.0f) * 0.001;
    if (scale < 0.2f) {
        scale = 0.2f;
    }
    Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
}

typedef struct BlockData {
    /* 0x00 */ omObjData* block;
    /* 0x04 */ u16 timerType;
    /* 0x06 */ u16 timerDuration;
    /* 0x08 */ s16 fallWait;
    /* 0x0A */ s16 state;
    /* 0x0C */ s32 bounceY;
    /* 0x10 */ s32 bounceSpeed;
    /* 0x14 */ s32 fallSpeed;
    /* 0x18 */ f32 fallAccel;
    /* 0x1C */ f32 unk_1C;
} BlockData; // sizeof 0x20

extern s32 coinBlockBlitz_BlockModel;
extern s32 coinBlockBlitz_BlockShadow;
extern s32 coinBlockBlitz_TimerTypeWeight[]; // Weight table, terminated by -1

typedef struct BlockFloorWork {
    /* 0x00 */ char unk_00[4];
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 floorNo;
    /* 0x06 */ char unk_06[0x26];
} BlockFloorWork; // sizeof 0x2C

// Loads a block and chooses what is in it.
void coinBlockBlitz_BlockCreate(omObjData* block, Vec* position, s32 blockIndex, s16 fallWait) {
    BlockData* blockData;
    BlockFloorWork* work;
    s32 totalWeight;
    s32 randomValue;
    s32 i;
    s32 timerType;
    f32 scale;

    // Initialize block model/graphics
    if (coinBlockBlitz_BlockModel == 0x80) {
        block->model[0] = ModelRead(0x260001, 0x899);
        block->model[1] = ModelRead(0x10, 0xA99);
        coinBlockBlitz_BlockModel = block->model[0];
        coinBlockBlitz_BlockShadow = block->model[1];
    } else {
        block->model[0] = Hu3DModelLink(coinBlockBlitz_BlockModel);
        block->model[1] = Hu3DModelLink(coinBlockBlitz_BlockShadow);
    }

    // Allocate and clear block data
    work = HuMemAllocTag(0x2C, 0x7918);
    block->data = work;
    memset(work, 0, 0x2C);

    // Set position
    block->trans.x = position->x;
    block->trans.y = position->y;
    block->trans.z = position->z;

    Hu3DModelPosSet(block->model[1], block->trans.x, 0, block->trans.z);
    Hu3DModelScaleSet(block->model[1], 0.6f, 1.0f, 0.6f);

    block->work[0] = blockIndex;
    work->unk_04 = 1;
    MgFloorSlowdownSet(block, 0.5f);
    work->floorNo = blockIndex + 1;

    blockData = &coinBlockBlitz_BlockTbl[blockIndex];

    // Calculate total weight from weight table
    totalWeight = 0;
    for (i = 0; coinBlockBlitz_TimerTypeWeight[i] != -1; i++) {
        totalWeight += coinBlockBlitz_TimerTypeWeight[i];
    }

    // Pick random timer type based on weights
    randomValue = (rand8() & 0xFF) % totalWeight;
    for (timerType = 0; coinBlockBlitz_TimerTypeWeight[timerType] != -1; timerType++) {
        if (randomValue - coinBlockBlitz_TimerTypeWeight[timerType] < 0) {
            break;
        }
        randomValue -= coinBlockBlitz_TimerTypeWeight[timerType];
    }

    blockData->timerType = timerType;

    // Decrement weight so this timer type is less likely next time
    if (coinBlockBlitz_TimerTypeWeight[timerType] != -1) {
        coinBlockBlitz_TimerTypeWeight[timerType]--;
    }

    // Set timer duration based on type
    // Type 0 = 300 frames
    // Type 1 = 120 frames
    // Type 2 = no timer, the block vanishes at the first hit
    switch (blockData->timerType) {
    case 1:
        blockData->timerDuration = 120;
        break;
    case 0:
        blockData->timerDuration = 300;
        break;
    case 2:
        blockData->timerDuration = -1;
        break;
    }
    
    blockData->block = block;
    blockData->fallWait = fallWait;
    blockData->state = 0;
    blockData->bounceY = 0;
    blockData->bounceSpeed = 0;
    blockData->fallSpeed = 0;
    blockData->fallAccel = 2.5f;
    blockData->unk_1C = 50.0f;

    // Scale based on Y position
    scale = 0.6f - ((block->trans.y - 250.0f) * 0.001);
    if (scale < 0.2f) {
        scale = 0.2f;
    }
    Hu3DModelScaleSet(block->model[1], scale, 1.0f, scale);

    block->func_ptr = coinBlockBlitz_BlockFallMain;
}

extern u16 coinBlockBlitz_FlashAnim;

// Loads a picture as a sprite model. With reuseF the loaded animation is used again.
s32 coinBlockBlitz_SpriteCreate(s32 dataNum, s32 attr, s32 arg2, u16 reuseF) {
    void *data;
    s16 id;

    if (reuseF == 0) {
        data = DataRead(dataNum);
        id = HmfSprModelCreate(data, (u16) attr, arg2);
        coinBlockBlitz_FlashAnim = HmfSprData[id].texture;
        HuMemDirectFree(data);
    } else {
        id = HmfSprModelCreate((void *) -1, (u16) attr, arg2);
        if (id != -1) {
            HmfSprData[id].texture = coinBlockBlitz_FlashAnim;
        }
    }
    return (u16) id;
}

typedef struct PlayerSpr {
    char unk_00[0x21];
    u8 spriteNos[1];
} PlayerSpr;
void HmfSprAttrChange(u8 spr, s32 arg1, s32 arg2);

// Creates a flash sprite for an object.
void coinBlockBlitz_FlashCreate(omObjData *obj, u8 index, s32 dataNum, s32 attr, s32 arg4, u16 reuseF) {
    PlayerSpr *work = (PlayerSpr *)obj->data;
    s32 spr = coinBlockBlitz_SpriteCreate(dataNum, attr, arg4, reuseF);
    u16 no = (u8)spr;

    obj->model[index] = HmfSprData[no].model;
    work->spriteNos[index] = spr;
    HmfModelObjAttrSet(HmfSprData[no].model, 0x70000000, 0x70000000);
    HmfSprAttrChange(spr, 4, 4);
}

typedef struct {
    char pad_00[0x24];
    u8 flashSprite;
    char pad_25[0xF];
    f32 height;
    f32 fallSpeed;
    f32 angle;
    f32 speed;
    f32 unk_44;
    f32 radius;
    f32 unk_4C;
    s16 unk_50;
    s8 unk_52;
    char pad_53;
    u8 useF;
    u8 sprite;
    char pad_56[2];
    f32 unk_58;
    s32 unk_5C;
    s32 unk_60;
    char pad_64[8];
} CoinObjWork;
typedef struct { omObjData *obj; s32 unk_04; s32 unk_08; } CoinEntry;
extern CoinEntry coinBlockBlitz_CoinTbl[];
extern u16 coinBlockBlitz_CoinFlashNo;
extern s16 coinBlockBlitz_CoinAnim;
extern f32 MgSpeedRun;
void coinBlockBlitz_CoinMain(omObjData *arg0);
void coinBlockBlitz_ShadowSet(omObjData *arg0, f32 arg1, f32 arg2, s32 arg3);
// Loads a coin or a coin bag with its flash.
void coinBlockBlitz_CoinInit(omObjData *obj, s32 dataNum, s32 type, Vec *pos, s32 no) {
    CoinEntry *entry = &coinBlockBlitz_CoinTbl[no];
    CoinObjWork *work;
    void *data;
    s32 width;
    s32 count;

    obj->data = HuMemAllocTag(sizeof(CoinObjWork), 31000);
    memset(obj->data, 0, sizeof(CoinObjWork));
    obj->func_ptr = coinBlockBlitz_CoinMain;
    work = obj->data;
    width = 2701;
    count = 8;
    if (coinBlockBlitz_CoinAnim == -1) {
        data = DataRead(dataNum);
        work->sprite = HmfSprModelCreate(data, (u16) width, count);
        coinBlockBlitz_CoinAnim = HmfSprData[work->sprite].texture;
        HuMemDirectFree(data);
    } else {
        work->sprite = HmfSprModelCreate((void *) -1, (u16) width, count);
        if (work->sprite != 0xFF) {
            HmfSprData[work->sprite].texture = coinBlockBlitz_CoinAnim;
        }
    }
    obj->model[0] = HmfSprData[work->sprite].model;
    HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
    obj->model[1] = ModelRead2(6, 2717);
    coinBlockBlitz_FlashCreate(obj, 3, 42, 2701, 8, coinBlockBlitz_CoinFlashNo++);
    HmfSprColorSet(work->flashSprite, 255, 255, 190);
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    coinBlockBlitz_ShadowSet(obj, 0.8f, 0, 1);
    work->unk_44 = 0.1f;
    work->radius = 30.0f;
    work->height = 500.0f;
    work->unk_5C = 0;
    work->angle = 60.0f;
    work->speed = MgSpeedRun;
    work->fallSpeed = 1000.0f;
    work->unk_52 = type;
    work->unk_60 = 0;
    work->unk_4C = 0.5f;
    work->unk_50 = 0;
    work->useF = 0;
    work->unk_58 = 0.5f;
    obj->work[0] = no;
    entry->obj = obj;
    entry->unk_08 = 0;
}

typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x16]; u8 padNo; } PlayerInitWork;
extern s16 coinBlockBlitz_BlockFlashNo;
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void coinBlockBlitz_ComInit(omObjData *);
void coinBlockBlitz_PlayerMain(omObjData *arg0);

// Loads the character with the motions and sets the start values.
void coinBlockBlitz_PlayerCreate(omObjData *obj, s32 file, s32 modelFile, u16 playerNo, Vec *pos, u16 charNo) {
    PlayerInitWork *work;

    MgPlayerCreate(obj, file, modelFile, playerNo, 0xA99, 0xA99);
    obj->model[3] = LoadFormFile(0x19, 0xA8D);
    obj->model[4] = LoadFormFile(0x1A, 0xA8D);
    obj->model[6] = LoadFormFile(0x1B, 0xA8D);
    coinBlockBlitz_FlashCreate(obj, 0xA, 0x26, 0x168D, 8, coinBlockBlitz_BlockFlashNo++);
    work = obj->data;
    MgPlayerMotionRegisterData(obj, 0, file, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, file | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, file | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, file | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 9, file | 0xA, 1, 0x27);
    if (rand8() & 1) {
        MgPlayerMotionRegisterData(obj, 0xD, file | 0xF, 1, 0x78);
        MgPlayerMotionRegisterData(obj, 0xE, file | 0x10, 1, 0x78);
    } else {
        MgPlayerMotionRegisterData(obj, 0xD, file | 0x38, 1, 0x78);
        MgPlayerMotionRegisterData(obj, 0xE, file | 0x3C, 1, 0x78);
    }
    MgPlayerMotionRegisterData(obj, 0x11, file | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, file | 0x1C, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x13, file | 0x1D, 2, 0);
    MgPlayerMotionRegisterData(obj, 0xA, file | 0x1E, 1, 0x27);
    MgPlayerMotionRegisterData(obj, 0x15, file | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 3, file | 0x60, 1, 0);
    MgPlayerMotionRegisterData(obj, 4, file | 0x61, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x1E, file | 0x63, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x1F, file | 0x64, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x20, file | 0x67, 0, 0);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 2);
    MgPlayerHitFlagSet(obj, 5, 2);
    MgPlayerHitFlagSet(obj, 6, 2);
    MgPlayerHitFlagSet(obj, 7, 2);
    MgPlayerHitFlagSet(obj, 8, 2);
    MgPlayerHitFlagSet(obj, 9, 2);
    obj->work[0] = playerNo;
    obj->work[1] = 0;
    coinBlockBlitz_ComInit(obj);
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    work->padNo = GwPlayer[playerNo].port;
    MgJumpSpeed = 1.3f;
    work->angle = CRot.y;
    coinBlockBlitz_ShadowSet(obj, 1.0f, 0, 1);
    obj->func_ptr = coinBlockBlitz_PlayerMain;
}

extern u16 coinBlockBlitz_StartPlace1;
extern Vec coinBlockBlitz_StartPosTbl[];
void coinBlockBlitz_Player1Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;
    s16 character;

    HuVecCopyXYZ(posPtr, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace1].x, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace1].y, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace1].z);
    character = GwPlayer[0].character;
    coinBlockBlitz_PlayerCreate(obj, CharFileNoTbl[character].motionDir, CharFileNoTbl[character].model[0], 0, posPtr, character);
}

extern u16 coinBlockBlitz_StartPlace2;

void coinBlockBlitz_Player2Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;
    s16 character;

    HuVecCopyXYZ(posPtr, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace2].x, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace2].y, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace2].z);
    character = GwPlayer[1].character;
    coinBlockBlitz_PlayerCreate(obj, CharFileNoTbl[character].motionDir, CharFileNoTbl[character].model[0], 1, posPtr, character);
}

extern u16 coinBlockBlitz_StartPlace3;

void coinBlockBlitz_Player3Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;
    s16 character;

    HuVecCopyXYZ(posPtr, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace3].x, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace3].y, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace3].z);
    character = GwPlayer[2].character;
    coinBlockBlitz_PlayerCreate(obj, CharFileNoTbl[character].motionDir, CharFileNoTbl[character].model[0], 2, posPtr, character);
}

extern u16 coinBlockBlitz_StartPlace4;

void coinBlockBlitz_Player4Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;
    s16 character;

    HuVecCopyXYZ(posPtr, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace4].x, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace4].y, coinBlockBlitz_StartPosTbl[coinBlockBlitz_StartPlace4].z);
    character = GwPlayer[3].character;
    coinBlockBlitz_PlayerCreate(obj, CharFileNoTbl[character].motionDir, CharFileNoTbl[character].model[0], 3, posPtr, character);
}

void coinBlockBlitz_Coin1Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    coinBlockBlitz_CoinInit((omObjData *) obj, 0x21, 3, posPtr, 0);
}

void coinBlockBlitz_Coin2Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    coinBlockBlitz_CoinInit((omObjData *) obj, 0x21, 3, posPtr, 1);
}

void coinBlockBlitz_Coin3Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    coinBlockBlitz_CoinInit((omObjData *) obj, 0x21, 3, posPtr, 2);
}

void coinBlockBlitz_Coin4Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    coinBlockBlitz_CoinInit((omObjData *) obj, 0x21, 3, posPtr, 3);
}

void coinBlockBlitz_Coin5Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    coinBlockBlitz_CoinInit((omObjData *) obj, 0x21, 3, posPtr, 4);
}

void coinBlockBlitz_Coin6Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    coinBlockBlitz_CoinInit((omObjData *) obj, 0x21, 3, posPtr, 5);
}

void coinBlockBlitz_Block1Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;
    f32 xz = -300.0f;

    HuVecCopyXYZ(posPtr, xz, 1000.0f, xz);
    coinBlockBlitz_BlockCreate(obj, posPtr, 0, 0);
}

void coinBlockBlitz_Block2Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 1000.0f, -300.0f);
    coinBlockBlitz_BlockCreate(obj, posPtr, 1, 0xA);
}

void coinBlockBlitz_Block3Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 300.0f, 1000.0f, -300.0f);
    coinBlockBlitz_BlockCreate(obj, posPtr, 2, 0x14);
}

void coinBlockBlitz_Block4Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, -300.0f, 1000.0f, 0.0f);
    coinBlockBlitz_BlockCreate(obj, posPtr, 3, 0x46);
}

void coinBlockBlitz_Block5Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;
    f32 xz = 0.0f;

    HuVecCopyXYZ(posPtr, xz, 1000.0f, xz);
    coinBlockBlitz_BlockCreate(obj, posPtr, 4, 80);
}

void coinBlockBlitz_Block6Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 300.0f, 1000.0f, 0.0f);
    coinBlockBlitz_BlockCreate(obj, posPtr, 5, 0x1E);
}

void coinBlockBlitz_Block7Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, -300.0f, 1000.0f, 300.0f);
    coinBlockBlitz_BlockCreate(obj, posPtr, 6, 0x3C);
}

void coinBlockBlitz_Block8Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 1000.0f, 300.0f);
    coinBlockBlitz_BlockCreate(obj, posPtr, 7, 0x32);
}

void coinBlockBlitz_Block9Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;
    f32 xz = 300.0f;

    HuVecCopyXYZ(posPtr, xz, 1000.0f, xz);
    coinBlockBlitz_BlockCreate(obj, posPtr, 8, 40);
}
