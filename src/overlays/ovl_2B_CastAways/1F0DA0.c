// Cast Aways: the players cast their fishing rods into the river. Coins, bags of coins and treasure chests float past
// in three lanes. The longer the stick is held, the further goes the lure.

#include "CastAways.h"

// power = how far the stick must be held for this lane.
typedef struct {
    u16 interval;
    u16 itemMax;
    f32 speed;
    f32 startX;
    f32 posZ;
    s8 power;
} LaneData;
extern char castAways_ShortRodLineName[];
extern char castAways_LongRodLineName[];

Vec castAways_PlayerPosTbl[] = {
    { -300.0f, 77.0f, 2700.0f },
    { -100.0f, 77.0f, 2620.0f },
    { 100.0f, 77.0f, 2590.0f },
    { 300.0f, 77.0f, 2590.0f }
};

LaneData castAways_LaneTbl[] = {
    { 30, 6, -8.0f, 1700.0f, 1800.0f, 33 },
    { 25, 8, 11.999999f, -1800.0f, 1050.0f, 56 },
    { 70, 4, -16.0f, 2000.0f, 300.0f, 80 }
};

// Frames until the lure reaches the lane.
u16 castAways_CastTimeTbl[] = { 45, 45, 45 };
// Coin and bag of coins. The third is not used here.
s32 castAways_ItemAnimFile[] = { 0x21, 0x37, 0x23 };
// Turns of the stick to pull in an item, for each lane and kind of item.
u16 castAways_ReelNumTbl[][3] = { { 4, 5, 6 }, { 8, 9, 11 }, { 11, 13, 15 } };
// The same without an item.
u16 castAways_ReelNumEmpty[] = { 4, 7, 10, 0, 0, 0, 0, 0 };
char *castAways_ShortRodLine = castAways_ShortRodLineName;
char *castAways_LongRodLine = castAways_LongRodLineName;
// Never read.
s32 castAways_UnusedValue = 0;
// Only used to reach EndF, which comes after it.
u16 castAways_UnusedTbl[] = { 0, 0 };
s16 castAways_EndF = 0;
// Chance in percent that a computer player lets an item pass, for each level and kind of item.
u8 castAways_ComMissTbl[][3] = { { 30, 60, 95 }, { 20, 50, 70 }, { 10, 20, 40 }, { 5, 10, 15 } };
f32 castAways_ComSwingTime[] = { 10.0f, 20.0f, 30.0f };
u8 castAways_PlaceUsedF[] = { 0, 0, 0, 0 };
// Always 0.
u8 castAways_PlaceUsedNum = 0;
u16 castAways_OpeningTime = 120;
u16 castAways_MusicWait = 55;
// Chances out of ten, for each lane. ItemKindTbl has the kinds that belong to them.
u8 castAways_ItemRateTbl[][3] = { { 1, 2, 7 }, { 2, 3, 5 }, { 2, 3, 5 }, { 0, 0, 0 } };
u8 castAways_ItemKindTbl[][3] = { { 2, 1, 0 }, { 2, 0, 1 }, { 0, 1, 2 }, { 0, 0, 0 } };
// Frame of the swing for each distance.
f32 castAways_SwingTimeTbl[] = { 10.0f, 20.0f, 30.0f };

void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name);
void Hu3DMotionCopy(s16 modelId, s16 srcId);
void HmfSprKill(s32 index);
void HmfSprFrameSet(s16 index, u16 arg1);
void HmfSprAttrChange(s16 index, u8 arg1, u8 arg2);

// Starts the overlay: sets up the systems and creates the objects.
void castAways_OvlEntry(void) {
    s32 i;
    void* filePtr;

    omInitObjMan(0x35, 0);
    omSysObjInit();
    Hu3DAnimInit(1);
    HmfSprInit(0x64);
    Hu3DBGColorSet(0x21, 0x42, 0xD6);
    omCameraInit(1);
    castAways_CameraPos.x = 0;
    castAways_CameraPos.y = 3072.0f;
    castAways_CameraPos.z = -200.0f;
    castAways_CameraAt.x = 0;
    castAways_CameraAt.y = 0;
    castAways_CameraAt.z = -300.0f;
    castAways_CameraUp.x = 0;
    castAways_CameraUp.y = 1.0f;
    castAways_CameraUp.z = 0;
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, &castAways_CameraView), 0xA0);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, -100.0f, 100.0f, 100.0f);
    omMakeGroup(0, 0xA);
    omMakeGroup(1, 0xC);
    omMakeGroup(2, 0xA);
    omMakeGroup(4, 4);
    omAddObj(0x64, 0, 0, -1, &castAways_Dummy);
    omAddObj(0, 0, 0, -1, &castAways_MainInit);
    omSetStatBit(omAddObj(4, 4, 0, -1, &castAways_StageInit), 0xA0);
    castAways_LaneObj[0] = omAddObj(6, 0, 0, -1, &castAways_Lane0Init);
    castAways_LaneObj[1] = omAddObj(6, 0, 0, -1, &castAways_Lane1Init);
    castAways_LaneObj[2] = omAddObj(6, 0, 0, -1, &castAways_Lane2Init);
    omAddObj(8, 5, 0xF, 4, &castAways_Player0Init);
    omAddObj(8, 5, 0xF, 4, &castAways_Player1Init);
    omAddObj(8, 5, 0xF, 4, &castAways_Player2Init);
    omAddObj(8, 5, 0xF, 4, &castAways_Player3Init);
    omAddObj(0x2710, 0, 0, -1, &castAways_ExitWatch);

    for (i = 0; i < 2; i++) {
        filePtr = DataRead(castAways_ItemAnimFile[i]);
        castAways_ItemAnim[i] = HuAnimDataRead(filePtr);
        HuMemDirectFree(filePtr);
    }

    castAways_ChestModel = LoadFormFile(0x35, 0x2009D);
    filePtr = DataRead(0x2A);
    castAways_FlashAnim = HuAnimDataRead(filePtr);
    HuMemDirectFree(filePtr);
    filePtr = DataRead(0x25);
    castAways_SplashAnim = HuAnimDataRead(filePtr);
    HuMemDirectFree(filePtr);
    filePtr = DataRead(0x24);
    castAways_Splash2Anim = HuAnimDataRead(filePtr);
    HuMemDirectFree(filePtr);
    castAways_IslandF = _CheckFlag(FLAG_ISLAND);
    SetFadeInTypeAndTime(0, 0x10);
    castAways_OpeningState = 0;
}

typedef struct { char pad_00[4]; u16 state; char pad_06[0x2E]; s16 kind; } ItemComWork;
typedef struct {
    char pad_00[2];
    u16 playerNo;
    char pad_04[2];
    u16 state;
    omObjData *hookObj;
    char pad_0C[0x138];
    s16 seNo;
    u16 seFlag;
    s16 reelPower;
    char pad_14A[6];
    f32 comChance;
    f32 comReleaseWait;
    u16 comLane;
} ComWork;
typedef struct { char pad_00[0xA]; u16 max; char pad_0C[4]; } ObjGroup;
extern ObjGroup townCameraPos[];
s32 castAways_ComHitCheck(f32 arg0, f32 arg1, f32 arg2, u16 arg3, f32 arg4, f32 arg5, f32 arg6);
double fmod(double x, double y);

