// Whack-a-Plant: Piranha Plants come out of nine holes in eight waves. One player jumps on them and gets a coin for
// each one. Springs at the four sides throw the player back in.

#include "common.h"
#include "WhackAPlant.h"

typedef struct {
    f32 x;
    f32 z;
} HolePos;
typedef struct { u16 num; u16 riseTime; u16 waitTime; u16 fallTime; } WaveData;

HolePos whackAPlant_HolePosTbl[] = {
    { -240.0f, -240.0f },
    { 0.0f, -240.0f },
    { 240.0f, -240.0f },
    { -240.0f, 0.0f },
    { 0.0f, 0.0f },
    { 240.0f, 0.0f },
    { -240.0f, 240.0f },
    { 0.0f, 240.0f },
    { 240.0f, 240.0f }
};

// Number of plants, and the frames they come up, wait and go down.
WaveData whackAPlant_WaveTbl[] = {
    { 1, 30, 68, 30 },
    { 2, 30, 68, 30 },
    { 3, 30, 75, 30 },
    { 4, 30, 75, 30 },
    { 5, 30, 85, 30 },
    { 6, 30, 95, 30 },
    { 7, 30, 105, 30 },
    { 8, 30, 120, 30 }
};

u16 whackAPlant_EndF = 0;
u16 whackAPlant_OpeningTime = 0;
f32 whackAPlant_OpeningAngle = 0.0f;
f32 whackAPlant_OpeningDist = 50.0f;
f32 whackAPlant_OpeningPosY = 0.0f;
f32 whackAPlant_OpeningTargetY = 0.0f;
u16 whackAPlant_TurnTime = 0;
u16 whackAPlant_ExitTime = 0;
// Frames until the sound of the pipe at the end.
u16 whackAPlant_PipeSeWait = 15;
s16 whackAPlant_FinishMesF = 0;
s16 whackAPlant_VoiceWait = 0;

void omVibrate(s16 player, s16 duration, s16 off, s16 on);

omObjData *omGetGroupMember(s32, s32);
s32 MgPlayerStateGet(omObjData *);
typedef struct {
    char pad_00[0x34];
    s32 height;
    f32 fallSpeed;
    s32 angle;
    s32 speed;
    f32 unk_44;
    s32 radius;
    char pad_4C[4];
    s16 unk_50;
    s8 unk_52;
    char pad_53;
    s8 unk_54;
    char pad_55[7];
    s32 unk_5C;
    s32 unk_60;
    char pad_64[4];
    void *plant;
} PlantObjWork;
extern Vec3f whackAPlant_CameraTarget;
// Nine number sprites that are created but never shown.
extern u16 whackAPlant_HiddenSprite[];
void whackAPlant_Dummy(void);
void whackAPlant_GameInit(omObjData* arg0);
void whackAPlant_StageCreate(omObjData *arg0);
void whackAPlant_FloorCreate(omObjData* arg0);
void whackAPlant_PlayerCreate(omObjData *arg0);
void whackAPlant_SpringCreate(omObjData *arg0);
void whackAPlant_PlantCreate(omObjData *arg0);
void whackAPlant_CounterInit(omObjData* arg0);
void whackAPlant_ExitWatch(void);
void whackAPlant_CameraMain(void);

extern s16 MgObjNum;
extern u16 whackAPlant_PlayerNo;
extern omObjData *whackAPlant_PlayerObj;
extern omObjData *whackAPlant_SpringObj;
extern omObjData *whackAPlant_PlantObj;
extern omObjData *whackAPlant_CounterObj;
extern omObjData *MgObjs[];
// Creates the stage, the player, the plants and the sprites.
void whackAPlant_OvlEntry(void) {
    omObjData *obj;
    PlantObjWork *work;
    void *animData;
    s32 i;

    omInitObjMan(50, 0);
    i = 0;
    omSysObjInit();
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    Hu3DAnimInit(1);
    HmfSprInit(0x33);
    MgPhysicsInit();
    Hu3DBackClearSet(1);
    omMakeGroup(0, 9);
    omMakeGroup(1, 9);
    for (; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            whackAPlant_PlayerNo = i;
        }
    }
    omCameraInit(1);
    whackAPlant_CameraPos.x = 0.0f;
    whackAPlant_CameraPos.y = 270.0f;
    whackAPlant_CameraPos.z = 50.0f;
    whackAPlant_CameraTarget.x = 0.0f;
    whackAPlant_CameraTarget.y = 270.0f;
    whackAPlant_CameraTarget.z = -120.0f;
    whackAPlant_CameraUp.x = 0.0f;
    whackAPlant_CameraUp.y = 1.0f;
    whackAPlant_CameraUp.z = 0.0f;
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, whackAPlant_CameraMain), 0xA0);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x2C, 0x2C, 0x40);
    HmfLightColorSet(1, 0x60, 0x60, 0x10);
    HmfLightDirSet(1, 100.0f, 80.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 100.0f, 80.0f, 100.0f);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, 100.0f, 80.0f, 100.0f);
    omAddObj(100, 0, 0, -1, whackAPlant_Dummy);
    omAddObj(0, 0, 0, -1, whackAPlant_GameInit);
    whackAPlant_StageObj = omAddObj(4, 20, 0, -1, whackAPlant_StageCreate);
    whackAPlant_PlayerObj = omAddObj(6, 10, 100, -1, whackAPlant_PlayerCreate);
    whackAPlant_SpringObj = omAddObj(7, 5, 0, -1, whackAPlant_SpringCreate);
    whackAPlant_PlantObj = omAddObj(8, 33, 108, -1, whackAPlant_PlantCreate);
    whackAPlant_CounterObj = omAddObj(13, 0, 0, -1, whackAPlant_CounterInit);
    for (i = 0; i < 9; i++) {
        obj = omAddObj(10, 0, 0, 0, NULL);
        obj->data = work = HuMemAllocTag(0x6C, 31000);
        work->unk_44 = 0.1f;
        work->radius = 0;
        work->height = 0;
        work->angle = 0;
        work->unk_5C = 0;
        work->unk_52 = 3;
        work->unk_60 = 0;
        work->unk_50 = 0x40;
        work->unk_54 = 1;
        work->plant = HuMemAllocTag(0x1C, 31000);
        work->fallSpeed = 1000.0f;
        work->speed = 0;
        omSetTra(obj, 1000.0f, 1000.0f, 1000.0f);
        MgObjs[(u16) MgObjNum++] = obj;
    }
    omAddObj(5, 0, 0, -1, whackAPlant_FloorCreate);
    omAddObj(10000, 0, 0, -1, whackAPlant_ExitWatch);
    whackAPlant_DigitSprite = InitSprite(0x7C);
    whackAPlant_CoinIcon = InitSprite(0x74);
    for (i = 0; i < 9; i++) {
        whackAPlant_HiddenSprite[i] = InitEspriteSlot(whackAPlant_DigitSprite, 0, 1);
        espPriSet(whackAPlant_HiddenSprite[i], 0x8000);
        espTPLvlSet(whackAPlant_HiddenSprite[i], 160);
        espDispOff(whackAPlant_HiddenSprite[i]);
    }
    animData = DataRead(0x2A);
    whackAPlant_FlashAnim = HuAnimDataRead(animData);
    HuMemDirectFree(animData);
    animData = DataRead(0x21);
    whackAPlant_CoinAnim = HuAnimDataRead(animData);
    HuMemDirectFree(animData);
    whackAPlant_IslandF = _CheckFlag(FLAG_ISLAND);
    SetFadeInTypeAndTime(0, 16);
    whackAPlant_StartState[0] = 0;
}

// Does nothing.
void whackAPlant_Dummy(void) {
    s32 i = 0;
    
    for (i = 0; i < gNumOfControllers; i++) {}

}

// Creates the coin and flash sprites for nine plants.
void whackAPlant_GameInit(omObjData* obj) {
    s16 sprite;
    s32 i;

    whackAPlant_GameState = 0;
    whackAPlant_WaveNo = 0;
    whackAPlant_PlantNum = 0;
    whackAPlant_StartState[1] = 0;

    for (i = 0; i < 9; i++) {
        sprite = HmfSprModelCreate((void*)-1, 0x68D, 8);
        HmfSprData[sprite].texture = whackAPlant_CoinAnim;
        HmfModelObjAttrSet(HmfSprData[sprite].model, 0x60000000, 0x60000000);
        whackAPlant_CoinSprite[i] = sprite;
        whackAPlant_CoinUseF[i] = 0;
    }

    for (i = 0; i < 9; i++) {
        sprite = HmfSprModelCreate((void*)-1, 0x68D, 8);
        HmfSprData[sprite].texture = whackAPlant_FlashAnim;
        HmfModelObjAttrSet(HmfSprData[sprite].model, 0x60000000, 0x60000000);
        whackAPlant_FlashSprite[i] = sprite;
        HmfSprAlphaSet(sprite, 0xE0);
        HmfSprColorSet(sprite, 0xFF, 0xFF, 0xBE);
    }

    mgPlayStat = 1;
    obj->func_ptr = &whackAPlant_GameMain;
}