// A computer player looks where each item will be when the lure lands, and swings the rod if the lure would hit it. At
// times it casts without looking.
void castAways_ComMain(omObjData *obj, s8 *stickX, s8 *stickY, s8 *reelF) {
    ComWork *work = obj->data;
    omObjData *hook;
    omObjData **itemObj;
    ItemComWork *itemWork;
    u16 lane;
    u8 chance;
    f32 noise;
    f32 offset;
    f32 speed;
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    s32 j;

    switch (work->state) {
        case 1:
            hook = work->hookObj;
            *stickY = 0;
            *stickX = 0;
            lane = (u8) (rand8() % 3);
            if (work->comChance < 2.0f) {
                noise = 0.0f;
            } else {
                noise = fmod((f32) rand8(), work->comChance + 1.0f);
            }
            noise = 0.0f;
            for (i = 0; i < 3; i++) {
                // noise is always 0 here.
                offset = castAways_ComSwingTime[lane] + 5.0f + noise;
                speed = castAways_LaneTbl[lane].speed * (castAways_CastTimeTbl[lane] + offset);
                itemObj = omGetGroupMemberList(lane);
                *stickY = 0;
                *stickX = 0;
                for (j = 0; j < townCameraPos[lane].max; j++) {
                    if (itemObj[j] != NULL) {
                        itemWork = itemObj[j]->data;
                        if (itemWork->state == 0) {
                            x = itemObj[j]->trans.x;
                            if (itemWork->kind != 2) {
                                y = itemObj[j]->trans.y;
                                z = itemObj[j]->trans.z;
                            } else {
                                y = itemObj[j]->trans.y - 30.0f;
                                z = itemObj[j]->trans.z - -150.0f;
                            }
                            if ((u16) castAways_ComHitCheck(hook->trans.x, 0.0f, castAways_LaneTbl[lane].posZ, itemWork->kind, x + speed, y, z) == 1) {
                                if ((u8) (rand8() % 100) >= castAways_ComMissTbl[GwPlayer[work->playerNo].cpu_difficulty][itemWork->kind]) {
                                    *stickY = castAways_LaneTbl[lane].power - 5.0f;
                                    work->comLane = lane;
                                    work->reelPower = 0;
                                }
                                return;
                            }
                            chance = rand8() % 20;
                            if (chance < work->comChance) {
                                *stickY = castAways_LaneTbl[lane].power - 5.0f;
                                work->comLane = lane;
                                work->reelPower = 0;
                                return;
                            }
                        }
                    }
                }
                lane = (u16) (lane + 1) < 3 ? lane + 1 : 0;
            }
            break;
        case 2:
            chance = rand8() % 100;
            if (chance >= work->comReleaseWait) {
                *stickY = 0;
                *stickX = 0;
                obj->work[3] = rand8() % 12 + 4;
                work->reelPower = obj->work[3];
                if (obj->work[3] - 4 > 0 && (work->seFlag & 2)) {
                    HuAudFXStop(work->seNo);
                    work->seFlag &= ~2;
                }
            } else {
                *stickX = 0;
                *stickY = castAways_LaneTbl[work->comLane].power - 5.0f;
            }
            break;
        case 4:
        case 8:
            *stickY = 0;
            *stickX = 0;
            if (--obj->work[3] == 0) {
                *reelF = 1;
                obj->work[3] = rand8() % 18 + 2;
            }
            break;
    }
}

// Does nothing.
void castAways_Dummy(void) {
    s32 i;
    for (i = 0; i < D_800F3778_ovl2B; i++) {}
}

void castAways_MainInit(omObjData* obj) {
    castAways_GameState = 0;
    castAways_TimeLeft = 60;
    castAways_TimeFrame = 30;
    castAways_WaterScrollX = castAways_WaterScrollY = 0.0f;
    castAways_CatchF = 0;
    castAways_OpeningSe = PlaySound(0x1AA);
    obj->func_ptr = &castAways_Main;
}

// Runs the phases of the minigame.
void castAways_Main(void) {
    GMesTimerValueSet(castAways_TimeLeft);
    switch (castAways_GameState) {
    case 0:
        castAways_OpeningMain();
        return;
    case 1:
        castAways_TimeFrame--;
        if (castAways_TimeFrame == 0) {
            castAways_TimeLeft--;
            castAways_TimeFrame = 30;
        }
        if (castAways_TimeLeft == 0) {
            castAways_GameState = 2;
            castAways_ResultState = 0;
            HuAudSeqFadeOut(40);
            return;
        }
        return;
    case 2:
        castAways_ResultMain();
        break;
    }
}

// Loads the models of the stage.
void castAways_StageInit(omObjData* obj) {
    s16 animNo;

    animNo = InitSprite(0x3F0002);
    castAways_BackAnim = animNo;
    castAways_BackSpr = InitEspriteSlot(animNo, 0, 1);
    espAttrSet(castAways_BackSpr, 0x4008);
    SetBasicSpritePos(castAways_BackSpr, 0xA0, 0x82);
    ShowBasicSprite(castAways_BackSpr);
    SetBasicSpriteSize(castAways_BackSpr, 2.0f, 2.0f);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    obj->model[0] = LoadFormFile(0x3F0000, 0x499);
    obj->model[3] = ModelRead(0x3F0001, 0x1499);
    HuTexSizeGet(castAways_WaterTexName, castAways_WaterTexSize);
    Hu3DModelVtxBufferCopy(obj->model[3]);
    obj->func_ptr = &castAways_StageMain;
}

extern u8 omAllPauseF;
extern f32 castAways_WaterScrollX;
extern char castAways_WaterObjName[];
extern f32 castAways_WaterScrollY;
void Hu3DModelObjTexScrollSet(s16 model, f32 u, f32 v, u16 w, u16 h, char *name, u8 reset);

void castAways_StageMain(omObjData *obj) {
    if ((u16)omPauseChk() + omAllPauseF == 0) {
        castAways_WaterScrollX += 0.4f;
    }
    Hu3DModelObjTexScrollSet(obj->model[3], castAways_WaterScrollX, castAways_WaterScrollY, castAways_WaterTexSize[0], castAways_WaterTexSize[1], castAways_WaterObjName, 1);
}

typedef struct { u16 no; u16 interval; u16 itemMax; s16 coinModel[16]; s16 chestModel[8]; s16 coinSpr[24]; s8 coinUsedF[16]; s8 chestUsedF[10]; f32 speed; s16 itemNum; s16 wait; f32 startX; f32 posZ; f32 posY; s32 waveAngle; } LaneWork;
extern s16 castAways_ChestModel;

// One of the three lanes with its coins and chests.
void castAways_LaneInit(omObjData *obj, u16 laneNo) {
    LaneWork *work;
    s16 spr;
    s32 i;

    work = obj->data = HuMemAllocTag(0x98, 0x7918);
    work->no = laneNo;
    work->interval = castAways_LaneTbl[laneNo].interval;
    work->itemMax = castAways_LaneTbl[laneNo].itemMax;
    work->speed = castAways_LaneTbl[laneNo].speed;
    work->itemNum = 0;
    work->wait = rand8() % 20;
    work->startX = castAways_LaneTbl[laneNo].startX;
    work->posY = -25.0f;
    work->posZ = castAways_LaneTbl[laneNo].posZ;
    work->waveAngle = 0;
    for (i = 0; i < work->itemMax; i++) {
        spr = HmfSprModelCreate((void *) -1, 0x68D, 8);
        HmfSprData[spr].texture = castAways_ItemAnim[0];
        HmfModelObjAttrSet(HmfSprData[spr].model, 0x40000000, 0x40000000);
        work->coinModel[i] = HmfSprData[spr].model;
        work->coinSpr[i] = spr;
        work->coinUsedF[i] = 0;
    }
    for (i = 0; i < work->itemMax; i++) {
        work->chestModel[i] = Hu3DModelLink(castAways_ChestModel);
        work->chestUsedF[i] = 0;
        Hu3DModelScaleSet(work->chestModel[i], 1.5f, 1.5f, 1.5f);
        Hu3DMotionAttrChange(work->chestModel[i], 1, 1);
    }
}

// usedF[0] = coins and bags, usedF[2] = treasure chests.
typedef struct { char pad_00[4]; u16 itemMax; char pad_06[0x60]; u8 usedF[3][8]; } LaneUsedWork;

// Number of a model that is free, or -1.
s16 castAways_LaneModelGet(LaneUsedWork *lane, u8 kind) {
    s32 i;

    for (i = 0; i < lane->itemMax; i++) {
        if (lane->usedF[kind][i] == 0) {
            lane->usedF[kind][i] = 1;
            return i;
        }
    }
    return -1;
}

void castAways_Lane0Init(omObjData* obj) {
    castAways_LaneInit(obj, 0);
    obj->func_ptr = &castAways_LaneMain;
}

void castAways_Lane1Init(omObjData* obj) {
    castAways_LaneInit(obj, 1);
    obj->func_ptr = &castAways_LaneMain;
}

void castAways_Lane2Init(omObjData* obj) {
    castAways_LaneInit(obj, 2);
    obj->func_ptr = &castAways_LaneMain;
}

typedef struct { s16 no; u16 interval; u16 itemMax; u16 model[3][8]; s16 coinSpr[0x25]; f32 speed; u16 itemNum; u16 wait; f32 startX; f32 posZ; f32 posY; f32 waveAngle; } LaneMainWork;
typedef struct { LaneMainWork *lane; s16 state; f32 speed; f32 waveAngle; char pad_10[0x24]; s16 kind; s16 modelNo; char pad_38[8]; } ItemInitWork;
extern u16 castAways_GameState;
void castAways_ItemMain(omObjData *arg0);
s16 castAways_ItemKindGet(u16 arg0);