// Runs the phases of the minigame.
void whackAPlant_GameMain(void) {
    switch (whackAPlant_GameState) {
    case 0:
        whackAPlant_StartMain();
        break;
    case 1:
        break;
    case 2:
        whackAPlant_ResultMain();
        break;
    }
}

typedef struct { s32 unk_00; s8 unk_04; s8 floorNo; char pad_06[0x26]; } StageWork;

// The nine holes with their shadows.
void whackAPlant_StageCreate(omObjData *obj) {
    StageWork *work;
    s32 i;
    s32 j;

    obj->model[0] = LoadFormFile(0x210000, 0x20299);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            obj->model[i * 3 + j + 1] = LoadFormFile(0x15, 0x20699);
            if ((i == 0) & (j == 0)) {
                obj->model[10] = LoadFormFile(0x210001, 0x499);
            } else {
                obj->model[i * 3 + j + 10] = Hu3DModelLink(obj->model[10]);
            }
            Hu3DModelPosSet(obj->model[i * 3 + j + 1], whackAPlant_HolePosTbl[i * 3 + j].x, 0.0f, whackAPlant_HolePosTbl[i * 3 + j].z);
            Hu3DModelPosSet(obj->model[i * 3 + j + 10], whackAPlant_HolePosTbl[i * 3 + j].x, 1.0f, whackAPlant_HolePosTbl[i * 3 + j].z);
            Hu3DModelAttrChange(obj->model[i * 3 + j + 10], 4, 4);
            Hu3DModelVtxBufferCopy(obj->model[i * 3 + j + 1]);
        }
    }
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = obj;
    work = obj->data = HuMemAllocTag(0x2C, 0x7918);
    memset(work, 0, 0x2C);
    work->unk_04 = 1;
    work->floorNo = 0;
    MgObjBoxSet(obj, 0.0f, -550.0f, -550.0f, 550.0f, 550.0f);
    obj->func_ptr = NULL;
}

// The raised square with the holes. It has no model of its own.
void whackAPlant_FloorCreate(omObjData* obj) {
    unkGlobalStruct_02* work;
    
    MgFloorObjs[MgFloorObjNum++] = obj;
    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 1;
    MgObjBoxWallSet(obj, 170.0f, 170.0f, -320.0f, -320.0f, 320.0f, 320.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    obj->func_ptr = NULL;
}

typedef struct { s16 jumpState; s16 holeNo; char pad_04[2]; s16 combo; char pad_08[0xC]; s16 comTimer; char pad_16[2]; f32 comAngle; f32 comDist; s32 comHole; s16 hitF; } PlayerExtraInit;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[4]; f32 radius; char pad_4C[4]; u16 flags; char pad_52[4]; s8 padNo; char pad_57; u8 playerNo; char pad_59[0x83]; void *hitFunc; char pad_E0[4]; PlayerExtraInit *extra; } PlayerInitWork;
void MgPlayerSubModelCreate(omObjData *obj, u16 index, s32 dataNum, s32 attr, f32 distance);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void whackAPlant_PlayerOpening(omObjData* arg0);
s32 whackAPlant_PlayerHitPlant(omObjData *arg0, void *arg1);
extern f32 MgAccelDiv;

// Loads the character with the motions and sets the start values.
void whackAPlant_PlayerCreate(omObjData *obj) {
    s32 dir = CharFileNoTbl[GwPlayer[whackAPlant_PlayerNo].character].motionDir;
    s32 modelFile = CharFileNoTbl[GwPlayer[whackAPlant_PlayerNo].character].model[0];
    s32 lowFile = CharFileNoTbl[GwPlayer[whackAPlant_PlayerNo].character].model[1];
    PlayerInitWork *work;
    PlayerExtraInit *extra;

    MgPlayerCreate(obj, dir, modelFile, whackAPlant_PlayerNo, 0x20A99, 0xA99);
    omSetTra(obj, 0.0f, 0.0f, 480.0f);
    MgPlayerSubModelCreate(obj, 9, dir | lowFile, 0x20A99, 600.0f);
    work = obj->data;
    work->extra = HuMemAllocTag(0x28, 0x7918);
    work->radius = 70.0f;
    extra = work->extra;
    obj->model[3] = LoadFormFile(0x19, 0xA8D);
    obj->model[4] = LoadFormFile(0x1A, 0xA8D);
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegister(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegister(obj, 9, dir | 0xA, 1, 0x27);
    MgPlayerMotionRegister(obj, 0x10, dir | 0x17, 1, 0);
    MgPlayerMotionRegister(obj, 0x11, dir | 0x18, 0, 0xE);
    MgPlayerMotionRegister(obj, 0x12, dir | 0x1C, 2, 0);
    MgPlayerMotionRegister(obj, 0x13, dir | 0x1D, 2, 0);
    MgPlayerMotionRegister(obj, 0xA, dir | 0x1E, 1, 0x27);
    MgPlayerMotionRegister(obj, 0xD, dir | 0xF, 0, 0x18);
    MgPlayerMotionRegister(obj, 0xE, dir | 0x10, 0, 0x78);
    MgPlayerMotionRegister(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x60, 1, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x61, 1, 0);
    MgPlayerMotionRegister(obj, 0x1E, dir | 0x63, 0, 0);
    MgPlayerMotionRegister(obj, 0x1F, dir | 0x64, 0, 0);
    MgPlayerMotionRegister(obj, 0x20, dir | 0x67, 0, 0);
    work->fallSpeed = 1000.0f;
    work->angle = 180.0f;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    if ((u32) dir >> 0x10 == 5) {
        obj->scale.x = obj->scale.y = obj->scale.z = 0.95f;
    }
    if ((u32) dir >> 0x10 == 3) {
        obj->scale.x = obj->scale.y = obj->scale.z = 1.1f;
    }
    if ((u32) dir >> 0x10 == 4) {
        obj->scale.x = obj->scale.y = obj->scale.z = 0.9f;
    }
    work->playerNo = whackAPlant_PlayerNo;
    MgPlayerObjs[MgPlayerNum++] = obj;
    MgPlayerMotionSet(obj, 0);
    work->hitFunc = whackAPlant_PlayerHitPlant;
    extra->jumpState = 0;
    extra->holeNo = -1;
    extra->combo = 0;
    extra->comTimer = 0;
    extra->comAngle = rand8() * rand8() % 360;
    extra->comDist = 10000.0f;
    extra->comHole = 0;
    MgAccelDiv = 8.0f;
    extra->hitF = 0;
    omSetTra(obj, 0.0f, -160.0f, 0.0f);
    obj->func_ptr = whackAPlant_PlayerOpening;
}

// The player comes out of a pipe while the camera moves back.
void whackAPlant_PlayerOpening(omObjData* obj) {
    unkGlobalStruct_00* work = obj->data;

    if (whackAPlant_OpeningTime < 0x69) {
        omSetTra(obj, obj->trans.x, obj->trans.y + PI, obj->trans.z);
        MgPlayerMotionUpdate(obj);
    } else {
        whackAPlant_StartState[0] = 3;
        obj->func_ptr = &whackAPlant_PlayerMain;
        Hu3DModelAttrChange(whackAPlant_StageObj->model[0], 0x1C00, 0x400);
        work->unk_3C = 0.0f;
    }

    whackAPlant_OpeningTime += 1;
    whackAPlant_CameraPos.x = sindf(whackAPlant_OpeningAngle) * whackAPlant_OpeningDist;
    whackAPlant_CameraPos.z = cosdf(whackAPlant_OpeningAngle) * whackAPlant_OpeningDist;
    whackAPlant_CameraPos.y = whackAPlant_OpeningPosY + 270.0f;
    whackAPlant_CameraTargetY = whackAPlant_OpeningTargetY + 270.0f;
    whackAPlant_OpeningAngle -= 3.4285715f;
    whackAPlant_OpeningDist = whackAPlant_OpeningDist + 7.561905f;
    whackAPlant_OpeningPosY = whackAPlant_OpeningPosY + 7.6190476f;
    whackAPlant_OpeningTargetY = whackAPlant_OpeningTargetY + -2.5714285f;
}

// jumpState: 0 = normal, 1 = thrown up by a spring or a plant, 2 = thrown up higher because A was held. combo = plants
// hit without touching the ground.
typedef struct { u16 jumpState; s16 holeNo; char pad_04[2]; s16 combo; char pad_08[0x1C]; s16 hitF; } PlayerExtra;
// fallSpeed is 1000 while the player is on the ground.
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[4]; f32 radius; char pad_4C[4]; u16 flags; char pad_52[0x92]; PlayerExtra *extra; } PlayerWork;
void whackAPlant_ComMain(omObjData *arg0);
u16 whackAPlant_CircleHitCheck(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);

extern u16 ContBtn[4];
extern s8 ContStkY[4];
extern f32 MgAirStickDiv;
extern f32 MgGravity;
// Main function of the player. Off the edge of the square, a spring throws the player back in.
void whackAPlant_PlayerMain(omObjData *obj) {
    PlayerWork *work = obj->data;
    PlayerExtra *extra = work->extra;
    s32 hole = -1;
    s32 i;
    u8 port;
    u16 button;
    u16 trigger;
    s8 stickX;
    s8 stickY;

    if (work->fallSpeed == 1000.0f) {
        extra->hitF = 0;
    }
    port = GwPlayer[whackAPlant_PlayerNo].port;
    button = ContBtn[port];
    trigger = ContBtnTrg[port];
    stickX = ContStkX[port];
    stickY = ContStkY[port];
    if (GwPlayer[whackAPlant_PlayerNo].flags & 1) {
        whackAPlant_ComMain(obj);
    }
    MgPlayerMain(obj);
    if ((MgPlayerStateGet(obj) & 0xFFFF) != 0x20) {
        switch (extra->jumpState) {
        case 1:
        case 2:
            extra->jumpState = 0;
            extra->combo = 0;
            MgAirStickDiv = 7.0f;
            MgGravity = 0.15f;
        case 0:
        default:
            extra->jumpState = 0;
            break;
        }
    }
    for (i = 0; i < 9; i++) {
        if ((whackAPlant_CircleHitCheck(obj->trans.x, obj->trans.z, work->radius, whackAPlant_HolePosTbl[i].x, whackAPlant_HolePosTbl[i].z, 70.0f)) == 1) {
            hole = i;
            break;
        }
    }
    if (obj->trans.y <= 80.0f) {
        extra->hitF = 0;
        omVibrate((s16) whackAPlant_PlayerNo, 2, 3, 0xA);
        obj->trans.y = 80.0f;
        MgAirStickDiv = 6.5f;
        work->fallSpeed = -1.6f;
        MgGravity = 0.13f;
        extra->jumpState = 1;
        work->angle = atan2df(-obj->trans.x, -obj->trans.z);
        MgStickSmoothReset(obj);
        if (work->speed < 0.0f) {
            work->speed = -work->speed;
        }
        work->flags &= ~0x10;
        HuAudFXPlayPlayerChecked(0x240, 0);
        if (obj->trans.z < -320.0f) {
            whackAPlant_SpringObj->work[0] = 0;
        } else if (obj->trans.z > 320.0f) {
            whackAPlant_SpringObj->work[0] = 1;
        } else if (obj->trans.x > 320.0f) {
            whackAPlant_SpringObj->work[0] = 2;
        } else if (obj->trans.x < -320.0f) {
            whackAPlant_SpringObj->work[0] = 3;
        }
        extra->combo = 0;
    }
    extra->holeNo = hole;
    ContBtn[port] = button;
    ContBtnTrg[port] = trigger;
    ContStkX[port] = stickX;
    ContStkY[port] = stickY;
}

typedef struct { s16 jumpState; char pad_02[6]; f32 angleStep; f32 stepX; f32 stepZ; } ReturnExtra;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[4]; f32 radius; char pad_4C[4]; u16 flags; char pad_52[4]; s8 padNo; char pad_57; u8 playerNo; char pad_59[0x83]; void *hitFunc; char pad_E0[4]; ReturnExtra *extra; } ReturnWork;
void whackAPlant_PlayerTurnMain(omObjData* arg0);

// After the game, walks the player to the middle.
void whackAPlant_PlayerReturnMain(omObjData *obj) {
    ReturnWork *work = obj->data;
    ReturnExtra *extra = work->extra;
    f32 dist = kmc_sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z);
    s8 button = ContBtn[work->padNo];
    s8 trigger = ContBtnTrg[work->padNo];
    s8 stickX = ContStkX[work->padNo];
    s8 stickY = ContStkY[work->padNo];
    f32 angle;
    f32 power;

    ContBtn[work->padNo] &= 0x1FF0;
    ContBtnTrg[work->padNo] &= 0x1FF0;
    ContStkX[work->padNo] = ContStkY[work->padNo] = 0;
    if (dist <= 10.0f && work->fallSpeed == 1000.0f) {
        obj->func_ptr = whackAPlant_PlayerTurnMain;
        extra->angleStep = (0.0 - fabs(work->angle)) / 15.0;
        if (work->angle < 0.0f) {
            extra->angleStep = -extra->angleStep;
        }
        extra->stepX = -obj->trans.x / 15.0f;
        extra->stepZ = -obj->trans.z / 15.0f;
        ContStkX[work->padNo] = ContStkY[work->padNo] = 0;
        MgPlayerMain(obj);
        MgSeStopAll();
        omSetTra(obj, 0.0f, obj->trans.y, 0.0f);
    } else {
        if (dist > 150.0f) {
            power = 80.0f;
        } else if (dist > 70.0f) {
            power = 20.0f;
        } else {
            power = 15.0f;
        }
        angle = atan2df(-obj->trans.z, obj->trans.x);
        ContStkX[work->padNo] = -cosdf(angle) * power;
        ContStkY[work->padNo] = -sindf(angle) * power;
        MgPlayerMain(obj);
        if (obj->trans.y <= 80.0f) {
            obj->trans.y = 80.0f;
            MgAirStickDiv = 6.5f;
            work->fallSpeed = -1.6f;
            MgGravity = 0.13f;
            extra->jumpState = 1;
            work->angle = atan2df(-obj->trans.x, -obj->trans.z);
            MgStickSmoothReset(obj);
            if (work->speed < 0.0f) {
                work->speed = -work->speed;
            }
            work->flags &= ~0x10;
            HuAudFXPlayPlayerChecked(0x240, 0);
            if (obj->trans.z < -320.0f) {
                whackAPlant_SpringObj->work[0] = 0;
            } else if (obj->trans.z > 320.0f) {
                whackAPlant_SpringObj->work[0] = 1;
            } else if (obj->trans.x > 320.0f) {
                whackAPlant_SpringObj->work[0] = 2;
            } else if (obj->trans.x < -320.0f) {
                whackAPlant_SpringObj->work[0] = 3;
            }
        }
    }
    ContStkY[work->padNo] = stickY;
    ContStkX[work->padNo] = stickX;
    ContBtn[work->padNo] = button;
    ContBtnTrg[work->padNo] = trigger;
}

// Turns the player to the front in 15 frames.
void whackAPlant_PlayerTurnMain(omObjData* obj) {
    unkGlobalStruct_00* work = obj->data;
    unk_Struct01* extra = work->unk_E4;

    if (whackAPlant_TurnTime < 0xF) {
        work->unk_3C += extra->unk_08;
        obj->trans.x += extra->unk_0C;
        obj->trans.z += extra->unk_10;
        whackAPlant_TurnTime += 1;
        if (whackAPlant_TurnTime == 0xF) {
            MgPlayerMotionSet(obj, 0);
            obj->trans.x = obj->trans.z = 0.0f;
            if (whackAPlant_IslandF == 0) {
                whackAPlant_ResultState = 1;
            }
        }
    }
    MgPlayerMotionUpdate(obj);
    HuMtxRotXYZF(&HmfModelData[obj->model[0]].mtx, 0.0f, work->unk_3C, 0.0f);
}