// Lets new items float into the lane at random times.
void castAways_LaneMain(omObjData *obj) {
    LaneMainWork *work;
    ItemInitWork *item;
    s16 kind;
    s16 modelNo;

    if (castAways_GameState != 2) {
        work = obj->data;
        if (work->wait == 0) {
            if (work->itemNum != work->itemMax) {
                work->wait = rand8() % 20 + work->interval;
                obj = omAddObj(12, 1, 0, work->no, castAways_ItemMain);
                item = obj->data = HuMemAllocTag(sizeof(ItemInitWork), 0x7918);
                kind = castAways_ItemKindGet((u16) work->no);
                switch (kind) {
                case 0:
                    modelNo = castAways_LaneModelGet(work, 0);
                    HmfSprData[work->coinSpr[modelNo]].texture = castAways_ItemAnim[0];
                    HmfSprAttrChange(work->coinSpr[modelNo], 1, 0);
                    HmfSprFrameSet(work->coinSpr[modelNo], 0);
                    obj->model[0] = work->model[0][modelNo];
                    omSetTra(obj, work->startX, sindf(work->waveAngle) + work->posY, work->posZ);
                    omSetSca(obj, 4.0f, 4.0f, 4.0f);
                    break;
                case 1:
                    modelNo = castAways_LaneModelGet(work, 0);
                    HmfSprData[work->coinSpr[modelNo]].texture = castAways_ItemAnim[1];
                    HmfSprAttrChange(work->coinSpr[modelNo], 1, 0);
                    HmfSprFrameSet(work->coinSpr[modelNo], 0);
                    obj->model[0] = work->model[0][modelNo];
                    omSetTra(obj, work->startX, sindf(work->waveAngle) + work->posY, work->posZ);
                    omSetSca(obj, 4.0f, 4.0f, 4.0f);
                    break;
                case 2:
                    modelNo = castAways_LaneModelGet(work, (u8) kind);
                    obj->model[0] = work->model[kind][modelNo];
                    omSetTra(obj, work->startX, sindf(work->waveAngle) + work->posY + 30.0f, work->posZ + -150.0f);
                    omSetSca(obj, 1.5f, 1.5f, 1.5f);
                    break;
                }
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                item->state = 0;
                item->kind = kind;
                item->modelNo = modelNo;
                item->lane = work;
                item->speed = work->speed;
                item->waveAngle = work->waveAngle;
                work->itemNum++;
            }
        } else {
            work->wait--;
        }
        work->waveAngle += 45.0f;
        if (work->waveAngle >= 360.0f) {
            work->waveAngle -= 360.0f;
        }
    }
}

typedef struct { char pad_00[0x36]; s16 coinSpr[24]; s8 coinUsedF[16]; s8 chestUsedF[14]; u16 itemNum; } LaneItemWork;
typedef struct { omObjData *playerObj; s32 itemObj; u16 playerNo; } HookOwner;
typedef struct { u16 unk_00; u16 playerNo; char pad_04[0x140]; s16 seNo; } PlayerNoWork;
// state: 0 = floats, 1 = on the hook, 2 = flies to the player. kind: 0 = coin, 1 = bag of coins, 2 = treasure chest.
typedef struct {
    LaneItemWork *lane;
    u16 state;
    f32 speed;
    f32 waveAngle;
    s32 unk_10;
    f32 dist;
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 moveX;
    f32 moveY;
    f32 moveZ;
    u16 moveTime;
    u16 time;
    s16 kind;
    s16 modelNo;
    s32 unk_38;
    omObjData *hookObj;
} ItemWork;
typedef struct { s16 model; s16 spr; } FlashSpr;
extern FlashSpr castAways_CatchFlash[];
extern u16 castAways_CatchF;
void omVibrate(s16 player, s16 duration, s16 off, s16 on);

// Moves one thing in the water, also when it hangs on a hook.
void castAways_ItemMain(omObjData *obj) {
    Vec pos;
    Vec2f screen;
    ItemWork *work;
    LaneItemWork *lane;
    HookOwner *hook;
    PlayerNoWork *player;
    omObjData *playerObj;
    omObjData *hookObj;
    s16 model;
    s16 seNo;
    u8 goneF = 0;
    s32 request;

    if (castAways_GameState != 2) {
        work = obj->data;
        lane = work->lane;
        request = obj->signals;
        if (request != 0) {
            obj->signals = 0;
            switch (request) {
                case 1:
                    hook = work->hookObj->data;
                    work->state = 1;
                    switch (work->kind) {
                        case 0:
                            HmfSprAttrChange(lane->coinSpr[work->modelNo], 1, 1);
                            HmfSprFrameSet(lane->coinSpr[work->modelNo], 0);
                            break;
                        case 1:
                            HmfSprAttrChange(lane->coinSpr[work->modelNo], 1, 1);
                            HmfSprFrameSet(lane->coinSpr[work->modelNo], 0);
                            omVibrate(hook->playerNo, 2, 3, 10);
                            break;
                        case 2:
                            omVibrate(hook->playerNo, 20, 0, 20);
                            break;
                    }
                    break;
                case 2:
                    hook = work->hookObj->data;
                    playerObj = hook->playerObj;
                    player = playerObj->data;
                    work->state = 2;
                    work->unk_10 = 0;
                    work->dist = kmc_sqrtf((playerObj->trans.x - obj->trans.x) * (playerObj->trans.x - obj->trans.x) + (playerObj->trans.y - obj->trans.y) * (playerObj->trans.y - obj->trans.y) + (playerObj->trans.z - obj->trans.z) * (playerObj->trans.z - obj->trans.z));
                    work->startX = obj->trans.x;
                    work->startY = obj->trans.y;
                    work->startZ = obj->trans.z;
                    work->moveX = (playerObj->trans.x - obj->trans.x) / 5.0f;
                    if (work->kind != 2) {
                        work->moveY = (playerObj->trans.y + 250.0f - obj->trans.y) / 5.0f;
                    } else {
                        work->moveY = (playerObj->trans.y + 350.0f - obj->trans.y) / 5.0f;
                    }
                    work->moveZ = (playerObj->trans.z - obj->trans.z) / 5.0f;
                    work->moveTime = 5;
                    work->time = 25;
                    if (work->kind != 2) {
                        HmfSprAttrChange(lane->coinSpr[work->modelNo], 1, 0);
                    }
                    if (work->kind == 1) {
                        GwPlayer[player->playerNo].coins_mg += 5;
                    } else if (work->kind == 2) {
                        GwPlayer[player->playerNo].coins_mg += 10;
                    } else {
                        GwPlayer[player->playerNo].coins_mg += 1;
                    }
                    break;
            }
        }
        switch (work->state) {
            case 0:
                work->waveAngle += 20.0f;
                if (work->waveAngle >= 360.0f) {
                    work->waveAngle -= 360.0f;
                }
                pos.x = obj->trans.x;
                pos.y = obj->trans.y;
                pos.z = obj->trans.z;
                pos.x += work->speed;
                pos.y += sindf(work->waveAngle);
                Convert3DTo2D(0, &pos, &screen);
                if (work->speed >= 0.0f) {
                    if (screen.x >= 340.0f) {
                        goneF = 1;
                    }
                } else {
                    if (screen.x <= -20.0f) {
                        goneF = 1;
                    }
                }
                if (goneF == 0) {
                    omSetTra(obj, pos.x, pos.y, pos.z);
                } else {
                    lane->itemNum--;
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    switch (work->kind) {
                        case 0:
                            lane->coinUsedF[work->modelNo] = 0;
                            break;
                        case 1:
                            lane->coinUsedF[work->modelNo] = 0;
                            break;
                        case 2:
                            lane->chestUsedF[work->modelNo] = 0;
                            break;
                    }
                    omDelObj(obj);
                }
                break;
            case 1:
                hookObj = work->hookObj;
                if (work->kind != 2) {
                    omSetTra(obj, obj->trans.x, hookObj->trans.y, hookObj->trans.z - 40.0f);
                } else {
                    omSetTra(obj, obj->trans.x, hookObj->trans.y, hookObj->trans.z - 40.0f + -150.0f);
                }
                break;
            case 2:
                hook = work->hookObj->data;
                playerObj = hook->playerObj;
                player = playerObj->data;
                if (work->moveTime != 0) {
                    omSetTra(obj, obj->trans.x + work->moveX, obj->trans.y + work->moveY, obj->trans.z + work->moveZ);
                    work->moveTime--;
                }
                if (--work->time == 0) {
                    lane->itemNum--;
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    switch (work->kind) {
                        case 0:
                            lane->coinUsedF[work->modelNo] = 0;
                            break;
                        case 1:
                            lane->coinUsedF[work->modelNo] = 0;
                            break;
                        case 2:
                            lane->chestUsedF[work->modelNo] = 0;
                            break;
                    }
                    model = castAways_CatchFlash[hook->playerNo].model;
                    if (work->kind != 2) {
                        Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
                    } else {
                        Hu3DModelPosSet(model, obj->trans.x, obj->trans.y - 100.0f, obj->trans.z);
                    }
                    Hu3DModelScaleSet(model, 8.0f, 8.0f, 8.0f);
                    Hu3DModelAttrChange(model, 4, 0);
                    HmfSprFrameSet(castAways_CatchFlash[hook->playerNo].spr, 0);
                    castAways_CatchF = 1;
                    if (work->kind == 1) {
                        seNo = 265;
                    } else if (work->kind == 2) {
                        seNo = 406;
                    } else {
                        seNo = 252;
                    }
                    player->seNo = HuAudFXPlayPlayerChecked(seNo, player->playerNo);
                    omDelObj(obj);
                }
                break;
        }
    }
}

typedef struct {
    s16 placeNo; s16 playerNo; s16 power; s16 state; omObjData *hookObj; s16 powerOld; s16 samePowerNum; char pad_10[4]; u16 pointNum; char pad_16[0x10];
    u16 castMot1; u16 castMot2; u16 castMot3; u16 swingMot; char pad_2E[6]; s32 line; Vec point[21]; s32 swingBake; s32 reelBake; omObjData *bakeObj;
    s16 bakeEndF; s16 catchNum; char pad_144[2]; s16 seFlag; char pad_148[2]; s16 distNo; s16 swingDir; s16 swingEndF; f32 comChance; f32 comReleaseWait; char pad_158[4];
} PlayerInitWork;
typedef struct { omObjData *playerObj; omObjData *itemObj; s16 playerNo; s16 state; char pad_0C[0x2C]; } HookInitWork;
extern const char castAways_HandHookName[];
extern u16 castAways_SplashAnim;
extern u16 castAways_Splash2Anim;
s32 Hu3DMotionBake(s16, s32);
void Hu3DMotionBakeSet(s16, s32, s32);
void MgModelVtxBufCopy(s16 model);
s32 Hu3DMotionCreate(void *data, s32 flags);
s32 castAways_CreateLineModel(s32, s32, s32);

void castAways_HookMain(omObjData *arg0);
extern u16 castAways_FlashAnim;
typedef struct { s16 model; s16 spr; } SplashSpr;
extern SplashSpr castAways_LureSplash[];
extern SplashSpr castAways_LureSplash2[];
void castAways_PlayerMain(omObjData *arg0);
// Creates a player at a random place, with the rod, the lure and the line.
void castAways_PlayerInit(omObjData *obj, s32 playerNo) {
    omObjData **objs = omGetGroupMemberList(4);
    PlayerInitWork *work;
    HookInitWork *hook;
    omObjData *hookObj;
    u8 placeNo;
    s16 spr;
    s32 dir;
    s32 i;

    if (castAways_PlaceUsedNum == 3) {
        for (i = 0; i < 4; i++) {
            if (castAways_PlaceUsedF[i] == 0) {
                placeNo = i;
                break;
            }
        }
    } else {
        do {
            placeNo = rand8() & 3;
        } while (castAways_PlaceUsedF[placeNo] != 0);
    }
    castAways_PlaceUsedF[placeNo] = 1;
    work = obj->data = HuMemAllocTag(sizeof(PlayerInitWork), 31000);
    work->placeNo = placeNo;
    work->playerNo = playerNo;
    work->state = 1;
    work->power = 0;
    work->powerOld = 0;
    work->samePowerNum = 0;
    work->catchNum = 0;
    work->bakeEndF = 0;
    work->bakeObj = NULL;
    work->distNo = -1;
    work->swingDir = 0;
    work->swingEndF = 0;
    for (i = 0; i < 4; i++) {
        obj->work[i] = 0;
    }
    work->seFlag = 0;
    dir = CharFileNoTbl[(s8) GwPlayer[playerNo].character].motionDir;
    obj->model[0] = LoadFormFile(dir | CharFileNoTbl[(s8) GwPlayer[playerNo].character].model[0], 0x20699);
    omSetTra(obj, castAways_PlayerPosTbl[placeNo].x, castAways_PlayerPosTbl[placeNo].y, castAways_PlayerPosTbl[placeNo].z);
    omSetRot(obj, 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->model[2] = LoadFormFile(0x3F0003, 0x499);
    obj->model[3] = LoadFormFile(0x3F0004, 0x499);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelHookSet(obj->model[2], obj->model[0], castAways_HandHookName);
    obj->motion[11] = obj->model[3];
    MotionRead(obj, 8, 0x3F0005);
    MotionRead(obj, 9, 0x3F0006);
    MotionRead(obj, 10, 0x3F0007);
    work->castMot1 = HmfModelData[obj->motion[8]].motionNo;
    work->castMot2 = HmfModelData[obj->motion[9]].motionNo;
    work->castMot3 = HmfModelData[obj->motion[10]].motionNo;
    work->swingMot = HmfModelData[obj->motion[11]].motionNo;
    Hu3DModelRotSet(obj->model[3], 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DMotionAttrChange(obj->model[3], 1, 1);
    MotionRead(obj, 0, dir | 1);
    MotionRead(obj, 6, dir | 0x32);
    MotionRead(obj, 7, dir | 0x34);
    MotionRead(obj, 12, dir | 0xF);
    MotionRead(obj, 13, dir | 0x10);
    obj->motion[14] = Hu3DMotionCreate(DataRead(dir), 24);
    hookObj = omAddObj(10, 1, 0, -1, castAways_HookMain);
    hook = hookObj->data = HuMemAllocTag(sizeof(HookInitWork), 31000);
    hook->playerObj = obj;
    hook->playerNo = playerNo;
    hook->itemObj = NULL;
    hook->state = 0;
    if (playerNo == 0) {
        hookObj->model[0] = LoadFormFile(0x3F0008, 0x899);
    } else {
        hookObj->model[0] = Hu3DModelLink(((PlayerInitWork *) objs[0]->data)->hookObj->model[0]);
    }
    Hu3DModelHookSet(hookObj->model[0], obj->model[3], castAways_LongRodLine);
    Hu3DModelAttrChange(hookObj->model[0], 0x4000, 0x4000);
    omSetTra(hookObj, obj->trans.x, obj->trans.y + 145.0f, obj->trans.z);
    omSetRot(hookObj, 45.0f, 180.0f, 0.0f);
    work->hookObj = hookObj;
    work->pointNum = 1;
    work->line = castAways_CreateLineModel(255, 255, 255);
    for (i = 0; i < work->pointNum + 1; i++) {
        work->point[i].x = obj->trans.x;
        work->point[i].y = obj->trans.y + 145.0f;
        work->point[i].z = obj->trans.z;
    }
    obj->model[1] = ModelRead2(6, 0x689);
    MgModelVtxBufCopy(obj->model[1]);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    spr = HmfSprModelCreate((void *) -1, 6797, 8);
    HmfSprData[spr].texture = castAways_FlashAnim;
    HmfModelObjAttrSet(HmfSprData[spr].model, 0x40000000, 0x40000000);
    castAways_CatchFlash[playerNo].model = HmfSprData[spr].model;
    castAways_CatchFlash[playerNo].spr = spr;
    HmfSprAttrChange(spr, 4, 4);
    HmfSprAlphaSet(spr, 255);
    HmfSprColorSet(spr, 255, 255, 190);
    spr = HmfSprModelCreate((void *) -1, 6797, 8);
    HmfSprData[spr].texture = castAways_SplashAnim;
    HmfModelObjAttrSet(HmfSprData[spr].model, 0x40000000, 0x40000000);
    castAways_LureSplash[playerNo].model = HmfSprData[spr].model;
    castAways_LureSplash[playerNo].spr = spr;
    HmfSprAttrChange(spr, 4, 4);
    spr = HmfSprModelCreate((void *) -1, 6797, 8);
    HmfSprData[spr].texture = castAways_Splash2Anim;
    HmfModelObjAttrSet(HmfSprData[spr].model, 0x40000000, 0x40000000);
    castAways_LureSplash2[playerNo].model = HmfSprData[spr].model;
    castAways_LureSplash2[playerNo].spr = spr;
    HmfSprAttrChange(spr, 4, 4);
    MotionRead(obj, 1, dir | 0x30);
    MotionRead(obj, 2, dir | 0x9C);
    MotionRead(obj, 3, dir | 0x9B);
    MotionRead(obj, 4, dir | 0x9A);
    MotionRead(obj, 5, dir | 0x31);
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    work->swingBake = Hu3DMotionBake(obj->model[0], 2);
    Hu3DMotionCopy(obj->model[0], obj->motion[5]);
    work->reelBake = Hu3DMotionBake(obj->model[0], 2);
    Hu3DMotionBakeSet(obj->model[0], work->swingBake, 0);
    Hu3DModelKill(obj->motion[1]);
    Hu3DModelKill(obj->motion[5]);
    switch (GwPlayer[playerNo].cpu_difficulty) {
        case 0:
            work->comChance = 10.0f;
            work->comReleaseWait = 30.0f;
            break;
        case 1:
            work->comChance = 6.0f;
            work->comReleaseWait = 20.0f;
            break;
        case 2:
            work->comChance = 4.0f;
            work->comReleaseWait = 10.0f;
            break;
        case 3:
            work->comChance = 0.0f;
            work->comReleaseWait = 5.0f;
            break;
    }
    obj->func_ptr = castAways_PlayerMain;
}

void castAways_Player0Init(omObjData* obj) {
    castAways_PlayerInit(obj, 0);
}

void castAways_Player1Init(omObjData* obj) {
    castAways_PlayerInit(obj, 1);
}

void castAways_Player2Init(omObjData* obj) {
    castAways_PlayerInit(obj, 2);
}

void castAways_Player3Init(omObjData* obj) {
    castAways_PlayerInit(obj, 3);
}

// state: 1 = waits, 2 = swings the rod back, 4 = stick released, 8 = has cast, 16 = lure is back, 32 = pleased or sad.
// seFlag: 1 = cast sound, 2 = reel sound.
typedef struct {
    char pad_00[2];
    u16 playerNo;
    s16 power;
    u16 state;
    omObjData *hookObj;
    u16 powerOld;
    u16 samePowerNum;
    s16 resultMot;
    u8 lineState;
    char pad_13[0x19];
    s16 swingMot;
    char pad_2E[0xA];
    Vec3f point[16];
    char pad_F8[0x3C];
    s32 swingBake;
    s32 reelBake;
    omObjData *bakeObj;
    char pad_140[2];
    u16 catchNum;
    s16 seNo;
    u16 seFlag;
    u16 reelPower;
    s16 distNo;
    s16 swingDir;
    u16 swingEndF;
} PlayerWork;
typedef struct { char pad_00[0xA]; u16 state; u16 lane; char pad_0E[4]; u16 pointWait; f32 goalZ; f32 startSpeed; } HookCastWork;
extern s16 castAways_CastSe;
extern u16 MgStickRotateLastTime[];
s16 castAways_StickPowerGet(s8 arg0, s8 arg1);
void castAways_RodSwing(omObjData *);
void castAways_BakeMotionSet(omObjData *arg0, s16 arg1, s32 arg2, f32 arg3, f32 arg4, s16 arg5, s32 arg6);
f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);
s16 MgStickRotateGet(s16 index, s16 limit, s8 x, s8 y);

extern s8 ContStkY[4];
int abs(int);

// Runs one player in every frame.
void castAways_PlayerMain(omObjData *obj) {
    s8 stickX;
    s8 stickY;
    s8 reelF = 0;
    PlayerWork *work;
    HookCastWork *hook;
    s16 port;
    s32 signal;
    s32 i;
    s16 turnNum;
    s16 power;
    f32 time;

    if (castAways_GameState == 1) {
        work = obj->data;
        hook = work->hookObj->data;
        port = GwPlayer[work->playerNo].port;
        signal = obj->signals;
        if (signal != 0) {
            obj->signals = 0;
            switch (signal) {
                case 1:
                    work->state = 16;
                    work->resultMot = 7;
                    work->seFlag &= ~1;
                    break;
                case 2:
                    work->state = 16;
                    work->seFlag &= ~1;
                    work->resultMot = 6;
                    work->catchNum++;
                    break;
            }
        }
        if (work->state == 16) {
            HmfModelData[obj->motion[11]].motionNo = work->swingMot;
            if (work->bakeObj != NULL) {
                omDelObj(work->bakeObj);
                work->bakeObj = NULL;
            }
            work->state = 32;
            work->samePowerNum = 0;
            work->powerOld = 0;
            work->power = 0;
            Hu3DModelAttrChange(obj->model[2], 4, 0);
            Hu3DModelAttrChange(obj->model[3], 4, 4);
            Hu3DModelHookSet(work->hookObj->model[0], obj->model[2], castAways_ShortRodLine);
            Hu3DModelAttrChange(work->hookObj->model[0], 0x4000, 0x4000);
            Hu3DMotionCopy(obj->model[0], obj->motion[work->resultMot]);
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            Hu3DModelAttrChange(obj->model[2], 0x4000, 0x4000);
        }
        if (work->state == 32) {
            time = Hu3DMotionTimeGet(obj->model[0]);
            if (time >= Hu3DModelMotionMaxTimeGet(obj->model[0])) {
                work->state = 1;
                Hu3DMotionBakeSet(obj->model[0], work->swingBake, 0);
                Hu3DMotionAttrChange(obj->model[0], 3, 3);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                Hu3DModelAttrChange(obj->model[2], 0x4000, 0);
                Hu3DModelAttrChange(obj->model[3], 4, 0);
                Hu3DModelHookSet(work->hookObj->model[0], obj->model[3], castAways_LongRodLine);
                Hu3DMotionAttrChange(obj->model[3], 1, 1);
                Hu3DMotionTimeSet(obj->model[3], 0.0f);
            }
        }
        if (!(GwPlayer[work->playerNo].flags & 1)) {
            stickX = ContStkX[port];
            stickY = ContStkY[port];
            turnNum = abs(MgStickRotateGet(work->playerNo, 15, ContStkX[port], ContStkY[port]));
            if (turnNum == 2) {
                reelF = 1;
                work->reelPower = MgStickRotateLastTime[work->playerNo];
            } else if (turnNum == 0 && hook->state == 2 && work->state == 8 && (work->seFlag & 2)) {
                HuAudFXStop(work->seNo);
                work->seFlag &= ~2;
            }
        } else {
            castAways_ComMain(obj, &stickX, &stickY, &reelF);
        }
        power = castAways_StickPowerGet(stickX, stickY);
        if (power != 0) {
            if (work->state == 1 || work->state == 2) {
                work->state = 2;
                if (work->power < power) {
                    work->power = power;
                }
                if (power == work->powerOld) {
                    if (++work->samePowerNum == 2) {
                        work->samePowerNum = 0;
                        work->power = power;
                    }
                } else {
                    work->samePowerNum = 0;
                }
                work->powerOld = power;
                castAways_RodSwing(obj);
            }
        } else if (work->state == 2) {
            work->state = 4;
        }
        if (work->state == 4) {
            if (work->swingEndF == 0) {
                castAways_RodSwing(obj);
            } else {
                work->state = 8;
            }
        }
        if (work->state == 8) {
            if (work->swingEndF == 1) {
                work->swingEndF = 0;
                work->powerOld = 0;
                work->lineState = 1;
                hook = work->hookObj->data;
                hook->pointWait = 3;
                hook->lane = work->distNo;
                switch (work->distNo) {
                    case 0:
                        hook->goalZ = 1800.0f;
                        hook->startSpeed = -6.0f;
                        castAways_CastSe = 785;
                        break;
                    case 1:
                        hook->goalZ = 1050.0f;
                        hook->startSpeed = -7.0f;
                        castAways_CastSe = 784;
                        break;
                    case 2:
                        hook->goalZ = 300.0f;
                        hook->startSpeed = -8.0f;
                        castAways_CastSe = 783;
                        break;
                }
                Hu3DMotionCopy(obj->model[0], obj->motion[work->distNo + 2]);
                Hu3DMotionCopy(obj->model[3], obj->motion[10 - work->distNo]);
                Hu3DMotionAttrChange(obj->model[0], 1, 0);
                omDelObj(work->bakeObj);
                work->bakeObj = NULL;
                work->distNo = -1;
            }
            if (Hu3DMotionTimeGet(obj->model[0]) >= 10.0f && hook->state == 0) {
                if (!(work->seFlag & 1)) {
                    work->seNo = HuAudFXPlayPlayerChecked(castAways_CastSe, work->playerNo);
                    work->seFlag |= 1;
                }
                omSetObjFlagBit(work->hookObj, 1);
                Hu3DModelAttrChange(work->hookObj->model[0], 0x4000, 0);
                omSetTra(work->hookObj, obj->trans.x + 15.0f, obj->trans.y + 145.0f, obj->trans.z + -125.0f);
                for (i = 0; i < 2; i++) {
                    work->point[i].x = work->hookObj->trans.x;
                    work->point[i].y = work->hookObj->trans.y;
                    work->point[i].z = work->hookObj->trans.z;
                }
            }
        }
        if (reelF == 1) {
            omSetObjFlagBit(work->hookObj, 2);
            if (hook->state == 2 && work->state == 8) {
                castAways_BakeMotionSet(obj, obj->model[0], work->reelBake, 0.0f, 1.0f, 2, 5);
                if (!(work->seFlag & 2)) {
                    work->seNo = HuAudFXPlayPlayerChecked(786, work->playerNo);
                    work->seFlag |= 2;
                }
            }
        }
    }
}

// lineState: 2 = the lure falls, 4 = the line hangs down fully.
typedef struct { char pad_00[2]; s16 playerNo; char pad_04[0xE]; u8 lineState; char pad_13; u16 pointNum; char pad_16[0x1E]; s16 *line; Vec3f point[16]; char pad_F8[0x4C]; s16 seNo; u16 seFlag; s16 reelPower; } PlayerLineWork;
// state: 0 = at the rod, 1 = flies, 8 = reaches the lane, 16 = sinks, 2 = in the water, 4 = is pulled in.
typedef struct { omObjData *playerObj; omObjData *itemObj; u16 playerNo; u16 state; u16 lane; u16 reelNum; u16 time; u16 pointWait; f32 goalZ; f32 startSpeed; f32 speedZ; f32 speedY; f32 startZ; f32 startY; f32 gravity; f32 slope; f32 slopeZ; } HookWork;
typedef struct { char pad_00[0x34]; s16 kind; char pad_36[6]; omObjData *hookObj; } ItemHookWork;
s32 castAways_DrawLine(s16 *, Vec3f *, u16);
u16 castAways_ItemHitCheck(f32 arg0, f32 arg1, f32 arg2, u16 arg3, f32 arg4, f32 arg5, f32 arg6);
void HuAudFXPitchSet(s32 channel, s32 pitch);
void castAways_LinePointSet(omObjData *arg0, PlayerLineWork *arg1, HookWork *arg2);
void castAways_LineSag(PlayerLineWork *arg0, f32 arg1);

// Moves the lure: flight, hit of an item, and the way back while the player turns the stick.
void castAways_HookMain(omObjData *hookObj) {
    HookWork *hook;
    PlayerLineWork *player;
    ItemHookWork *item;
    omObjData **list;
    u8 reelF = 0;
    s32 signal;
    s32 i;
    s16 model;

    if (castAways_GameState != 1) {
        return;
    }
    hook = hookObj->data;
    player = hook->playerObj->data;
    signal = hookObj->signals;
    if (signal != 0) {
        hookObj->signals = 0;
        switch (signal) {
            case 1:
                if (hook->state == 0) {
                    f32 half;

                    hook->state = 1;
                    hook->time = 0;
                    half = fabsf(hookObj->trans.z - hook->goalZ) / 2.0f;
                    hook->startZ = hookObj->trans.z;
                    hook->startY = hookObj->trans.y;
                    hook->speedZ = fabsf(2.0f * half / 45.0f);
                    hook->speedY = hook->startSpeed;
                    hook->gravity = fabsf(2.0f * hook->speedY / 41.0f);
                    Hu3DModelAttrChange(player->line[0], 4, 0);
                    player->seNo = HuAudFXPlayPlayerChecked(0x314, player->playerNo);
                }
                break;
            case 2:
                reelF = 1;
                break;
        }
    }
    switch (hook->state) {
        case 0:
            break;
        case 1: {
            f32 y;
            f32 z;

            z = hookObj->trans.z - hook->speedZ;
            y = hookObj->trans.y - fabs(hook->speedY) * hook->speedY;
            hook->speedY += hook->gravity;
            if (hook->speedY >= 0.0f) {
                player->lineState = 2;
            }
            omSetTra(hookObj, hookObj->trans.x, y, z);
            if (++hook->time == 45) {
                hook->state = 8;
            }
            castAways_LinePointSet(hookObj, player, hook);
            break;
        }
        case 8:
            list = omGetGroupMemberList(hook->lane);
            for (i = 0; i < townCameraPos[hook->lane].max; i++) {
                omObjData *obj;
                f32 x;
                f32 y;
                f32 z;

                obj = list[i];
                if (obj == NULL) {
                    continue;
                }
                item = obj->data;
                x = obj->trans.x;
                if (item->kind != 2) {
                    y = obj->trans.y;
                    z = obj->trans.z;
                } else {
                    y = list[i]->trans.y - 30.0f;
                    z = list[i]->trans.z - -150.0f;
                }
                if (castAways_ItemHitCheck(hookObj->trans.x, hookObj->trans.y + 8.0f, hookObj->trans.z, item->kind, x, y, z) == 1) {
                    player->seNo = HuAudFXPlayPlayerChecked(0x315, player->playerNo);
                    omSetObjFlagBit(list[i], 1);
                    hook->itemObj = list[i];
                    ((ItemHookWork *) list[i]->data)->hookObj = hookObj;
                    hook->state = 2;
                    item = hook->itemObj->data;
                    hook->reelNum = castAways_ReelNumTbl[hook->lane][item->kind];
                    hook->speedZ = (hook->startZ - hookObj->trans.z) / hook->reelNum / 5.0f;
                    hook->speedY = (hook->startY - hookObj->trans.y) / hook->reelNum / 5.0f;
                    hook->slope = 0.0f;
                    hook->slopeZ = 0.0f;
                    hookObj->work[0] = 0;
                    hookObj->trans.y = 0.0f;
                    model = castAways_LureSplash[hook->playerNo].model;
                    if (item->kind != 2) {
                        Hu3DModelPosSet(model, list[i]->trans.x, -80.0f, list[i]->trans.z + 48.0f);
                    } else {
                        Hu3DModelPosSet(model, list[i]->trans.x, -80.0f, list[i]->trans.z + 48.0f + 50.0f);
                    }
                    Hu3DModelScaleSet(model, 8.5f, 8.5f, 8.5f);
                    Hu3DModelAttrChange(model, 4, 0);
                    HmfSprFrameSet(castAways_LureSplash[hook->playerNo].spr, 0);
                    break;
                }
            }
            if (hook->state != 2) {
                f32 y;
                f32 z;

                z = hookObj->trans.z - hook->speedZ;
                y = hookObj->trans.y - fabs(hook->speedY) * hook->speedY;
                hook->speedY += hook->gravity;
                if (hook->speedY >= 0.0f) {
                    player->lineState = 2;
                }
                omSetTra(hookObj, hookObj->trans.x, y, z);
                hook->state = 16;
            }
            castAways_LinePointSet(hookObj, player, hook);
            break;
        case 16:
            if (hookObj->trans.y < 0.0f) {
                player->seNo = HuAudFXPlayPlayerChecked(0x313, player->playerNo);
                model = castAways_LureSplash[hook->playerNo].model;
                Hu3DModelPosSet(model, hookObj->trans.x, -80.0f, hookObj->trans.z + 32.0f);
                Hu3DModelScaleSet(model, 8.5f, 8.5f, 8.5f);
                Hu3DModelAttrChange(model, 4, 0);
                HmfSprFrameSet(castAways_LureSplash[hook->playerNo].spr, 0);
                model = castAways_LureSplash2[hook->playerNo].model;
                Hu3DModelPosSet(model, hookObj->trans.x, 0.0f, hookObj->trans.z);
                Hu3DModelScaleSet(model, 6.0f, 6.0f, 6.0f);
                Hu3DModelAttrChange(model, 4, 0);
                HmfSprFrameSet(castAways_LureSplash2[hook->playerNo].spr, 0);
            }
            if (hookObj->trans.y <= -100.0f) {
                omSetTra(hookObj, hookObj->trans.x, -100.0f, hookObj->trans.z);
                player->point[player->pointNum].x = hookObj->trans.x;
                player->point[player->pointNum].y = hookObj->trans.y;
                player->point[player->pointNum].z = hookObj->trans.z;
                hook->state = 2;
                hook->reelNum = castAways_ReelNumEmpty[hook->lane];
                hook->speedZ = (hook->startZ - hookObj->trans.z) / hook->reelNum / 5.0f;
                hook->speedY = (hook->startY - hookObj->trans.y) / hook->reelNum / 5.0f;
                hookObj->work[0] = 0;
                hook->slopeZ = player->point[4].z;
                hook->slope = hookObj->trans.y / (hookObj->trans.z - hook->slopeZ);
            } else {
                f32 y;
                f32 z;

                z = hookObj->trans.z - hook->speedZ;
                y = hookObj->trans.y - fabs(hook->speedY) * hook->speedY;
                hook->speedY += hook->gravity;
                if (hook->speedY >= 0.0f) {
                    player->lineState = 2;
                }
                if (y < -100.0f) {
                    y = -100.0f;
                }
                omSetTra(hookObj, hookObj->trans.x, y, z);
                castAways_LinePointSet(hookObj, player, hook);
            }
            break;
        case 2:
            hook->time = 0;
            hook->pointWait = 3;
            if (reelF) {
                hook->state = 4;
            }
            break;
    }
    if (hook->state == 4) {
        if (reelF) {
            HuAudFXPitchSet(player->seNo, (s16) ((56 - player->reelPower) * 42 - 1200));
        }
        if (player->lineState == 4) {
            f32 y;
            f32 z;

            z = hookObj->trans.z + hook->speedZ;
            if (player->pointNum >= 4) {
                f32 depth = z - hook->slopeZ;
                y = depth * hook->slope;
            } else {
                y = hookObj->trans.y;
            }
            omSetTra(hookObj, hookObj->trans.x, y, z);
            player->point[player->pointNum].x = hookObj->trans.x;
            player->point[player->pointNum].y = hookObj->trans.y;
            player->point[player->pointNum].z = hookObj->trans.z;
            if (player->pointNum >= 2 && player->point[player->pointNum].z > player->point[player->pointNum - 1].z) {
                player->pointNum--;
                player->point[player->pointNum].x = hookObj->trans.x;
                player->point[player->pointNum].y = hookObj->trans.y;
                player->point[player->pointNum].z = hookObj->trans.z;
                if (player->pointNum == 3) {
                    hook->slope = 0.0f;
                }
            }
            if (++hook->time == 5) {
                hook->state = 2;
                hookObj->work[0]++;
                if (hookObj->work[0] == hook->reelNum) {
                    hook->state = 0;
                    Hu3DModelAttrChange(player->line[0], 4, 4);
                    player->lineState = 1;
                    player->pointNum = 1;
                    player->seFlag &= ~2;
                    if (hook->itemObj != NULL) {
                        omSetObjFlagBit(hook->itemObj, 2);
                        hook->itemObj = NULL;
                        omSetObjFlagBit(hook->playerObj, 2);
                        HuAudFXStop(player->seNo);
                        player->seFlag &= ~2;
                        player->seNo = HuAudFXPlayPlayerChecked(0x313, player->playerNo);
                    } else {
                        HuAudFXStop(player->seNo);
                        player->seFlag &= ~2;
                        omSetObjFlagBit(hook->playerObj, 1);
                    }
                }
            }
        } else {
            castAways_LineSag(player, 20.0f);
        }
    }
    if (hook->state != 0) {
        if (player->lineState == 2) {
            castAways_LineSag(player, 7.0f);
        } else if (player->lineState == 1) {
            castAways_LineSag(player, 7.0f);
        } else {
            castAways_LineSag(player, 1.0f);
        }
        castAways_DrawLine(player->line, player->point, player->pointNum + 1);
    }
}

// Puts the end of the line at the lure, with a new point every three frames.
void castAways_LinePointSet(omObjData *obj, PlayerLineWork *player, HookWork *hook) {
    if (--hook->pointWait == 0) {
        hook->pointWait = 3;
        player->pointNum++;
    }
    player->point[player->pointNum].x = obj->trans.x;
    player->point[player->pointNum].y = obj->trans.y;
    player->point[player->pointNum].z = obj->trans.z;
}

// Lets the points of the line sink until the line hangs down.
void castAways_LineSag(PlayerLineWork *player, f32 speed) {
    f32 ratio = 0.6f;
    s32 i;
    u16 moved = 0;
    f32 top;
    f32 slope;
    f32 limit;
    u16 last;
    for (i = 1; i < player->pointNum; i++) {
        player->point[i].y -= speed;
        if (i == 4) {
            if (player->point[4].y < 0.0f) {
                player->point[4].y = 0.0f;
                moved++;
            }
        } else if (i >= 5) {
            top = player->point[4].y;
            if (top > 0.0f) {
                top = 0.0f;
            }
            if (player->point[player->pointNum].y == 0.0f && top == 0.0f) {
                limit = 0.0f;
            } else {
                slope = top - player->point[player->pointNum].y;
                slope /= (player->point[player->pointNum].z - player->point[4].z);
                limit = fabs(player->point[4].z - player->point[i].z) * slope;
            }
            if (player->point[i].y <= limit && player->point[i].y <= 0.0f) {
                player->point[i].y = limit;
                moved++;
            }
        } else {
            last = 3;
            if (player->pointNum < 3) {
                last = player->pointNum;
            }
            if (i > 0) {
                if (player->pointNum >= 4) {
                    limit = ratio * player->point[0].y;
                    ratio -= 0.25f - i * 0.01f;
                    if (player->point[i].y < limit) {
                        player->point[i].y = limit;
                        moved++;
                    }
                } else {
                    limit = player->point[0].y - player->point[last].y;
                    slope = limit / (player->point[0].z - player->point[last].z);
                    ratio -= 0.25f - i * 0.01f;
                    if (player->point[i].y < slope * player->point[i].z) {
                        player->point[i].y = slope * (player->point[i].z - player->point[0].z) + player->point[0].y;
                        moved++;
                    }
                }
            }
        }
    }
    if (moved == player->pointNum - 1 && player->pointNum != 1) {
        player->lineState = 4;
    }
}

extern u16 castAways_OpeningState;
extern u16 castAways_BackSpr;
extern u16 castAways_TimeLeft;
extern s16 castAways_OpeningSe;
extern Vec3f castAways_CameraAt;
extern Vec3f castAways_CameraPos;

// Moves the camera from the river to the players, then shows the start message.
void castAways_OpeningMain(void) {
    Vec3f pos;
    Vec2f pos2D;

    switch (castAways_OpeningState) {
        case 0:
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = -2300.0f;
            Convert3DTo2D(0, &pos, &pos2D);
            SetBasicSpritePos(castAways_BackSpr, 160, pos2D.y + 120.0f + 10.0f - 68.0f);
            if (castAways_OpeningTime > 30) {
                castAways_CameraPos.z += 44.533333f;
                castAways_CameraAt.z += 19.888889f;
            } else {
                castAways_CameraPos.x += 0.0f;
                castAways_CameraPos.y += -81.7f;
                castAways_CameraPos.z += -6.6666665f;
                castAways_CameraAt.x += 0.0f;
                castAways_CameraAt.y += 0.0f;
                castAways_CameraAt.z += -6.6666665f;
            }
            if (--castAways_OpeningTime == 0) {
                castAways_OpeningState = 2;
                HuAudFXStop(castAways_OpeningSe);
            }
            break;
        case 2:
            if (WipeStatGet() == 0) {
                castAways_OpeningState = 3;
                GMesCreate(0);
            }
            break;
        case 3:
            if (GMesStatAllGet() == 0) {
                castAways_GameState = 1;
                GMesCreate(8, castAways_TimeLeft, 160, 32);
            }
            break;
    }
    if (castAways_MusicWait == 0) {
        PlayMusic(0x19);
    } else {
        castAways_MusicWait--;
    }
}

typedef struct { char pad_00[8]; omObjData *hookObj; char pad_0C[0x28]; s16 *line; char pad_38[0xFC]; s32 swingBake; s32 reelBake; omObjData *bakeObj; char pad_140[2]; u16 catchNum; s16 seNo; } PlayerResultWork;
extern u16 castAways_ResultState;
extern s16 castAways_IslandF;
extern u16 castAways_ResultTime;
extern omObjData *castAways_LaneObj[];

// All items turn into flashes, then the players show who has caught something.
void castAways_ResultMain(void) {
    omObjData **players;
    omObjData **items;
    LaneMainWork *lane;
    ItemInitWork *item;
    PlayerResultWork *player;
    s32 mes;
    HmfSprModel *sprModel;
    omObjData *obj;
    s32 i;
    s32 j;
    s16 k;
    s16 sprNo;
    u16 count;

    players = omGetGroupMemberList(4);
    switch (castAways_ResultState) {
        case 0:
            for (i = 0; i < 3; i++) {
                lane = castAways_LaneObj[i]->data;
                for (j = 0; j < lane->itemMax; j++) {
                    ((LaneUsedWork *) lane)->usedF[0][j] = 0;
                }
                items = omGetGroupMemberList(i);
                for (j = 0; j < townCameraPos[i].max; j++) {
                    if (items[j] != NULL) {
                        item = items[j]->data;
                        switch (item->kind) {
                            case 0:
                                sprNo = lane->coinSpr[item->modelNo];
                                omSetSca(items[j], 8.0f, 8.0f, 8.0f);
                                break;
                            case 1:
                                Hu3DModelAttrChange(items[j]->model[0], 4, 4);
                                k = castAways_LaneModelGet((LaneUsedWork *) lane, 0);
                                items[j]->model[0] = lane->model[0][k];
                                Hu3DModelAttrChange(items[j]->model[0], 4, 0);
                                sprNo = lane->coinSpr[k];
                                omSetSca(items[j], 8.0f, 8.0f, 8.0f);
                                break;
                            case 2:
                                Hu3DModelAttrChange(items[j]->model[0], 4, 4);
                                k = castAways_LaneModelGet((LaneUsedWork *) lane, 0);
                                items[j]->model[0] = lane->model[0][k];
                                Hu3DModelAttrChange(items[j]->model[0], 4, 0);
                                sprNo = lane->coinSpr[k];
                                omSetTra(items[j], items[j]->trans.x, items[j]->trans.y - 30.0f, items[j]->trans.z - -150.0f);
                                omSetSca(items[j], 8.0f, 8.0f, 8.0f);
                                break;
                        }
                        sprModel = &HmfSprData[sprNo];
                        sprModel->texture = castAways_FlashAnim;
                        sprModel->time = 0;
                        sprModel->frameNo = 0;
                        HmfSprAttrChange(sprNo, 6, 6);
                        HmfSprAttrChange(sprNo, 1, 0);
                        HmfSprColorSet(sprNo, 255, 255, 190);
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                obj = players[i];
                player = obj->data;
                if (player->bakeObj != NULL) {
                    omDelObj(player->bakeObj);
                    player->bakeObj = NULL;
                }
                HuAudFXStop(player->seNo);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                Hu3DModelAttrChange(obj->model[3], 4, 4);
                Hu3DModelAttrChange(player->line[0], 4, 4);
                Hu3DModelAttrChange(obj->model[2], 0x4000, 0);
                Hu3DModelAttrChange(player->hookObj->model[0], 0x4000, 0);
                Hu3DModelKill(obj->model[2]);
                Hu3DModelKill(obj->model[3]);
                Hu3DModelKill(player->hookObj->model[0]);
                omDelObj(player->hookObj);
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                Hu3DMotionAttrChange(obj->model[0], 2, 2);
                Hu3DModelKill(obj->motion[7]);
                Hu3DModelKill(obj->motion[6]);
            }
            castAways_ResultState = 1;
            mes = 2;
            if (castAways_IslandF == 0 && castAways_CatchF != 1) {
                mes = 16;
            }
            GMesCreate(mes);
            GMesTimerEnd();
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                if ((players[i]->rot.y -= 12.0f) < 0.0f) {
                    players[i]->rot.y = 0.0f;
                }
            }
            if (players[0]->rot.y == 0.0f) {
                if (castAways_IslandF == 0) {
                    castAways_ResultState = 2;
                } else {
                    castAways_ResultState = 7;
                }
                for (i = 0; i < 4; i++) {
                    Hu3DMotionShiftSet(players[i]->model[0], players[i]->motion[14], 0, 15, 2);
                }
            }
            break;
        case 2:
            if (GMesStatAllGet() & 2) {
                count = 0;
                for (i = 0; i < 4; i++) {
                    omObjData *cur = players[i];

                    player = cur->data;
                    if (player->catchNum != 0) {
                        Hu3DMotionCopy(cur->model[0], cur->motion[12]);
                        count++;
                    } else {
                        Hu3DMotionCopy(players[i]->model[0], players[i]->motion[13]);
                    }
                    Hu3DMotionAttrChange(players[i]->model[0], 2, 0);
                }
                if (count == 0) {
                    PlayMusic(52);
                    castAways_ResultTime = 88;
                } else if (count == 4) {
                    PlayMusic(54);
                    castAways_ResultTime = 103;
                } else {
                    PlayMusic(60);
                    castAways_ResultTime = 118;
                }
                castAways_ResultState = 3;
            }
            break;
        case 3:
            if (--castAways_ResultTime == 0) {
                for (i = 0; i < 3; i++) {
                    items = omGetGroupMemberList(i);
                    lane = castAways_LaneObj[i]->data;
                    for (j = 0; j < lane->itemMax; j++) {
                        if (items[j] != NULL) {
                            omDelObj(items[j]);
                        }
                        HmfSprKill(lane->coinSpr[j]);
                    }
                    for (i = 0; i < 4; i++) {
                        player = players[i]->data;
                        Hu3DMotionBakeKill(player->swingBake);
                        Hu3DMotionBakeKill(player->reelBake);
                        player->swingBake = player->reelBake = 0;
                    }
                }
                castAways_ResultState = 4;
                for (i = 0; i < 3; i++) {
                    omDelObj(castAways_LaneObj[i]);
                }
            }
            break;
        case 4:
            castAways_ResultState = 5;
            break;
        case 6:
            if (WipeStatGet() == 0) {
                castAways_EndF = 1;
            }
            break;
        case 7:
            if (GMesWait() == 1) {
                break;
            }
        case 5:
            castAways_ResultState = 6;
            InitFadeOut(0, 20);
            break;
    }
}

// Chooses at random what comes next in this lane.
s16 castAways_ItemKindGet(u16 laneNo) {
    u16 value = (u8) ((rand8() & 0xFF) % 10);
    s32 weight;
    u16 i;

    for (i = 0; i < 3; i++) {
        weight = castAways_ItemRateTbl[laneNo][i];
        if ((u16) weight > value) {
            break;
        }
        value -= weight;
    }
    return castAways_ItemKindTbl[laneNo][i];
}

// Leaves the overlay at the end, or when the system asks for it.
void castAways_ExitWatch(void) {
    if ((castAways_UnusedTbl[2] != 0) || (omSysExitReq != 0)) {
        castAways_OvlExit(131);
        HuAudSeqFadeOut(40);
    }
}

// Lane for the power of the stick, or -1.
s16 castAways_CastDistGet(CastPowerWork* work) {
    if (work->power == 0) {
        return -1;
    }
    if (work->power < 0x22) {
        return 0;
    }
    
    if (work->power < 0x39) {
        return 1;
    } else {
        return 2;
    }
}

typedef struct { char pad_00[0x134]; s32 swingBake; char pad_138[4]; omObjData *bakeObj; char pad_140[0xA]; s16 distNo; s16 swingDir; s16 swingEndF; } SwingWork;
typedef struct { char pad_00[8]; f32 time; } SwingBake;

// Swings the rod back as far as the stick is held.
void castAways_RodSwing(omObjData *obj) {
    SwingWork *work = obj->data;
    SwingBake *bake;
    s16 distNo = work->distNo;
    f32 time;

    if (distNo == -1) {
        work->distNo = castAways_CastDistGet((CastPowerWork *) work);
        if (work->distNo != distNo) {
            castAways_BakeMotionSet(obj, obj->model[0], work->swingBake, 0.0f, 1.0f, 2, 14);
            Hu3DMotionCopy(obj->model[3], obj->motion[11]);
            Hu3DMotionAttrChange(obj->model[3], 1, 1);
            work->swingDir = 1;
        }
    } else {
        distNo = castAways_CastDistGet((CastPowerWork *) work);
        bake = work->bakeObj->data;
        if (work->distNo != distNo) {
            if (bake->time > castAways_SwingTimeTbl[distNo]) {
                work->swingDir = -1;
            } else if (bake->time < castAways_SwingTimeTbl[distNo]) {
                work->swingDir = 1;
            } else {
                work->swingDir = 0;
            }
            work->swingEndF = 0;
            work->distNo = distNo;
        }
        bake->time = work->swingDir + bake->time;
        time = Hu3DMotionTimeGet(obj->model[3]);
        distNo = work->swingDir;
        time += distNo;
        if (distNo > 0) {
            if (bake->time >= castAways_SwingTimeTbl[work->distNo]) {
                bake->time = castAways_SwingTimeTbl[work->distNo];
                work->swingDir = 0;
                work->swingEndF = 1;
            }
        } else if (bake->time <= castAways_SwingTimeTbl[work->distNo]) {
            bake->time = castAways_SwingTimeTbl[work->distNo];
            work->swingDir = 0;
            work->swingEndF = 1;
        }
        Hu3DMotionTimeSet(obj->model[3], time);
    }
}