// The player goes down into the pipe.
void whackAPlant_PlayerExitMain(omObjData *obj) {
    if (++whackAPlant_ExitTime < 90) {
        obj->trans.y += -2.7777777f;
    }
    if (whackAPlant_PipeSeWait != 0) {
        if (--whackAPlant_PipeSeWait == 0) {
            HuAudFXPlayPlayerChecked(0x24B, 0);
        }
    }
    MgPlayerMotionUpdate(obj);
}

    
    

typedef struct { f32 x[4]; f32 z[4]; f32 height[4]; f32 swing[4]; s8 hitF[4]; } SpringWorkInit;
void whackAPlant_SpringMain(omObjData *arg0);

// Loads the springs at the four corners.
void whackAPlant_SpringCreate(omObjData *obj) {
    SpringWorkInit *work = obj->data = HuMemAllocTag(0x44, 0x7918);
    s32 i;

    obj->work[0] = 0xFF;
    obj->model[0] = -1;
    obj->model[1] = LoadFormFile(0x210002, 0x699);
    for (i = 2; i < 5; i++) {
        obj->model[i] = Hu3DModelLink(obj->model[1]);
    }
    work->x[0] = -430.0f;
    work->x[1] = 430.0f;
    work->x[2] = 430.0f;
    work->x[3] = -430.0f;
    work->z[0] = -430.0f;
    work->z[1] = 430.0f;
    work->z[2] = -430.0f;
    work->z[3] = 430.0f;
    for (i = 0; i < 4; i++) {
        Hu3DModelPosSet(obj->model[i + 1], work->x[i], 0.0f, work->z[i]);
        work->height[i] = 1.0f;
        work->swing[i] = 0.0f;
        work->hitF[i] = 0;
    }
    Hu3DModelRotSet(obj->model[3], 0.0f, 270.0f, 0.0f);
    Hu3DModelRotSet(obj->model[4], 0.0f, 90.0f, 0.0f);
    obj->func_ptr = whackAPlant_SpringMain;
}

typedef struct { f32 x[4]; f32 z[4]; f32 height[4]; f32 swing[4]; u8 hitF[4]; } SpringWork;

// The four springs follow the player along the sides. work[0] = spring that was hit, 0xFF = none.
void whackAPlant_SpringMain(omObjData *obj) {
    SpringWork *work = obj->data;
    s32 i;
    f32 moveX;
    f32 moveZ;

    if (obj->work[0] != 0xFF) {
        work->height[obj->work[0]] = 0.5f;
        work->hitF[obj->work[0]] = 1;
        obj->work[0] = 0xFF;
    }
    if (whackAPlant_GameState != 0 || (u16) whackAPlant_StartState[0] >= 3) {
        for (i = 0; i < 2; i++) {
            moveX = whackAPlant_PlayerObj->trans.x - work->x[i];
            if (fabs(moveX) > 20.0) {
                moveX = moveX > 0.0f ? 20.0f : -20.0f;
            }
            work->x[i] = moveX + work->x[i];
        }
        for (i = 2; i < 4; i++) {
            moveZ = whackAPlant_PlayerObj->trans.z - work->z[i];
            if (moveZ + work->z[i] > 280.0f) {
                moveZ = 280.0f - work->z[i];
            } else if (moveZ + work->z[i] < -280.0f) {
                moveZ = -280.0f - work->z[i];
            }
            if (fabs(moveZ) > 20.0) {
                moveZ = moveZ > 0.0f ? 20.0f : -20.0f;
            }
            work->z[i] = moveZ + work->z[i];
        }
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelPosSet(obj->model[i + 1], work->x[i], 0.0f, work->z[i]);
        work->swing[i] += 15.0f;
        if (work->swing[i] >= 360.0f) {
            work->swing[i] -= 360.0f;
        }
        if (work->hitF[i] == 1) {
            work->height[i] += 0.1f;
            if (work->height[i] > 1.0f) {
                work->height[i] = 1.0f;
                work->hitF[i] = 0;
            }
            Hu3DModelScaleSet(obj->model[i + 1], 1.0f, work->height[i], 1.0f);
        } else {
            Hu3DModelScaleSet(obj->model[i + 1], 1.0f, work->height[i] - sindf(work->swing[i]) / 30.0f, 1.0f);
        }
    }
}

typedef struct { s16 waveF; s16 holeF[9]; s16 unk_14; s16 starF[3]; f32 holeLight[9]; char pad_40[0x80]; } PlantDataInit;
void whackAPlant_PlantWaveMain(omObjData *arg0);

// Creates the models of nine plants and of three rings of eight stars.
void whackAPlant_PlantCreate(omObjData *obj) {
    PlantDataInit *work;
    s32 i;

    work = obj->data = HuMemAllocTag(0xC0, 0x7918);
    obj->work[0] = 2;
    obj->work[1] = 0;
    obj->work[2] = 0;
    for (i = 0; i < 9; i++) {
        if (i == 0) {
            obj->model[0] = LoadFormFile(0x49, 0xA99);
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[0]);
        }
        Hu3DModelAttrChange(obj->model[i], 4, 4);
    }
    MotionRead(obj, 0, 0x49);
    MotionRead(obj, 1, 0x4A);
    MotionRead(obj, 2, 0x4B);
    MotionRead(obj, 3, 0x4C);
    for (i = 0; i < 24; i++) {
        if (i == 0) {
            obj->model[9] = LoadFormFile(3, 0x899);
        } else {
            obj->model[i + 9] = Hu3DModelLink(obj->model[9]);
        }
        Hu3DModelAttrChange(obj->model[i + 9], 4, 4);
    }
    for (i = 0; i < 9; i++) {
        work->holeF[i] = 0;
        work->holeLight[i] = 0.5f;
    }
    work->unk_14 = 30;
    for (i = 0; i < 3; i++) {
        work->starF[i] = 0;
    }
    work->waveF = 0;
    obj->func_ptr = whackAPlant_PlantWaveMain;
    omSetStatBit(obj, 0xA0);
}

// waveF = a wave is running, holeF = a plant uses the hole, starF = the ring of stars is used.
typedef struct { u16 waveF; u16 holeF[9]; s16 unk_14; s16 starF[3]; f32 holeLight[9]; } WaveWork;
typedef struct { char pad_00[6]; s16 combo; } WaveExtra;
typedef struct { char pad_00[0xE4]; WaveExtra *extra; } WaveExtraPtr;
void whackAPlant_HoleLightSet(s16 arg0, f32 arg1);
omObjData *whackAPlant_PlantStart(omObjData *arg0, u16 arg1, void *arg2);

extern u8 omAllPauseF;
void whackAPlant_PlantMain(omObjData *arg0);
// Starts the next wave when the last plant of a wave is gone. work[1] = plants left.
void whackAPlant_PlantWaveMain(omObjData *obj) {
    WaveWork *work;
    WaveExtra *extra;
    s32 i;
    u16 holeNo;
    u16 count;
    s32 state;

    work = obj->data;
    extra = ((WaveExtraPtr *) whackAPlant_PlayerObj->data)->extra;
    for (i = 0; i < 9; i++) {
        whackAPlant_HoleLightSet(whackAPlant_StageObj->model[i + 1], work->holeLight[i]);
    }
    if (omPauseChk() + omAllPauseF != 1) {
        state = obj->signals;
        if (state != 0) {
            obj->signals = 0;
            if (state == 1) {
                work->waveF = 0;
            }
        }
        if (whackAPlant_GameState == 1 && work->waveF == 0) {
            if (whackAPlant_WaveNo == 8) {
                whackAPlant_GameState = 2;
                whackAPlant_ResultState = 0;
                Hu3DModelAttrChange(whackAPlant_PlayerObj->model[1], 4, 4);
                whackAPlant_PlayerObj->model[1] = 0;
                whackAPlant_PlayerObj->func_ptr = whackAPlant_PlayerReturnMain;
                return;
            }
            work->waveF = 1;
            extra->combo = 0;
            count = whackAPlant_WaveTbl[whackAPlant_WaveNo].num;
            for (i = 0; i < count; i++) {
                holeNo = (u8) (rand8() % 9);
                while (1) {
                    if (work->holeF[holeNo] == 0) {
                        break;
                    }
                    if (++holeNo >= 9) {
                        holeNo -= 9;
                    }
                }
                whackAPlant_PlantStart(obj, holeNo, whackAPlant_PlantMain);
                Hu3DModelAttrChange(whackAPlant_StageObj->model[holeNo + 10], 4, 0);
                whackAPlant_PlantNum++;
            }
            HuAudFXPlayPlayerChecked(577, 0);
            obj->work[1] = count;
            whackAPlant_WaveNo++;
        }
    }
}

typedef struct { s16 state; s16 model; s16 slot; s16 timer; s16 riseTime; s16 waitTime; s16 fallTime; } PlantInit;
typedef struct { char pad_00[0x48]; f32 radius; char pad_4C[0x1C]; PlantInit *plant; } PlantInitWork;
void whackAPlant_ModelPosSet(omObjData* arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4);
void Hu3DMotionCopy(s16 modelId, s16 srcId);

// Lets a plant come out of this hole.
omObjData *whackAPlant_PlantStart(omObjData *obj, u16 holeNo, void *func) {
    s16 *flags = obj->data;
    omObjData *plantObj;
    PlantInitWork *work;
    PlantInit *plant;
    u16 model;

    flags[holeNo + 1] = 1;
    plantObj = omGetGroupMember(0, holeNo);
    plantObj->func_ptr = func;
    work = plantObj->data;
    plant = work->plant;
    plant->state = 0;
    plant->slot = holeNo;
    plant->riseTime = whackAPlant_WaveTbl[whackAPlant_WaveNo].riseTime;
    plant->waitTime = whackAPlant_WaveTbl[whackAPlant_WaveNo].waitTime;
    plant->fallTime = whackAPlant_WaveTbl[whackAPlant_WaveNo].fallTime;
    plant->timer = plant->riseTime;
    work->radius = 10.0f;
    model = obj->model[holeNo];
    whackAPlant_ModelPosSet(obj, holeNo, whackAPlant_HolePosTbl[holeNo].x, 0.0f, whackAPlant_HolePosTbl[holeNo].z);
    omSetTra(plantObj, whackAPlant_HolePosTbl[holeNo].x, 0.0f, whackAPlant_HolePosTbl[holeNo].z);
    Hu3DMotionCopy(model, obj->motion[3]);
    Hu3DMotionAttrChange(model, 2, 0);
    Hu3DModelAttrChange(model, 4, 0);
    plant->model = model;
    return plantObj;
}

// state: 0 = comes up, 1 = waits, 2 = goes down, 3 = was hit and goes down.
typedef struct { u16 state; u16 model; u16 slot; u16 timer; u16 riseTime; u16 waitTime; u16 fallTime; } Plant;
typedef struct { char pad_00[0x34]; f32 height; char pad_38[0x10]; f32 radius; char pad_4C[0x1C]; Plant *plant; } PlantWork;
typedef struct { s16 waveF; s16 holeF[13]; f32 holeLight[1]; } PlantData;
void whackAPlant_ModelRotSet(omObjData* arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4);
f32 whackAPlant_AngleGet(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void omSetGroupFlagBit(s16 group, u32 stat);

extern u16 D_800ED624[];
// Moves a plant: it comes out, waits and goes back.
void whackAPlant_PlantMain(omObjData *obj) {
    PlantWork *work = obj->data;
    Plant *plant = work->plant;
    u16 slot = plant->slot;
    s16 model = whackAPlant_PlantObj->model[slot];
    PlantData *data = whackAPlant_PlantObj->data;
    f32 height;
    f32 angle;

    switch (plant->state) {
        case 0:
            plant->timer--;
            height = 170.0f / plant->riseTime * (plant->riseTime - plant->timer);
            whackAPlant_ModelPosSet(whackAPlant_PlantObj, slot, whackAPlant_HolePosTbl[slot].x, height, whackAPlant_HolePosTbl[slot].z);
            omSetTra(obj, whackAPlant_HolePosTbl[slot].x, height, whackAPlant_HolePosTbl[slot].z);
            angle = whackAPlant_AngleGet(whackAPlant_HolePosTbl[slot].x, whackAPlant_HolePosTbl[slot].z, whackAPlant_PlayerObj->trans.x, whackAPlant_PlayerObj->trans.z);
            if (angle != 1000.0f) {
                whackAPlant_ModelRotSet(whackAPlant_PlantObj, slot, 0.0f, angle, 0.0f);
                omSetRot(obj, 0.0f, angle, 0.0f);
            }
            work->height = work->radius = ((f32) plant->riseTime - plant->timer) / plant->riseTime * 55.0f;
            Hu3DModelScaleSet(whackAPlant_StageObj->model[slot + 10], (f32) (plant->riseTime - plant->timer) / plant->riseTime, 0.7f, (f32) (plant->riseTime - plant->timer) / plant->riseTime);
            data->holeLight[slot] = (f32) (plant->riseTime - plant->timer) / plant->riseTime * 0.5f + 0.5f;
            if (plant->timer == 0) {
                plant->timer = plant->waitTime;
                plant->state = 1;
                if (rand8() & 1) {
                    Hu3DMotionCopy(model, whackAPlant_PlantObj->motion[1]);
                    Hu3DMotionAttrChange(model, 2, 2);
                } else {
                    Hu3DMotionCopy(model, whackAPlant_PlantObj->motion[0]);
                    Hu3DMotionAttrChange(model, 2, 2);
                }
            }
            break;
        case 1:
            angle = whackAPlant_AngleGet(whackAPlant_HolePosTbl[slot].x, whackAPlant_HolePosTbl[slot].z, whackAPlant_PlayerObj->trans.x, whackAPlant_PlayerObj->trans.z);
            if (angle != 1000.0f) {
                whackAPlant_ModelRotSet(whackAPlant_PlantObj, slot, 0.0f, angle, 0.0f);
                omSetRot(obj, 0.0f, angle, 0.0f);
            }
            if (--plant->timer == 5) {
                Hu3DMotionShiftSet(model, Hu3DModelMotionGet(whackAPlant_PlantObj->motion[2]), 0, 5, 0);
            }
            if (plant->timer == 0) {
                plant->timer = plant->fallTime;
                plant->state = 2;
            }
            break;
        case 2:
        case 3:
            plant->timer--;
            height = 170.0f / plant->fallTime * plant->timer;
            whackAPlant_ModelPosSet(whackAPlant_PlantObj, slot, whackAPlant_HolePosTbl[slot].x, height, whackAPlant_HolePosTbl[slot].z);
            omSetTra(obj, whackAPlant_HolePosTbl[slot].x, height, whackAPlant_HolePosTbl[slot].z);
            Hu3DModelScaleSet(whackAPlant_StageObj->model[slot + 10], (f32) plant->timer / plant->fallTime, 0.7f, (f32) plant->timer / plant->fallTime);
            data->holeLight[slot] = (f32) plant->timer / plant->fallTime * 0.5f + 0.5f;
            if (plant->timer == 0) {
                Hu3DModelAttrChange(whackAPlant_PlantObj->model[slot], 4, 4);
                Hu3DModelAttrChange(whackAPlant_StageObj->model[slot + 10], 4, 4);
                data->holeF[plant->slot] = 0;
                whackAPlant_PlantObj->work[1]--;
                if (whackAPlant_PlantObj->work[1] == 0) {
                    if (D_800ED624[4] == 0) {
                        omSetObjFlagBit(whackAPlant_PlantObj, 1);
                    } else {
                        omSetGroupFlagBit(1, 1);
                    }
                }
                omSetTra(obj, 1000.0f, 1000.0f, 1000.0f);
                obj->func_ptr = NULL;
                if (plant->state != 3) {
                    whackAPlant_PlantNum--;
                    if (whackAPlant_PlantNum == 0 && whackAPlant_WaveNo == 8) {
                        HuAudSeqFadeOut(40);
                        whackAPlant_GameState = 2;
                        whackAPlant_ResultState = 0;
                        Hu3DModelAttrChange(whackAPlant_PlayerObj->model[1], 4, 4);
                        whackAPlant_PlayerObj->model[1] = 0;
                        whackAPlant_PlayerObj->func_ptr = whackAPlant_PlayerReturnMain;
                    }
                }
            } else {
                work->height = work->radius = plant->timer * 55.0f / plant->fallTime;
            }
            break;
    }
}

typedef struct { u16 state; u16 model; u16 slot; u16 timer; u16 riseTime; u16 waitTime; u16 hitTime; } HitPlant;
typedef struct { char pad_00[0x68]; HitPlant *plant; } HitPlantWork;
typedef struct { u16 jumpState; char pad_02[4]; u16 combo; char pad_08[0x1C]; u16 hitF; } HitExtra;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[0x12]; s8 port; char pad_57[0x8D]; HitExtra *child; } HitWork;
void whackAPlant_StarCreate(s16 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void whackAPlant_CoinCreate(u16 arg0);

// 36 = all plants were hit.
extern u16 whackAPlant_HitNum;
// Called when the player touches a plant. Only a player who is falling hits it.
s32 whackAPlant_PlayerHitPlant(omObjData *obj, void *plantObj) {
    omObjData *target = plantObj;
    HitWork *work = obj->data;
    HitExtra *extra = work->child;
    HitPlant *plant = ((HitPlantWork *) target->data)->plant;
    s32 state;
    u16 model = whackAPlant_PlantObj->model[plant->slot];
    s32 kind;

    state = plant->state;
    if (state == 3) {
        return 1;
    }
    if (work->fallSpeed >= 0.0f && work->fallSpeed < 1000.0f) {
        if (state != 2) {
            Hu3DMotionCopy(model, whackAPlant_PlantObj->motion[2]);
            Hu3DMotionAttrChange(model, 2, 0);
        }
        if (plant->state < 2) {
            whackAPlant_PlantNum--;
            if (whackAPlant_PlantNum == 0 && whackAPlant_WaveNo == 8) {
                HuAudSeqFadeOut(40);
                whackAPlant_GameState = 2;
                whackAPlant_ResultState = 0;
                Hu3DModelAttrChange(whackAPlant_PlayerObj->model[1], 4, 4);
                whackAPlant_PlayerObj->model[1] = 0;
                whackAPlant_PlayerObj->func_ptr = whackAPlant_PlayerReturnMain;
            }
        } else if (plant->state == 2) {
            whackAPlant_PlantNum--;
            if (whackAPlant_PlantNum == 0 && whackAPlant_WaveNo == 8) {
                HuAudSeqFadeOut(40);
                whackAPlant_GameState = 2;
                whackAPlant_ResultState = 0;
                Hu3DModelAttrChange(whackAPlant_PlayerObj->model[1], 4, 4);
                whackAPlant_PlayerObj->model[1] = 0;
                whackAPlant_PlayerObj->func_ptr = whackAPlant_PlayerReturnMain;
            }
        }
        plant->state = 3;
        plant->timer = plant->hitTime;
        omVibrate((s16) whackAPlant_PlayerNo, 5, 0, 5);
        whackAPlant_HitNum++;
        MgPlayerMotionSet(obj, 6);
        work->speed = 0.0f;
        extra->hitF = 1;
        if (ContStkX[work->port] != 0 || ContStkY[work->port] != 0) {
            work->angle = atan2df(-(f32) ContStkX[work->port], ContStkY[work->port]) + 180.0f;
            MgStickSmoothReset(obj);
        }
        if (ContBtn[work->port] & 0x8000) {
            kind = 2;
            MgAirStickDiv = 3.0f;
            MgGravity = 0.13f;
            work->fallSpeed = -1.35f;
            extra->jumpState = kind;
            extra->combo++;
            whackAPlant_StarCreate(8, extra->combo * 0.5f + 0.5f, target->trans.x, obj->trans.y, target->trans.z);
            HuAudFXPlayPlayerChecked(extra->combo + 577, 0);
            whackAPlant_CoinCreate(plant->slot);
        } else {
            MgAirStickDiv = 4.0f;
            work->fallSpeed = -1.2f;
            MgGravity = 0.14f;
            extra->jumpState = 1;
            extra->combo++;
            whackAPlant_StarCreate(8, extra->combo * 0.5f + 0.5f, target->trans.x, obj->trans.y, target->trans.z);
            HuAudFXPlayPlayerChecked(extra->combo + 577, 0);
            whackAPlant_CoinCreate(plant->slot);
        }
    } else {
        return 0;
    }
    return 1;
}

typedef struct { u16 no; f32 radius; s16 timer; f32 scale; f32 fallSpeed; f32 fallRate; s16 num; } StarWorkInit;
void whackAPlant_StarMain(omObjData *arg0);

// Ring of stars at a plant that was hit.
void whackAPlant_StarCreate(s16 num, f32 scale, f32 x, f32 y, f32 z) {
    u16 *flags = whackAPlant_PlantObj->data;
    omObjData *obj;
    StarWorkInit *work;
    s16 *model;
    u16 no;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (flags[i + 11] == 0) {
            no = i;
            flags[i + 11] = 1;
            break;
        }
    }
    if (i == 3) {
        return;
    }
    obj = omAddObj(0xC, 0, 0, -1, whackAPlant_StarMain);
    work = obj->data = HuMemAllocTag(0x1C, 0x7918);
    omSetTra(obj, x, y, z);
    work->timer = 10;
    work->radius = 20.0f;
    work->no = no;
    work->scale = scale;
    work->fallSpeed = 0.0f;
    work->fallRate = 1.72f;
    work->num = num;
    model = &whackAPlant_PlantObj->model[no * 8 + 9];
    for (i = 0; i < 8; i++, model++) {
        Hu3DModelAttrChange(*model, 4, 0);
    }
}

typedef struct { u16 no; f32 radius; u16 timer; f32 scale; f32 fallSpeed; f32 fallRate; s16 num; } StarWork;

// Moves the stars of a hit until they are gone.
void whackAPlant_StarMain(omObjData *obj) {
    StarWork *work = obj->data;
    s16 *model = &whackAPlant_PlantObj->model[work->no * 8 + 9];
    s16 *flags = whackAPlant_PlantObj->data;
    f32 angle;
    f32 x;
    f32 z;
    s32 i;

    if (--work->timer == 0) {
        for (i = 0; i < 8; i++) {
            Hu3DModelAttrChange(*model++, 4, 4);
        }
        flags[work->no + 11] = 0;
        omDelObj(obj);
        return;
    }
    obj->trans.y -= work->fallSpeed;
    work->fallSpeed *= work->fallRate;
    for (i = 0; i < 8; i++) {
        angle = i * 45.0f;
        x = cosdf(angle) * work->radius;
        z = sindf(angle) * work->radius;
        Hu3DModelPosSet(*model, x + obj->trans.x, obj->trans.y, z + obj->trans.z);
        Hu3DModelScaleSet(*model, work->scale, work->scale, work->scale);
        model++;
    }
    work->radius += 25.0f;
}

typedef struct { s16 no; s16 state; f32 speed; s16 timer; } CoinWorkInit;
void HmfSprAttrChange(s16 index, u8 arg1, u8 arg2);
void HmfSprFrameSet(s16 index, u16 arg1);

void whackAPlant_CoinMain(omObjData *arg0);
// Lets a coin appear above this hole.
void whackAPlant_CoinCreate(u16 holeNo) {
    s32 model;
    s32 i;
    omObjData *obj;
    CoinWorkInit *work;

    for (i = 0; i < 9; i++) {
        if ((u8) whackAPlant_CoinUseF[i] == 0) {
            break;
        }
    }
    if (i != 9) {
        obj = omAddObj(0xC, 1, 0, 1, whackAPlant_CoinMain);
        obj->data = HuMemAllocTag(0xC, 0x7918);
        omSetTra(obj, whackAPlant_HolePosTbl[holeNo].x, 370.0f, whackAPlant_HolePosTbl[holeNo].z);
        omSetSca(obj, 2.0f, 2.0f, 2.0f);
        work = obj->data;
        work->state = 0;
        work->speed = 20.0f;
        work->timer = 0;
        work->no = i;
        whackAPlant_CoinUseF[i] = 1;
        model = obj->model[0] = HmfSprData[whackAPlant_CoinSprite[i]].model;
        Hu3DModelAttrChange(model, 4, 0);
        HmfSprAttrChange(whackAPlant_CoinSprite[i], 3, 0);
        HmfSprFrameSet(whackAPlant_CoinSprite[i], 0);
    }
}

typedef struct { u16 no; u16 state; f32 speed; u16 timer; } CoinWork;

// The coin goes up, then a flash is shown and the coin is counted.
void whackAPlant_CoinMain(omObjData *obj) {
    CoinWork *work = obj->data;
    s32 state = obj->signals;

    if (state != 0) {
        obj->signals = 0;
        switch (state) {
            case 1:
                if (work->state != 1) {
                    work->timer = 15;
                }
                break;
        }
    }
    work->timer++;
    switch (work->state) {
        case 0:
            omSetTra(obj, obj->trans.x, obj->trans.y + work->speed, obj->trans.z);
            work->speed *= 0.85f;
            if (work->timer == 16) {
                work->state = 1;
                work->timer = 0;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                obj->model[0] = HmfSprData[whackAPlant_FlashSprite[work->no]].model;
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                omSetSca(obj, 4.0f, 4.0f, 4.0f);
                HmfSprAttrChange(whackAPlant_FlashSprite[work->no], 3, 0);
                HmfSprFrameSet(whackAPlant_FlashSprite[work->no], 0);
                whackAPlant_CounterObj->work[3]++;
                omSetObjFlagBit(whackAPlant_CounterObj, 1);
                GwPlayer[whackAPlant_PlayerNo].coins_mg++;
                HuAudFXPlayPlayerChecked(0xFC, 0);
            }
            break;
        case 1:
            if (work->timer == 16) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                whackAPlant_CoinUseF[work->no] = 0;
                omDelObj(obj);
                if (whackAPlant_PlantObj->work[1] == 0 && D_800ED624[4] == 0) {
                    omSetObjFlagBit(whackAPlant_PlantObj, 1);
                }
            }
            break;
    }
}

// Creates the sprites for the number of coins.
void whackAPlant_CounterInit(omObjData* obj) {
    whackAPlant_CoinIconSprite = InitEspriteSlot(whackAPlant_CoinIcon, 0, 1);
    espPriSet(whackAPlant_CoinIconSprite, 0x8000);
    whackAPlant_TensSprite = InitEspriteSlot(whackAPlant_DigitSprite, 0, 1);
    whackAPlant_OnesSprite = InitEspriteSlot(whackAPlant_DigitSprite, 0, 1);
    espPriSet(whackAPlant_TensSprite, 0x8000);
    espPriSet(whackAPlant_OnesSprite, 0x8000);
    SetBasicSpritePos(whackAPlant_CoinIconSprite, 0x8E, 0x20);
    SetBasicSpritePos(whackAPlant_TensSprite, 0xA2, 0x20);
    SetBasicSpritePos(whackAPlant_OnesSprite, 0xAA, 0x20);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    obj->scale.y = 1.0f;
    obj->func_ptr = &whackAPlant_CounterMain;
}

// Coin counter. The digits stretch when a coin is added.
void whackAPlant_CounterMain(omObjData* obj) {
    s32 signal;
    u32 tens;
    s32 coin;
    
    signal = obj->signals;
    
    if (signal != 0) {
        obj->signals = 0;
        if (signal == 1) {
            obj->work[0] += obj->work[3];
            obj->work[3] = 0;
            obj->work[1] = 2;
            obj->scale.y = 1.0f;
        }
    }
    
    switch (obj->work[1]) {
    case 2:
        obj->scale.y += 0.3f;
        if (obj->scale.y >= 2.4f) {
            obj->work[1] = 4;
            obj->scale.y = 2.4f;
        }
        break;

    case 4:
        obj->scale.y -= 0.3f;
        if (obj->scale.y <= 1.0f) {
            obj->work[1] = 0;
            obj->scale.y = 1.0f;
        }
        break;
    }

    coin = obj->work[0];
    tens = obj->work[0];
    tens = tens / 10;
    espAnimFrameSet(whackAPlant_TensSprite, tens, 0);
    espAnimFrameSet(whackAPlant_OnesSprite, coin - (tens * 0xA), 0);
    SetBasicSpriteSize(whackAPlant_TensSprite, 1.0f, obj->scale.y);
    SetBasicSpriteSize(whackAPlant_OnesSprite, 1.0f, obj->scale.y);
    SetBasicSpritePos(whackAPlant_TensSprite, 0xA0, 32.0f - ((obj->scale.y - 1.0f) * 6.0f));
    SetBasicSpritePos(whackAPlant_OnesSprite, 0xB0, 32.0f - ((obj->scale.y - 1.0f) * 6.0f));
}

// The same sound in the opening.
extern s32 whackAPlant_PipeSeTimer;

// Runs the opening until the game starts.
void whackAPlant_StartMain(void) {

    switch ((u16) *whackAPlant_StartState) {
    case 0:
        *whackAPlant_StartState = 1;
        return;
    case 1:
        if (WipeStatGet() == 0) {
            *whackAPlant_StartState = 2;
            PlayMusic(0x1F);
            whackAPlant_PipeSeTimer = 0x3C;
            return;
        }
    default:
        return;
    case 2:
        if (whackAPlant_PipeSeTimer != 0) {
        whackAPlant_PipeSeTimer -= 1;
            if (whackAPlant_PipeSeTimer == 0) {
                HuAudFXPlayPlayerChecked(0x24B, 0);
                return;
            }
        }
        break;
    case 3:
        if (whackAPlant_PipeSeTimer != 0) {
            whackAPlant_PipeSeTimer -= 1;
            if (whackAPlant_PipeSeTimer == 0) {
                HuAudFXPlayPlayerChecked(0x24B, 0);
            }
        }
        *whackAPlant_StartState = 4;
        GMesCreate(0);
        return;
    case 4:
        if (whackAPlant_PipeSeTimer != 0) {
            whackAPlant_PipeSeTimer -= 1;
            if (whackAPlant_PipeSeTimer == 0) {
                HuAudFXPlayPlayerChecked(0x24B, 0);
            }
        }
        if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
            whackAPlant_GameState = 1;
            mgPlayStat = 1;
            whackAPlant_PlayerObj->func_ptr = whackAPlant_PlayerMain;
        }
        break;
    }
}

extern u16 whackAPlant_ResultTimer;
extern s16 whackAPlant_VoiceNo;

// Finish message, camera to the front, then music and motion for the number of hits.
void whackAPlant_ResultMain(void) {
    switch ((u16) whackAPlant_ResultState) {
        case 0:
            if (whackAPlant_FinishMesF == 0) {
                if (whackAPlant_IslandF == 0) {
                    if (whackAPlant_CounterObj->work[0] == 0) {
                        GMesCreate(14);
                    } else {
                        GMesCreate(2);
                    }
                } else {
                    GMesCreate(2);
                    whackAPlant_ResultState = 11;
                }
                whackAPlant_FinishMesF = 1;
            }
            break;
        case 1:
            whackAPlant_ResultTimer = 30;
            whackAPlant_ResultState = 2;
            break;
        case 2:
            whackAPlant_CameraPos.x += 0.0f;
            whackAPlant_CameraPos.y += -26.666666f;
            whackAPlant_CameraPos.z += -14.8f;
            whackAPlant_CameraTarget.x += 0.0f;
            whackAPlant_CameraTarget.y += 9.0f;
            whackAPlant_CameraTarget.z += -9.333333f;
            whackAPlant_CameraUp.x += 0.0f;
            whackAPlant_CameraUp.y += 0.011028979f;
            whackAPlant_CameraUp.z += 0.024771493f;
            if (--whackAPlant_ResultTimer == 0) {
                whackAPlant_ResultState = 5;
            }
            break;
        case 5:
            if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                if (whackAPlant_HitNum == 0) {
                    MgPlayerMotionSet(whackAPlant_PlayerObj, 14);
                    PlayMusic(52);
                    whackAPlant_ResultTimer = 96;
                    whackAPlant_ResultState = 10;
                    whackAPlant_VoiceNo = 0x44A;
                    whackAPlant_VoiceWait = 18;
                } else if (whackAPlant_HitNum < 10) {
                    MgPlayerMotionSet(whackAPlant_PlayerObj, 13);
                    whackAPlant_ResultTimer = 96;
                    whackAPlant_ResultState = 10;
                    PlayMusic(53);
                    whackAPlant_VoiceNo = -1;
                    whackAPlant_VoiceWait = 0;
                } else if (whackAPlant_HitNum != 36) {
                    MgPlayerMotionSet(whackAPlant_PlayerObj, 13);
                    PlayMusic(51);
                    whackAPlant_ResultTimer = 96;
                    whackAPlant_ResultState = 10;
                    whackAPlant_VoiceNo = 0x451;
                    whackAPlant_VoiceWait = 36;
                } else {
                    MgPlayerMotionSet(whackAPlant_PlayerObj, 13);
                    PlayMusic(55);
                    whackAPlant_ResultTimer = 96;
                    whackAPlant_ResultState = 10;
                    whackAPlant_VoiceNo = 0x451;
                    whackAPlant_VoiceWait = 48;
                }
            }
            break;
        case 10:
            if (whackAPlant_VoiceWait != 0 && --whackAPlant_VoiceWait == 0) {
                HuAudFXPlayPlayerChecked(GwPlayer[whackAPlant_PlayerNo].character + whackAPlant_VoiceNo, 0);
            }
            if (--whackAPlant_ResultTimer == 0) {
                whackAPlant_ResultState = 7;
                MgPlayerMotionSet(whackAPlant_PlayerObj, 0);
                whackAPlant_ResultTimer = 90;
                whackAPlant_PlayerObj->func_ptr = whackAPlant_PlayerExitMain;
            }
            break;
        case 7:
            if (--whackAPlant_ResultTimer == 0) {
                whackAPlant_ResultState = 8;
                InitFadeOut(0, 20);
            }
            break;
        case 8:
            if (WipeStatGet() == 0) {
                whackAPlant_EndF = 1;
            }
            break;
        case 11:
            if (GMesWait() != 1) {
                whackAPlant_ResultState = 8;
                InitFadeOut(0, 20);
            }
            break;
    }
}

// Leaves the overlay at the end, or when the system asks for it.
void whackAPlant_ExitWatch(void) {
    if ((whackAPlant_EndF != 0) || (omSysExitReq != 0)) {
        whackAPlant_OvlReturn(131);
        HuAudSeqFadeOut(40);
    }
}

// Makes the ground at a hole darker or brighter.
void whackAPlant_HoleLightSet(s16 modelNo, f32 light) {
    HmfData *hmf = HmfModelData[modelNo].hmf;
    s16 count = hmf->vtxNum;
    HmfVtx *vtx = hmf->vtxBuf[Hu3DBufNo];
    s16 i;

    for (i = 0; i < count; i++, vtx++) {
        vtx->col.r = (s32) (light * 210.0f);
        vtx->col.g = (s32) (light * 255.0f);
        vtx->col.b = (s32) (light * 210.0f);
    }
}

typedef struct { char pad_00[2]; s16 holeNo; char pad_04[0x10]; u16 comTimer; char pad_16[2]; f32 comAngle; f32 comDist; f32 comHole; u16 hitF; } ComExtra;
typedef struct { char pad_00[0x56]; s8 padNo; char pad_57[0x11]; u16 *plantState; char pad_6C[0x78]; ComExtra *extra; } ComWork;
f32 whackAPlant_ComPlantFind(f32 arg0, f32 arg1, u16 arg2, f32 *arg3, u16 *arg4);
u16 whackAPlant_ComWaitGet(void);

// Computer player: jumps to the nearest plant.
void whackAPlant_ComMain(omObjData *obj) {
    f32 distance;
    u16 hole;
    f32 nextDistance;
    u16 nextHole;
    ComWork *work = obj->data;
    ComExtra *extra = work->extra;
    f32 x = obj->trans.x;
    f32 z = obj->trans.z;
    omObjData *plant;
    u16 level;
    u16 inside;
    u16 chance;
    u16 anim;
    f32 angle;

    ContStkX[work->padNo] = ContStkY[work->padNo] = ContBtnTrg[work->padNo] = 0;
    level = GwPlayer[whackAPlant_PlayerNo].cpu_difficulty;
    inside = 0;
    switch (level) {
        case 0:
            chance = 20;
            break;
        case 1:
            chance = rand8() % 90;
            break;
        case 2:
            chance = rand8() % 50;
            break;
        case 3:
            chance = rand8() % 30;
            break;
    }
    if ((x > -320.0f) & (x < 320.0f)) {
        if ((z > -320.0f) & (z < 320.0f)) {
            inside = 1;
        }
    }
    if (inside == 0) {
        angle = atan2df(-z, x);
        ContStkX[work->padNo] = -cosdf(angle) * 80.0f;
        ContStkY[work->padNo] = -sindf(angle) * 80.0f;
        ContBtnTrg[work->padNo] |= 0x8000;
        ContBtn[work->padNo] |= 0x8000;
        return;
    }
    anim = MgPlayerStateGet(obj);
    if (extra->comTimer == 0) {
        angle = whackAPlant_ComPlantFind(x, z, 0xFFFF, &distance, &hole);
        extra->comAngle = angle;
        extra->comTimer = whackAPlant_ComWaitGet();
        extra->comDist = distance;
        extra->comHole = hole;
    } else {
        angle = extra->comAngle;
        distance = extra->comDist;
        hole = extra->comHole;
        extra->comTimer--;
    }
    if (angle >= 1000.0f) {
        return;
    }
    if (whackAPlant_ComPlantFind(whackAPlant_HolePosTbl[hole].x, whackAPlant_HolePosTbl[hole].z, hole, &nextDistance, &nextHole) != 1000.0f) {
        if ((nextDistance > 450.0f) & (anim == 32)) {
            if (chance < 10) {
                ContBtn[work->padNo] |= 0x8000;
            }
        }
    }
    if (distance < 150.0f) {
        if (extra->holeNo != hole || (plant = omGetGroupMember(0, extra->holeNo), *((ComWork *) plant->data)->plantState != 0) || plant->trans.y > 70.0f) {
            ContBtnTrg[work->padNo] |= 0x8000;
        }
    }
    switch (level) {
        case 0:
            distance *= 2.0f;
            if (distance > 80.0f) {
                distance = rand8() % 20 + 16;
            }
            if (extra->hitF != 0) {
                ContStkX[work->padNo] = ContStkY[work->padNo] = 0;
                return;
            }
            ContStkX[work->padNo] = cosdf(angle) * distance;
            ContStkY[work->padNo] = -sindf(angle) * distance;
            break;
        case 1:
            distance *= 2.0f;
            if (distance > 80.0f) {
                distance = rand8() % 30 + 16;
            }
            if (extra->hitF != 0) {
                ContStkX[work->padNo] = ContStkY[work->padNo] = 0;
                if (rand8() % 10 >= 8) {
                    extra->hitF = 0;
                }
                return;
            }
            ContStkX[work->padNo] = cosdf(angle) * distance;
            ContStkY[work->padNo] = -sindf(angle) * distance;
            break;
        case 2:
            distance *= 2.0f;
            if (distance > 80.0f) {
                distance = rand8() % 26 + 30;
            }
            ContStkX[work->padNo] = cosdf(angle) * distance;
            ContStkY[work->padNo] = -sindf(angle) * distance;
            break;
        case 3:
            distance *= 2.0f;
            if (distance > 80.0f) {
                distance = 80.0f;
            }
            ContStkX[work->padNo] = cosdf(angle) * distance;
            ContStkY[work->padNo] = -sindf(angle) * distance;
            break;
    }
}

typedef struct { char pad_00[0x68]; u16 *state; } PlantStatePtr;

// Nearest plant that was not hit. Returns the angle to it, 1000 = none.
f32 whackAPlant_ComPlantFind(f32 x, f32 z, u16 skipHole, f32 *distOut, u16 *holeOut) {
    u16 found = 0;
    u16 *flags = whackAPlant_PlantObj->data;
    omObjData **objs;
    f32 dx;
    f32 dz;
    f32 dist;
    u16 holeNo;
    s32 i;

    *holeOut = 9;
    *distOut = 10000.0f;
    if (flags[0] != 0) {
        objs = omGetGroupMemberList(0);
        holeNo = rand8() % 9 - 1;
        for (i = 0; i < 9; i++) {
            holeNo++;
            if (holeNo == 9) {
                holeNo -= 9;
            }
            if (holeNo != skipHole && flags[holeNo + 1] != 0 && *((PlantStatePtr *) objs[holeNo]->data)->state != 3) {
                dx = whackAPlant_HolePosTbl[holeNo].x - x;
                dz = whackAPlant_HolePosTbl[holeNo].z - z;
                dist = kmc_sqrtf(dx * dx + dz * dz);
                if (dist < *distOut) {
                    *distOut = dist;
                    *holeOut = holeNo;
                    found = 1;
                }
            }
        }
        if (found == 1) {
            return atan2df(whackAPlant_HolePosTbl[*holeOut].z - z, whackAPlant_HolePosTbl[*holeOut].x - x);
        }
    }
    return 1000.0f;
}

// Random frames until a computer player looks for a plant again.
u16 whackAPlant_ComWaitGet(void) {
    u16 range;

    switch (GwPlayer[whackAPlant_PlayerNo].cpu_difficulty) {
        case 0:
            range = 15;
            break;
        case 1:
            range = 10;
            break;
        case 2:
            range = (u8) ((rand8() & 0xFF) % 10) + 5;
            break;
        case 3:
            rand8();
            return 0;
    }
    return (rand8() & 0xFF) % range;
}
