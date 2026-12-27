// Ghost Guess: eight Boos fly in a circle around the player. One of them is the leader, the others copy its movements
// a little later. The player must hit the leader.

#include "common.h"
#include "GhostGuess.h"

// 0 = opening, 1 = the Boos appear, 2 and 3 = start, 4 = game, 5 = a Boo was hit, 6 = right, 7 = right and finished, 8
// to 15 = wrong: a Boo comes and swallows the player, 16 = end on Minigame Island, 17 = result, 18 = fade out.
s32 ghostGuess_GameState = 0;
// Gets smaller during the game.
f32 ghostGuess_CircleRadius = 362.5f;
// Played for Minigame Island.
s32 ghostGuess_IslandF = 0;
// Sounds that are stopped at the end. No sound is ever put in here.
s32 ghostGuess_UnusedSe[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
s32 ghostGuess_LeaderNo = 0;
s32 ghostGuess_HitNo = 0;
// Boo that is nearest to the player.
s32 ghostGuess_NearNo = 0;
// Always 1.
s32 ghostGuess_CircleDir = 1;
// Computer level of the player. Also sets the speed of the Boos.
s32 ghostGuess_Level = 0;
// For each level.
f32 ghostGuess_CircleSpeed[] = { 0.8f, 0.9f, 1.2f, 1.5f };
// For each level.
f32 ghostGuess_SwaySpeed[] = { 5.625f, 5.0f, 4.0f, 3.0f };
s32 ghostGuess_WinF = 0;
// 10 coins at most, one less for every two movements of the leader. It is the number of coins shown; the player always
// gets 10.
s32 ghostGuess_PrizeCoinNum = 10;
s16 ghostGuess_BackFileNo[] = { 1, 2 };
s32 ghostGuess_StartTime = 60;
s32 ghostGuess_ResultTime = 0;
// Value of ResultTime when the finish message was gone.
s32 ghostGuess_ResultStart = 0;
s32 ghostGuess_SkipF = 0;
s32 ghostGuess_StartSe = 0;
s32 ghostGuess_PrizeFallSpeed = 0;
f32 ghostGuess_ComAngle = 0.0f;
f32 ghostGuess_JumpSpeed = 1.47f;
f32 ghostGuess_CircleAngle = 0.0f;
f32 ghostGuess_SwingAngle = 0.0f;
s32 ghostGuess_StateTime = 50;
s32 ghostGuess_LeaderMoveNum = 0;

void omVibrate(s16 player, s16 duration, s16 off, s16 on);
s32 MgPlayerStateGet(omObjData *obj);

void ghostGuess_MainInit(omObjData *arg0);
void ghostGuess_StageInit(omObjData *arg0);
void ghostGuess_BackInit(omObjData *arg0);
void ghostGuess_PrizeInit(omObjData *arg0);
void ghostGuess_PlayerInit(omObjData *arg0);
void ghostGuess_TeresaCreate(omObjData *arg0);
extern omObjData *ghostGuess_MainObj;
extern omObjData *ghostGuess_PlayerObj;
extern omObjData *ghostGuess_BackObj;
extern omObjData *ghostGuess_TeresaObj;
// Set, but never read.
extern s16 ghostGuess_UnusedValue;
// Set, but never read.
extern s16 ghostGuess_UnusedTime;
extern s32 ghostGuess_PlayerNo;
extern omObjData *MgFloorObjs[];
extern u16 MgObjNum;

extern f32 MgAccelDiv;
extern f32 MgFriction;
extern f32 MgJumpSpeed;
extern f32 MgGravity;
extern f32 MgAirStickDiv;
extern f32 MgTurnDiv;
extern f32 MgStickSpeedDiv;
extern f32 MgSpeedMax;
extern f32 MgSpeedRun;
extern f32 MgSpeedWalk;
extern f32 MgSpeedSlow;
extern f32 MgSpeedStop;
extern f32 MgFallTimeMax;
extern f32 mgAirSpeedScaleDef;
extern f32 MgFallSpeedStart;
// Sets the values of the player movement and creates all objects.
void ghostGuess_OvlEntry(void) {
    s16 i;
    u8 cameraNo;

    Hu3DAnimInit(0x32);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    cameraNo = omCameraViewAdd();
    ScissorSet(cameraNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    ghostGuess_UnusedValue = 0;
    ghostGuess_UnusedTime = 3600;
    mgPlayStat = 1;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    ghostGuess_PlayerNo = i;
    MgAccelDiv = 15.0f;
    MgFriction = 0.5f;
    MgJumpSpeed = 1.47f;
    MgGravity = 0.15f;
    MgAirStickDiv = 7.0f;
    MgTurnDiv = 30.0f;
    MgStickSpeedDiv = 3.3333333f;
    MgSpeedMax = 18.0f;
    MgSpeedRun = 13.5f;
    MgSpeedWalk = 9.0f;
    MgSpeedSlow = 4.5f;
    MgSpeedStop = 0;
    MgFallTimeMax = 1.7f;
    mgAirSpeedScaleDef = 0.5f;
    MgFallSpeedStart = 0.147f;
    ghostGuess_IslandF = _CheckFlag(FLAG_ISLAND);
    ghostGuess_Level = GwPlayer[ghostGuess_PlayerNo].cpu_difficulty;
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    ghostGuess_MainObj = omAddObj(1, 0, 0, -1, ghostGuess_MainInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(2, 1, 0, -1, ghostGuess_StageInit);
    ghostGuess_BackObj = omAddObj(5, 4, 0, -1, ghostGuess_BackInit);
    ghostGuess_PlayerObj = MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 9, 0x3C, -1, ghostGuess_PlayerInit);
    omAddObj(4, 1, 0, -1, ghostGuess_PrizeInit);
    ghostGuess_TeresaObj = omAddObj(2, 0, 0, -1, ghostGuess_TeresaCreate);
}

// Loads the picture of the frame and sets up the camera.
void ghostGuess_MainInit(omObjData* obj) {
    s32 anim;
    void* data;

    obj->func_ptr = &ghostGuess_Main;
    data = DataRead(0x1C000A);
    anim = SprAnimRead(data);
    DataClose(data);
    ghostGuess_FrameSprite = SprCreate(1, 0);
    SprAnimSet(ghostGuess_FrameSprite, 0, anim, 0);
    SprAttrSet(ghostGuess_FrameSprite, 0, 0x9000);
    SprScaleSet(ghostGuess_FrameSprite, 0, 1.0f, 1.0f);
    SprPosSet(ghostGuess_FrameSprite, 0, 160, 120);
    ghostGuess_CameraInit();
}

// Leaves the overlay when the fade is over.
void ghostGuess_ExitWait(void) {
    if (WipeStatGet() == 0) {
        ghostGuess_Dummy();
        omOvlReturnEx(1);
    }
}

// Loads the models of the stage.
void ghostGuess_StageInit(omObjData* obj) {
    unkGlobalStruct_02* work;

    obj->func_ptr = NULL;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 5.0f;
    obj->model[0] = ModelRead(0x1C0000, 0x2DD);
    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 31000);
    obj->data = work;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 0;
    MgObjFlagSet(obj, 4, 1.0f);
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
}

extern u8 D_800EE9A2[];
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

// The background with three copies of a slow moving model, and the fog.
void ghostGuess_BackInit(omObjData *obj) {
    void *work;
    s16 i;

    obj->func_ptr = NULL;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    for (i = 0; i < 2; i++) {
        obj->model[i] = ModelRead(ghostGuess_BackFileNo[i] | 0x1C0000, 0x2D9);
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
    }
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    HmfModelData[obj->model[1]].motionSpeed = 0.2f;
    obj->model[2] = Hu3DModelLink(obj->model[1]);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    HmfModelData[obj->model[2]].motionSpeed = 0.2f;
    Hu3DModelRotSet(obj->model[2], 0.0f, 180.0f, 0.0f);
    Hu3DMotionTimeSet(obj->model[2], Hu3DModelMotionMaxTimeGet(obj->model[1]) * 0.66);
    obj->model[3] = Hu3DModelLink(obj->model[1]);
    Hu3DMotionAttrChange(obj->model[3], 2, 2);
    HmfModelData[obj->model[3]].motionSpeed = 0.2f;
    Hu3DMotionTimeSet(obj->model[3], Hu3DModelMotionMaxTimeGet(obj->model[1]) * 0.33);
    obj->data = work = HuMemAllocTag(0x2C, 0x7918);
    memset(work, 0, 0x2C);
    ((s8 *) work)[4] = 1;
    ((s8 *) work)[5] = 0;
    D_800EE9A2[0] = D_800EE9A2[1] = D_800EE9A2[2] = 0;
    D_800EE9A2[7] = D_800EE9A2[8] = D_800EE9A2[9] = 0xC0;
    D_800EE9A2[11] = 1;
    D_800EE9A2[12] = 0x40;
    D_800EE9A2[13] = 0x40;
    SetFadeInTypeAndTime(0, 0x10);
}

// Entry 0 is the treasure chest, entries 1 to 10 are its coins. For the chest: radius, angle and step = distance,
// direction and step to the player, num = number of coins.
typedef struct {
    s16 unk_00;
    s16 state;
    char pad_04[4];
    s16 timer;
    s16 wait;
    char pad_0C[4];
    Vec pos;
    f32 radius;
    f32 angle;
    f32 step;
    Vec center;
    Vec scale;
    s16 model;
    s16 num;
    s16 startAngle;
    s16 unk_46;
    s16 riseTime;
    char pad_4A[0x16];
} PrizeWork;
// The names that start with Prize are its fields and the entry for the chest.
extern PrizeWork ghostGuess_Prize[];
extern omObjData *ghostGuess_PrizeObj;
extern s16 ghostGuess_PrizeWait;
extern s16 ghostGuess_PrizeState;
extern s16 ghostGuess_PrizeCoinModel;
void ghostGuess_PrizeMain(omObjData *arg0);
u16 HmfSprModelLink(s16 index, s32 arg1);

// Treasure chest and coins for a player who has won.
void ghostGuess_PrizeInit(omObjData *obj) {
    s32 i;
    PrizeWork *coin;

    ghostGuess_PrizeObj = obj;
    ghostGuess_PrizeWait = 1;
    ghostGuess_PrizeState = 0;
    obj->func_ptr = ghostGuess_PrizeMain;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
    obj->model[0] = ModelRead(0x180006, 157);
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    ghostGuess_PrizeCoinModel = ReadImgPackand(33, 644, 8);
    for (i = 1; i < 11; i++) {
        coin = &ghostGuess_Prize[i];
        coin->model = HmfSprData[HmfSprModelLink(ghostGuess_Prize[0].model, 8)].model;
        HmfModelObjAttrSet(coin->model, 0x70000000, 0x70000000);
        coin->wait = 1;
        // Both arms are the same; the compiler merges them after it has chosen the registers, and it chooses others without the if.
        if (i) {
            coin->timer = 0;
        } else {
            coin->timer = 0;
        }
        coin->state = 0;
        coin->scale.x = coin->scale.y = coin->scale.z = 3.0f;
        Hu3DModelScaleSet(coin->model, coin->scale.x, coin->scale.y, coin->scale.z);
    }
}

typedef struct { s32 motNo[5]; } WinMotions;
void ghostGuess_PlayerMain(omObjData *arg0);
s32 ghostGuess_PlayerHitTeresa(omObjData *arg0, omObjData *arg1);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
s32 MgObjTransSet(omObjData *, f32, f32, f32);

// Loads the character with the motions and sets the start values.
void ghostGuess_PlayerInit(omObjData *obj) {
    WinMotions winMot = { { 15, 56, 57, 58, 59 } };
    s32 file = CharFileNoTbl[GwPlayer[ghostGuess_PlayerNo].character].motionDir;
    s32 lowFile = CharFileNoTbl[GwPlayer[ghostGuess_PlayerNo].character].model[1];

    MgPlayerCreate(obj, file, lowFile, ghostGuess_PlayerNo, 0x6D9, 0x6D9);
    obj->func_ptr = ghostGuess_PlayerMain;
    obj->work[0] = obj->work[1] = obj->work[2] = 0;
    obj->work[3] = 45;
    *(s32 (**)(omObjData *, omObjData *)) ((u8 *) obj->data + 0xDC) = ghostGuess_PlayerHitTeresa;
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1A, 0x68D);
    obj->model[6] = LoadFormFile(0x1B, 0x68D);
    obj->model[5] = LoadFormFile(0x1C, 0x68D);
    obj->model[7] = LoadFormFile(0x1E, 0x68D);
    obj->model[8] = LoadFormFile(0x1D, 0x68D);
    MgPlayerMotionRegisterData(obj, 0, file, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, file | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, file | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 5, file | 4, 0, 0);
    MgPlayerMotionRegisterData(obj, 6, file | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 7, file | 6, 1, 0x22);
    MgPlayerMotionRegisterData(obj, 8, file | 9, 1, 0x1D);
    MgPlayerMotionRegisterData(obj, 9, file | 0xA, 1, 0x27);
    MgPlayerMotionRegister(obj, 0xD, file | winMot.motNo[rand8() & 1], 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x11, file | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, file | 0x1C, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x13, file | 0x1D, 2, 0);
    MgPlayerMotionRegisterData(obj, 0xA, file | 0x1E, 1, 0x27);
    MgPlayerMotionRegister(obj, 3, file | 0x60, 1, 0);
    MgPlayerMotionRegister(obj, 4, file | 0x61, 1, 0);
    MgPlayerMotionRegister(obj, 0x15, file | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 0x1E, file | 0x63, 0, 0);
    MgPlayerMotionRegister(obj, 0x1F, file | 0x64, 0, 0);
    MgPlayerMotionRegister(obj, 0x20, file | 0x67, 0, 0);
    MgPlayerMotionRegister(obj, 0x21, file | 0x68, 2, 0);
    MgPlayerMotionRegister(obj, 0x22, file | 0x69, 2, 0);
    MgPlayerMotionRegister(obj, 0x23, file | 0x93, 1, 0);
    MgObjTransSet(obj, 0.0f, 0.0f, 0.0f);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    MgPlayerHitFlagSet(obj, 0, 2);
}

// mode: 1 = normal, 2 = squeezed in y, 3 = squeezed in x, 4 = punched, 5 = flattened by a ground pound, 6 = comes back
// up, 7 = laughs, 9 = vanishes. move is an angle in modes 2 and 3.
typedef struct {
    char pad_00[4]; u8 leaderF; u8 no; u16 mode; u16 faceNo; s16 timer; s16 laughTime; char pad_0E[2];
    Vec pos; Vec rot; Vec scale; Vec move; char pad_40[4]; f32 shadowAngle; f32 shadowX; f32 shadowY; f32 shadowZ;
} Teresa;
// Three faces, and the see-through Boo that is used while the Boos appear.
extern s32 ghostGuess_TeresaModel[];
extern s32 ghostGuess_ShadowModel;
// Used when the player has lost.
extern s32 ghostGuess_ShadowModel2;
extern s32 ghostGuess_SmokeSprite;
// Prepared, but never shown.
extern s32 ghostGuess_NumberSprite;
extern Teresa ghostGuess_TeresaTbl[];
double fmod(double x, double y);
void ghostGuess_TeresaInit(omObjData *arg0);
void ghostGuess_TeresaManagerMain(omObjData *arg0);
void ghostGuess_ObjPtrSet(omObjData* arg0, u32 arg1);

extern omObjData *MgObjs[];
// Creates the Boos and chooses the leader.
void ghostGuess_TeresaCreate(omObjData *obj) {
    void *data;
    omObjData *teresaObj;
    Teresa *teresa;
    s32 sprite;
    s32 number;
    s32 flash;
    s32 i;

    ghostGuess_TeresaModel[0] = (u16) LoadFormFile(0x1C0004, 0x6DD);
    ghostGuess_TeresaModel[1] = (u16) LoadFormFile(0x1C0005, 0x6DD);
    ghostGuess_TeresaModel[2] = (u16) LoadFormFile(0x1C0006, 0x6DD);
    ghostGuess_TeresaModel[3] = (u16) LoadFormFile(0x1C0003, 0x6DD);
    ghostGuess_ShadowModel = (u16) LoadFormFile(0x1C0007, 0x25D);
    ghostGuess_ShadowModel2 = (u16) LoadFormFile(0x1C0008, 0x25D);
    data = DataRead(0x1C0009);
    sprite = SprAnimRead(data);
    DataClose(data);
    ghostGuess_SmokeSprite = SprCreate(8, 0);
    data = DataRead(0x21);
    number = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x2A);
    flash = SprAnimRead(data);
    DataClose(data);
    ghostGuess_NumberSprite = SprCreate(2, 0);
    SprAnimSet(ghostGuess_NumberSprite, 0, number, 0);
    SprAttrSet(ghostGuess_NumberSprite, 0, 0x9000);
    HuSprAnmModeSet(ghostGuess_NumberSprite, 0, 1);
    for (i = 1; i < 2; i++) {
        SprAnimSet(ghostGuess_NumberSprite, i, flash, 0);
        SprAttrSet(ghostGuess_NumberSprite, i, 0x9000);
        HuSprAnmModeSet(ghostGuess_NumberSprite, i, 0);
        HuSprColorSet(ghostGuess_NumberSprite, i, 0xFF, 0xFF, 0xBE);
    }
    obj->func_ptr = ghostGuess_TeresaManagerMain;
    ghostGuess_LeaderNo = rand8() & 7;
    for (i = 0; i < 8; i++) {
        teresa = &ghostGuess_TeresaTbl[i];
        if (i == ghostGuess_LeaderNo) {
            teresa->leaderF = 1;
        } else {
            teresa->leaderF = 0;
        }
        teresa->no = i;
        teresa->pos.x = sindf(i * 45.0) * ghostGuess_CircleRadius;
        teresa->pos.y = -200.0f;
        teresa->pos.z = cosdf(i * 45.0) * ghostGuess_CircleRadius;
        teresa->rot.x = teresa->rot.z = 0.0f;
        teresa->rot.y = teresa->shadowAngle = fmod(i * 45.0 + 180.0, 360.0);
        if (teresa->rot.y <= 90.0 || teresa->rot.y >= 270.0) {
            teresa->rot.y = 0.0f;
        }
        teresa->rot.x = 6.0f;
        teresa->scale.x = teresa->scale.y = teresa->scale.z = 1.0f;
        teresa->move.x = teresa->move.y = teresa->move.z = 0.0f;
        teresa->shadowY = 0.05f;
        teresa->shadowX = teresa->shadowZ = 0.0001f;
        teresa->mode = 1;
        teresa->faceNo = 0;
        teresa->timer = 0;
        teresaObj = omAddObj(4, 1, 0, -1, ghostGuess_TeresaInit);
        MgObjs[MgObjNum++] = teresaObj;
        ghostGuess_ObjPtrSet(teresaObj, teresa);
        SprAnimSet(ghostGuess_SmokeSprite, i, sprite, 0);
        SprAttrSet(ghostGuess_SmokeSprite, i, 0x9000);
        HuSprAnmModeSet(ghostGuess_SmokeSprite, i, 0);
        HuSprColorAlphaSet(ghostGuess_SmokeSprite, (s16) i, 0xFF, 0xFF, 0xFF, 0xFF);
    }
}

typedef struct {
    /* 0x00 */ char pad_00[52];
    /* 0x34 */ f32 height;
    /* 0x38 */ char pad_38[4];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ char pad_40[4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char pad_4C[4];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s8 unk_52;
    /* 0x53 */ char pad_53;
    /* 0x54 */ s8 unk_54;
    /* 0x55 */ char pad_55[7];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
} TeresaHitWork;
typedef struct {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char pad_04[12];
    /* 0x10 */ f32 posX;
    /* 0x14 */ f32 posY;
    /* 0x18 */ f32 posZ;
    /* 0x1C */ f32 rotX;
    /* 0x20 */ f32 rotY;
    /* 0x24 */ f32 rotZ;
} TeresaPlace;
typedef struct {
    /* 0x00 */ s16 body;
    /* 0x02 */ s16 shadow;
} TeresaModels;
// Lower half of the last entry of TeresaModel.
extern s16 ghostGuess_TeresaModelStart;
// Lower half of ShadowModel.
extern s16 ghostGuess_ShadowModelNo;
void ghostGuess_TeresaMain(omObjData *arg0);
void *ghostGuess_ObjPtrGet(omObjData *);

// Links one Boo to the model of the first.
void ghostGuess_TeresaInit(omObjData *obj) {
    TeresaPlace *teresa;
    TeresaHitWork *work;

    obj->func_ptr = ghostGuess_TeresaMain;
    teresa = ghostGuess_ObjPtrGet(obj);
    omSetTra(obj, teresa->posX, teresa->posY, teresa->posZ);
    omSetRot(obj, teresa->rotX, teresa->rotY, teresa->rotZ);
    teresa->obj = obj;
    ((TeresaModels *) obj->model)->body = Hu3DModelLink(ghostGuess_TeresaModelStart);
    ((TeresaModels *) obj->model)->shadow = Hu3DModelLink(ghostGuess_ShadowModelNo);
    Hu3DModelAttrChange(((TeresaModels *) obj->model)->body, 4, 0);
    Hu3DModelAttrChange(((TeresaModels *) obj->model)->shadow, 4, 0);
    Hu3DModelScaleSet(((TeresaModels *) obj->model)->shadow, 0.001f, 0.001f, 0.001f);
    work = HuMemAllocTag(0x6C, 0x7918);
    obj->data = work;
    work->unk_44 = 0.1f;
    work->radius = 90.0f;
    work->height = 20.0f;
    work->unk_3C = 0;
    work->unk_5C = 0;
    work->unk_52 = 7;
    work->unk_60 = 0;
    work->unk_50 = 0;
    work->unk_54 = 1;
}

// Counts 0 to 2 again and again, but is never read.
extern s32 ghostGuess_UnusedCount;
void HuAudFXVolSet(s16 channel, s8 vol);
void ghostGuess_CameraMoveStart(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, u16 arg7);
void ghostGuess_CameraMain(omObjData *obj);

// Runs the phases of the minigame.
void ghostGuess_Main(omObjData *obj) {
    s32 voices[6] = { 0x451, 0x452, 0x453, 0x454, 0x455, 0x456 };
    omObjData *player;
    s32 i;

    ghostGuess_UnusedCount = (ghostGuess_UnusedCount + 1) % 3;
    player = ghostGuess_PlayerObj;
    if (omSysExitReq == 1) {
        ghostGuess_UnusedValue = -1;
        for (i = 0; i < 8; i++) {
            HuAudFXStop(ghostGuess_UnusedSe[i]);
        }
        HuAudSeqFadeOut(60);
        obj->func_ptr = ghostGuess_ExitWait;
    }
    switch (ghostGuess_GameState) {
        case 0:
            if (ghostGuess_StartTime == 0) {
                ghostGuess_CameraMoveStart(1625.0f, 0.0f, 0.0f, -145.0f, -30.0f, 0.0f, 0.0f, 45);
                ghostGuess_GameState = 1;
                HuAudFXPlayPlayerChecked(0x222, 0);
                ghostGuess_StartTime = 30;
                HuAudFXVolSet(ghostGuess_StartSe, 0x74);
            } else {
                if (ghostGuess_StartTime == 60) {
                    ghostGuess_StartSe = (s16) PlaySound(0x227);
                }
                ghostGuess_StartTime--;
            }
            break;
        case 2:
            if (--ghostGuess_StartTime == 0) {
                ghostGuess_GameState = 3;
            }
            break;
        case 3:
            if (ghostGuess_StartTime == 0) {
                GMesCreate(0);
                HuAudFXAllFadeOut(60);
            } else if (GMesStatAllGet() == 0) {
                PlayMusic(32);
                ghostGuess_GameState = 4;
                ghostGuess_StartTime = -1;
            }
            ghostGuess_StartTime++;
            break;
        case 4:
            ghostGuess_CircleRadius -= 0.3;
            break;
        case 7:
            if (ghostGuess_IslandF == 0) {
                ghostGuess_GameState = 17;
            } else {
                ghostGuess_GameState = 16;
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 17:
            if (ContBtnTrg[GwPlayer[ghostGuess_PlayerNo].port] & 0x9000) {
                ghostGuess_SkipF = 1;
            }
            if (ghostGuess_WinF != 0) {
                if (ghostGuess_ResultTime == 0) {
                    GwPlayer[ghostGuess_PlayerNo].coins_mg += 10;
                } else if (ghostGuess_ResultTime == 10) {
                    GMesCreate(2);
                } else if (ghostGuess_ResultTime > 10 && ghostGuess_ResultStart == 0) {
                    if (GMesStatAllGet() & 2) {
                        ghostGuess_CameraMoveStart(300.0f, player->trans.x, 100.0f, player->trans.z, 0.0f, 0.0f, 0.0f, 27);
                        MgPlayerMotionSet(player, 13);
                        PlayMusic(51);
                        ghostGuess_ResultStart = ghostGuess_ResultTime;
                    }
                } else if (ghostGuess_ResultTime == ghostGuess_ResultStart + 36) {
                    HuAudFXPlayPlayerChecked(voices[GwPlayer[ghostGuess_PlayerNo].character], 0);
                } else if (ghostGuess_ResultTime == ghostGuess_ResultStart + 93) {
                    ghostGuess_GameState = 18;
                } else if (ghostGuess_ResultTime >= ghostGuess_ResultStart + 60 && ghostGuess_SkipF != 0) {
                    ghostGuess_GameState = 18;
                }
            } else {
                if (ghostGuess_ResultTime == 0) {
                    GMesCreate(14);
                    GwPlayer[ghostGuess_PlayerNo].coins_mg -= 5;
                } else if (ghostGuess_ResultTime > 0 && ghostGuess_ResultStart == 0) {
                    if (GMesStatAllGet() & 2) {
                        PlayMusic(52);
                        ghostGuess_ResultStart = ghostGuess_ResultTime;
                    }
                } else if (ghostGuess_ResultTime == ghostGuess_ResultStart + 90) {
                    ghostGuess_GameState = 18;
                } else if (ghostGuess_ResultTime >= ghostGuess_ResultStart + 60 && ghostGuess_SkipF != 0) {
                    ghostGuess_GameState = 18;
                }
            }
            ghostGuess_ResultTime++;
            break;
        case 16:
            if (ghostGuess_ResultTime == 0) {
                GMesCreate(2);
                if (ghostGuess_WinF != 0) {
                    GwPlayer[ghostGuess_PlayerNo].coins_mg += 10;
                } else {
                    GwPlayer[ghostGuess_PlayerNo].coins_mg -= 5;
                }
            } else if (ghostGuess_ResultTime >= 60) {
                ghostGuess_GameState = 18;
            }
            ghostGuess_ResultTime++;
            break;
        case 18:
            if (ghostGuess_IslandF != 0) {
                HuAudFXAllFadeOut(40);
            }
            ghostGuess_UnusedValue = -1;
            InitFadeOut(0, 20);
            obj->func_ptr = ghostGuess_ExitWait;
            break;
    }
    ghostGuess_CameraMain(obj);
}

extern f32 ghostGuess_PrizePosX;
extern f32 ghostGuess_PrizePosY;
extern f32 ghostGuess_PrizePosZ;
extern f32 ghostGuess_PrizeRadius;
extern f32 ghostGuess_PrizeAngle;
extern f32 ghostGuess_PrizeStep;
extern f32 ghostGuess_PrizePlayerX;
extern f32 ghostGuess_PrizePlayerY;
extern f32 ghostGuess_PrizePlayerZ;
extern s16 ghostGuess_PrizeNum;

// Starts a prize that flies from this position to the player.
void ghostGuess_PrizeStart(f32 x, f32 y, f32 z, s32 coinNum) {
    omObjData *obj = ghostGuess_PlayerObj;
    f32 dx;
    f32 dz;

    ghostGuess_PrizeWait = 0;
    ghostGuess_PrizePosX = x;
    ghostGuess_PrizePosY = y + 25.0;
    ghostGuess_PrizePosZ = z;
    dx = x - obj->trans.x;
    dz = z - obj->trans.z;
    ghostGuess_PrizePlayerX = obj->trans.x;
    ghostGuess_PrizePlayerY = obj->trans.y;
    ghostGuess_PrizePlayerZ = obj->trans.z;
    ghostGuess_PrizeRadius = kmc_sqrtf(dx * dx + dz * dz);
    ghostGuess_PrizeAngle = atan2df(dx, dz);
    ghostGuess_PrizeStep = (ghostGuess_PrizeRadius - 150.0) / 12.0;
    ghostGuess_PrizeNum = coinNum;
}

// The chest falls down and opens, then the coins fly to the player.
void ghostGuess_PrizeMain(omObjData *obj) {
    PrizeWork *chest;
    PrizeWork *coin;
    s32 i;

    if (ghostGuess_GameState < 7) {
        chest = ghostGuess_Prize;
        switch (ghostGuess_PrizeState) {
            case 0:
                if (chest->wait == 0) {
                    Hu3DModelAttrChange(obj->model[0], 4, 0);
                    chest->state++;
                    chest->timer = 16;
                    ghostGuess_PrizeFallSpeed = 8;
                }
                break;
            case 1:
                if (--chest->timer == 0) {
                    chest->state++;
                }
                break;
            case 2:
                chest->pos.y -= ghostGuess_PrizeFallSpeed;
                if (chest->pos.y <= 0.0f) {
                    chest->pos.y = 0.0f;
                    if (ghostGuess_GameState == 6) {
                        chest->state++;
                        chest->timer = 32;
                        HmfModelData[obj->model[0]].motionSpeed = 1.0f;
                    }
                }
                ghostGuess_PrizeFallSpeed += 8;
                break;
            case 3:
                if (--chest->timer == 0) {
                    chest->state++;
                    PlaySound(0x196);
                    chest->timer = 64;
                }
                break;
            case 4:
                if (--chest->timer == 0) {
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    chest->state++;
                } else if (chest->timer <= 32) {
                    HmfModelData[obj->model[0]].attr ^= 4;
                }
            case 5:
                for (i = 1; i < chest->num + 1; i++) {
                    coin = &ghostGuess_Prize[i];
                    switch (coin->state) {
                        case 0:
                            if (++coin->timer >= i * 4) {
                                coin->radius = coin->num = chest->radius;
                                coin->angle = coin->startAngle = chest->angle;
                                coin->step = coin->unk_46 = chest->step;
                                coin->riseTime = 0;
                                coin->state++;
                                Hu3DModelAttrChange(coin->model, 4, 0);
                            }
                            break;
                        case 1:
                            coin->radius -= coin->step;
                            coin->angle -= 15.0f;
                            if (coin->angle <= coin->startAngle - 180) {
                                coin->state++;
                                coin->angle = fmod(coin->angle + 360.0f, 360.0);
                                coin->step = 4.1666665f;
                            }
                            break;
                        case 2:
                            if (coin->angle - 15.0f < 0.0f) {
                                coin->state++;
                            }
                            coin->angle = fmod(coin->angle - 15.0f + 360.0f, 360.0);
                            break;
                        case 3:
                            coin->radius -= coin->step;
                            coin->angle -= 15.0f;
                            coin->scale.x -= 0.08;
                            coin->scale.y -= 0.08;
                            Hu3DModelScaleSet(coin->model, coin->scale.x, coin->scale.y, coin->scale.z);
                            if (coin->angle <= -180.0f) {
                                coin->state++;
                                Hu3DModelAttrChange(coin->model, 4, 4);
                                PlaySound(0xFC);
                            }
                            break;
                        case 4:
                            if (i == chest->num) {
                                ghostGuess_GameState = 7;
                            }
                            break;
                    }
                    coin->pos.x = sindf(coin->angle) * coin->radius + chest->center.x;
                    coin->pos.y = sindf(coin->riseTime * 3.75) * 200.0 + 75.0;
                    coin->pos.z = cosdf(coin->angle) * coin->radius + chest->center.z;
                    Hu3DModelPosSet(coin->model, coin->pos.x, coin->pos.y, coin->pos.z);
                    if (coin->riseTime < 48) {
                        coin->riseTime++;
                    }
                }
                break;
        }
        omSetTra(obj, chest->pos.x, chest->pos.y, chest->pos.z);
    }
}

typedef struct { char pad_00[5]; u8 no; u16 mode; char pad_08[8]; Vec pos; char pad_1C[4]; f32 rotY; char pad_24[4]; f32 scaleX; f32 scaleY; f32 scaleZ; } TeresaHit;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[0x18]; s32 motionFlags; } PlayerHitWork;
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);

// Called when the player touches a Boo. A ground pound flattens it.
s32 ghostGuess_PlayerHitTeresa(omObjData *player, omObjData *teresaObj) {
    PlayerHitWork *work = player->data;
    TeresaHit *teresa = ghostGuess_ObjPtrGet(teresaObj);

    if (ghostGuess_GameState != 4) {
        return (teresa->mode == 5) | (teresa->mode == 9);
    }
    ghostGuess_GameState = 5;
    HuAudSeqFadeOut(0x5A);
    if ((work->motionFlags & 0x320) && work->fallSpeed >= 0.0) {
        MgPlayerMotionSet(player, 6);
        work->fallSpeed = -1.323f;
        work->angle = atan2df(player->trans.x, player->trans.z);
        work->speed = -(kmc_sqrtf(player->trans.x * player->trans.x + player->trans.z * player->trans.z) / 20.0f);
        MgPlayerEffectPlay(player, 7, player->trans.x, player->trans.y, player->trans.z, 0.0f, 0.0f);
        HuAudFXPlayPlayerChecked(0x146, 0);
        ghostGuess_HitNo = teresa->no;
        teresa->mode = 5;
        return 1;
    }
    HuAudFXPlayPlayerChecked(0x21E, 0);
    ghostGuess_HitNo = teresa->no;
    teresa->mode = 1;
    teresa->scaleX = teresa->scaleY = teresa->scaleZ = 1.0f;
    teresa->rotY = atan2df(player->trans.x - teresa->pos.x, player->trans.z - teresa->pos.z);
    return 0;
}

typedef struct {
    char pad_00[0x38];
    f32 fallSpeed;
    f32 angle;
    f32 speed;
    char pad_44[0x12];
    u8 padNo;
    char pad_57;
    s8 playerNo;
} PlayerWork;
s16 HuSndSePlayPlayer(s32 arg0, s32 arg1);
void ghostGuess_PlayerRangeLimit(omObjData *arg0, f32 arg1);

extern s8 ContStkY[4];
extern u16 ContBtn[4];
// Runs one player in every frame.
void ghostGuess_PlayerMain(omObjData *obj) {
    Vec old;
    // Never used. Only the size of the stack frame in the ROM asks for it.
    Matrix4f unusedMtx;
    Vec unusedPos;
    PlayerWork *work = obj->data;
    f32 angle = work->angle;
    s8 padNo = work->padNo;
    s32 flags = MgPlayerStateGet(obj);
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    f32 speed;
    Teresa *teresa;

    x = obj->trans.x;
    old.x = x;
    y = obj->trans.y;
    old.y = y;
    z = obj->trans.z;
    old.z = z;
    switch (ghostGuess_GameState) {
        case 0:
        case 1:
            MgPlayerMotionSet(obj, 0x23);
            break;
        case 2:
        case 3:
            y += ghostGuess_JumpSpeed * 20.0f;
            ghostGuess_JumpSpeed -= MgGravity;
            if (y < 0.0f) {
                y = 0.0f;
                if (flags & 0x400) {
                    HuSndSePlayPlayer(GwPlayer[work->playerNo].character + 0x12E, 0);
                    MgPlayerMotionSet(obj, 0x21);
                    omVibrate(work->playerNo, 10, 0, 10);
                } else {
                    MgPlayerMotionSet(obj, 0);
                }
            } else {
                MgPlayerMotionSet(obj, 9);
            }
            angle = 0.0f;
            break;
        case 4:
            if (GwPlayer[work->playerNo].flags & 1) {
                ContStkY[padNo] = 0;
                ContStkX[padNo] = 0;
                ContBtnTrg[padNo] = 0;
                ContBtn[padNo] = 0;
                switch (obj->work[0]) {
                    case 0: {
                            f32 dx;
                            f32 dz;

                            if ((obj->work[2] >> 4) & 1) {
                                ghostGuess_ComAngle += (rand8() & 0xF) + 4;
                            } else {
                                ghostGuess_ComAngle -= (rand8() & 0xF) + 4;
                            }
                            if (ghostGuess_CircleRadius <= kmc_sqrtf(x * x + z * z) + 90.0 + 100.0) {
                                dx = sindf(ghostGuess_ComAngle) * 10.0;
                                dz = cosdf(ghostGuess_ComAngle) * 10.0;
                                if (fabs(x + dx) > fabs(x) && fabs(z + dz) > fabs(z)) {
                                    ghostGuess_ComAngle = fmod(ghostGuess_ComAngle + 180.0f, 360.0);
                                } else if (fabs(x + dx) > fabs(x)) {
                                    if (dx * dz > 0.0f) {
                                        ghostGuess_ComAngle = fmod(ghostGuess_ComAngle + 270.0f, 360.0);
                                    } else {
                                        ghostGuess_ComAngle = fmod(ghostGuess_ComAngle + 90.0f, 360.0);
                                    }
                                } else if (fabs(x + dz) > fabs(z)) {
                                    if (dx * dz > 0.0f) {
                                        ghostGuess_ComAngle = fmod(ghostGuess_ComAngle + 90.0f, 360.0);
                                    } else {
                                        ghostGuess_ComAngle = fmod(ghostGuess_ComAngle + 270.0f, 360.0);
                                    }
                                }
                            }
                            ContStkX[padNo] = sindf(ghostGuess_ComAngle) * 40.0;
                            ContStkY[padNo] = cosdf(ghostGuess_ComAngle) * 40.0;

                            if (obj->work[3] != 0) {
                                obj->work[3]--;
                            } else {
                                rand8();
                                rand8();
                                rand8();
                                if ((rand8() & 0x3F) == 0) {
                                    obj->work[0]++;
                                    // A computer player knows the leader with 1 to 4 chances out of 5.
                                    if (rand8() % 5 <= ghostGuess_Level) {
                                        obj->work[1] = ghostGuess_LeaderNo;
                                    } else {
                                        obj->work[1] = rand8() & 7;
                                    }
                                }
                            }
                            obj->work[2]++;
                            break;
                        }
                    case 1: {
                            f32 dx;
                            f32 dz;

                            teresa = &ghostGuess_TeresaTbl[obj->work[1]];
                            dx = teresa->pos.x - x;
                            dz = teresa->pos.z - z;
                            if (kmc_sqrtf(dx * dx + dz * dz) < 270.0) {
                                obj->work[0]++;
                                // 1 = jumps on the Boo, 0 = punches it.
                                obj->work[2] = rand8() & 1;
                                obj->work[3] = 8;
                            }
                            ghostGuess_ComAngle = atan2df(teresa->pos.x - x, -(teresa->pos.z - z));

                            ContStkX[padNo] = sindf(ghostGuess_ComAngle) * 60.0;
                            ContStkY[padNo] = cosdf(ghostGuess_ComAngle) * 60.0;

                            break;
                        }
                    case 2:
                        teresa = &ghostGuess_TeresaTbl[obj->work[1]];
                        if (obj->work[2] != 0) {
                            ContBtn[padNo] = ContBtnTrg[padNo] |= 0x8000;
                            ghostGuess_ComAngle = atan2df(teresa->pos.x - x, -(teresa->pos.z - z));

                            ContStkX[padNo] = sindf(ghostGuess_ComAngle) * 60.0;
                            ContStkY[padNo] = cosdf(ghostGuess_ComAngle) * 60.0;

                        } else if (obj->work[3] != 0) {
                            ghostGuess_ComAngle = atan2df(teresa->pos.x - x, -(teresa->pos.z - z));

                            ContStkX[padNo] = sindf(ghostGuess_ComAngle) * 4.0;
                            ContStkY[padNo] = cosdf(ghostGuess_ComAngle) * 4.0;
                            obj->work[3]--;
                        } else {
                            ContBtn[padNo] = ContBtnTrg[padNo] |= 0x4000;
                        }
                        break;
                }
            }
            MgPlayerMain(obj);
            ghostGuess_PlayerRangeLimit(obj, ghostGuess_CircleRadius - 52.5);
            return;
        case 7:
        case 17:
            while (angle < 0.0) {
                angle += 360.0f;
            }
            angle = fmod(angle, 360.0);
            if (fabs(angle) > 15.0) {
                if (angle > 180.0f) {
                    angle += 10.0f;
                } else {
                    angle -= 10.0f;
                }
            } else {
                angle = 0.0f;
            }
            break;
        case 14:
            HuSndSePlayPlayer(GwPlayer[work->playerNo].character + 0x45F, 0);
            break;
        case 15:
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            break;
        case 18:
            break;
        case 5:
            if (flags & 0x8D00) {
                MgPlayerMain(obj);
                ghostGuess_PlayerRangeLimit(obj, ghostGuess_CircleRadius - 52.5);
                return;
            }
        default:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            speed = work->speed;
            x += sindf(angle) * speed;
            z += cosdf(angle) * speed;
            if (flags & 0x20) {
                y += work->fallSpeed * work->fallSpeed * (work->fallSpeed >= 0.0f ? -35.0f : 35.0f);
                work->fallSpeed += 0.15f;
                if (y <= 0.0) {
                    MgPlayerMotionSet(obj, 0);
                    work->speed = 0.0f;
                    work->fallSpeed = 0.0f;
                    y = work->fallSpeed;
                }
            } else if (flags & 0xC00) {
                if (fabs(x) > fabs(old.x) || fabs(z) > fabs(old.z)) {
                    work->speed = x = z = 0.0f;
                }
            } else {
                MgPlayerMotionSet(obj, 0);
                work->speed = 0.0f;
            }
            break;
    }
    ghostGuess_PlayerRangeLimit(obj, ghostGuess_CircleRadius - 52.5);
    HuMtxRotXYZF(&HmfModelData[obj->model[0]].mtx, 0.0f, 0.0f, 0.0f);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->rot.y = work->angle = angle;
    scale = 1.0 - y / 4000.0;
    Hu3DModelPosSet(obj->model[1], x, 0.0f, z);
    Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    MgPlayerMotionUpdate(obj);
}

// Keeps the player inside the circle.
void ghostGuess_PlayerRangeLimit(omObjData *obj, f32 radius) {
    f32 angle;

    if (radius * radius < obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) {
        angle = atan2df(obj->trans.x, obj->trans.z);
        obj->trans.x = radius * sindf(angle);
        obj->trans.z = radius * cosdf(angle);
    }
}

// The same work as Teresa, with all fields.
typedef struct {
    omObjData *obj;
    u8 leaderF;
    u8 no;
    u16 mode;
    u16 faceNo;
    s16 timer;
    s16 laughTime;
    Vec pos;
    Vec rot;
    Vec scale;
    Vec move;
    f32 dist;
    f32 shadowAngle;
    f32 shadowX;
    f32 shadowY;
    f32 shadowZ;
} TeresaFull;
typedef struct {
    char pad_00[0x3C];
    f32 angle;
    f32 speed;
    char pad_44[4];
    f32 radius;
    char pad_4C[0xC];
    s8 playerNo;
    char pad_59[0xB];
    f32 punchReach;
} PunchWork;
f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DMotionShiftTimeGet(s16 idx);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void ghostGuess_ModelAlphaSet(s32 arg0, s32 arg1);
void ghostGuess_ModelDataSet(s16 arg0, s16 arg1);

// Moves the circle of Boos, checks the punch of the player and plays the scene after a hit.
void ghostGuess_TeresaManagerMain(omObjData *obj) {
    f32 x;
    f32 y;
    f32 z;
    s32 isHit;
    f32 nearest;
    omObjData *player;
    PunchWork *work;
    TeresaFull *teresa;
    s32 flags;
    s32 i;
    s32 time;
    f32 radius;
    f32 angle;
    f32 frame;
    f32 dy;
    f32 dz;

    x = y = 0.0f;
    radius = y;
    z = y;
    angle = y;
    isHit = 0;
    nearest = 3625.0f;
    player = ghostGuess_PlayerObj;
    flags = MgPlayerStateGet(player);
    work = player->data;
    ghostGuess_SwingAngle = 0.0f;
    if (ghostGuess_GameState == 3 || ghostGuess_GameState == 4 || ghostGuess_GameState == 0 || ghostGuess_GameState == 2) {
        if (flags & 0x140) {
            frame = Hu3DMotionShiftTimeGet(player->model[0]);
            if (frame == -1.0f) {
                frame = Hu3DMotionTimeGet(player->model[0]);
            }
            if ((frame >= 16.0f) & (frame <= 20.0f)) {
                isHit = 1;
                radius = work->punchReach;
                radius += work->radius;
                angle = work->angle;
                x = player->trans.x + sindf(angle) * radius;
                y = player->trans.y;
                z = player->trans.z + cosdf(angle) * radius;
            }
        }
        ghostGuess_SwingAngle = sindf(ghostGuess_CircleAngle * ghostGuess_SwaySpeed[ghostGuess_Level] * 2.0f) * 12.0f;
    } else {
        ghostGuess_StateTime--;
    }
    for (i = 0; i < 8; i++) {
        teresa = (TeresaFull *) &ghostGuess_TeresaTbl[i];
        switch (ghostGuess_GameState) {
            case 1:
                time = 50 - ghostGuess_StateTime;
                ghostGuess_ModelAlphaSet(ghostGuess_TeresaModel[3], (time * 5 + 5) & 0xFF);
                teresa->pos.y = (time * 0.04 + -1.0) * 100.0;
                if (time < 21) {
                    if (teresa->rot.y >= 105.0f && teresa->rot.y <= 255.0f) {
                        teresa->shadowZ = time * 0.225;
                    } else {
                        teresa->shadowZ = time * 0.2;
                    }
                } else {
                    teresa->shadowY = (time - 20) * 0.033;
                }
                teresa->shadowX = time * 0.02;
                break;
            case 2:
                ghostGuess_ModelDataSet(teresa->obj->model[0], ghostGuess_TeresaModel[teresa->faceNo]);
            case 3:
            case 4:
                radius = i * 45;
                radius += ghostGuess_CircleAngle;
                teresa->pos.x = sindf(radius) * ghostGuess_CircleRadius;
                teresa->pos.y = (sindf(ghostGuess_CircleAngle * ghostGuess_SwaySpeed[ghostGuess_Level]) * 0.2 + 1.0) * 100.0;
                teresa->pos.z = cosdf(radius) * ghostGuess_CircleRadius;
                angle = teresa->rot.y;
                teresa->rot.y = teresa->shadowAngle = fmod(radius += 180.0f, 360.0);
                if (teresa->rot.y <= 90.0 || teresa->rot.y >= 270.0) {
                    teresa->rot.y = 0.0f;
                }
                if (ghostGuess_CircleDir == 0) {
                    if (angle >= teresa->rot.y + 10.0) {
                        teresa->rot.y = fmod(angle + 3.2, 360.0);
                    } else if (angle <= teresa->rot.y - 10.0) {
                        teresa->rot.y = fmod(angle + 3.2, 360.0);
                    }
                } else if (ghostGuess_CircleDir == 1) {
                    if (angle >= teresa->rot.y + 4.0) {
                        teresa->rot.y = fmod(angle - 3.2 + 360.0, 360.0);
                    } else if (angle <= teresa->rot.y - 4.0) {
                        teresa->rot.y = fmod(angle - 3.2 + 360.0, 360.0);
                    }
                }
                teresa->rot.x = sindf(ghostGuess_CircleAngle * ghostGuess_SwaySpeed[ghostGuess_Level]) * 12.0f + 6.0f;
                teresa->shadowX = teresa->shadowY = 362.5 / ghostGuess_CircleRadius;
                teresa->shadowZ = (762.5 - ghostGuess_CircleRadius) / 100.0;
                if (isHit) {
                    radius = teresa->pos.x - x;
                    dy = teresa->pos.y - y;
                    dz = teresa->pos.z - z;
                    if (kmc_sqrtf(radius * radius + dy * dy + dz * dz) < 200.0) {
                        MgPlayerEffectPlay(player, 7, teresa->obj->trans.x, player->trans.y, teresa->obj->trans.z, 0.0f, atan2df(radius, dz) + 180.0f);
                        HuAudFXPlayPlayerChecked(541, 2);
                        HuAudFXPlayPlayerChecked(541, 3);
                        ghostGuess_HitNo = teresa->no;
                        teresa->mode = 4;
                        teresa->scale.x = teresa->scale.y = teresa->scale.z = 1.0f;
                        teresa->rot.y = atan2df(player->trans.x - teresa->pos.x, player->trans.z - teresa->pos.z);
                        teresa->timer = 4;
                        teresa->move.x = sindf(teresa->rot.y) * -25.0;
                        teresa->move.z = cosdf(teresa->rot.y) * -25.0;
                        ghostGuess_GameState = 5;
                        HuAudSeqFadeOut(90);
                        omVibrate(ghostGuess_PlayerNo, 2, 3, 10);
                    }
                }
                break;
            case 5:
                if (teresa->mode != 5) {
                    teresa->rot.x = sindf(ghostGuess_CircleAngle * ghostGuess_SwaySpeed[ghostGuess_Level]) * 12.0f + 6.0f;
                    teresa->rot.y = atan2df(player->trans.x - teresa->pos.x, player->trans.z - teresa->pos.z);
                    teresa->pos.y = (sindf(ghostGuess_CircleAngle * ghostGuess_SwaySpeed[ghostGuess_Level]) * 0.2 + 1.0) * 100.0;
                }
                teresa->shadowY = teresa->shadowX = 362.5 / ghostGuess_CircleRadius;
                teresa->shadowZ = (762.5 - ghostGuess_CircleRadius) / 100.0;
                if (i == ghostGuess_HitNo && ghostGuess_StateTime == 50) {
                    if (i == ghostGuess_LeaderNo) {
                        teresa->mode = 9;
                        ghostGuess_WinF = 1;
                    } else {
                        PlaySound(256);
                        if (teresa->mode == 4) {
                            teresa->mode = 1;
                        } else if (teresa->mode == 5) {
                            teresa->mode = 6;
                        }
                        teresa->faceNo = 0;
                        ghostGuess_ModelDataSet(teresa->obj->model[0], ghostGuess_TeresaModel[0]);
                        ghostGuess_WinF = 0;
                    }
                }
                break;
            case 6:
                teresa->mode = 9;
                break;
            case 8:
                if (i == ghostGuess_LeaderNo) {
                    teresa->mode = 7;
                    teresa->timer = 0;
                    teresa->shadowY = teresa->shadowX;
                    HuAudFXPlayPlayerChecked(546, 2);
                }
                if (teresa->shadowAngle >= 90.0f && teresa->shadowAngle <= 270.0f) {
                    ghostGuess_ModelDataSet(teresa->obj->model[1], ghostGuess_ShadowModel2);
                }
                teresa->move.x = teresa->move.y = teresa->move.z = 0.0f;
                teresa->dist = sqrtf((player->trans.x - teresa->pos.x) * (player->trans.x - teresa->pos.x) + (player->trans.z - teresa->pos.z) * (player->trans.z - teresa->pos.z));
                if (teresa->dist < nearest) {
                    nearest = teresa->dist;
                    ghostGuess_NearNo = i;
                    teresa->move.x = (teresa->dist - 60.0) * sindf(teresa->rot.y) * 0.125;
                    teresa->move.z = (teresa->dist - 60.0) * cosdf(teresa->rot.y) * 0.125;
                }
                break;
            case 9:
                teresa->pos.y = (sindf(ghostGuess_CircleAngle * ghostGuess_SwaySpeed[ghostGuess_Level]) * 0.2 + 1.0) * 100.0;
                teresa->rot.y = atan2df(player->trans.x - teresa->pos.x, player->trans.z - teresa->pos.z);
                if (i == ghostGuess_NearNo) {
                    if (ghostGuess_StateTime < 8) {
                        teresa->pos.x += teresa->move.x;
                        teresa->pos.z += teresa->move.z;
                        teresa->shadowX += teresa->dist * 0.125 / 362.5;
                        teresa->shadowZ += teresa->dist * 0.125 / 100.0;
                        teresa->shadowY = teresa->shadowX;
                    }
                } else {
                    teresa->shadowY = teresa->shadowX;
                }
                break;
            case 10:
                teresa->shadowY = teresa->shadowX;
                if (i != ghostGuess_NearNo) {
                    break;
                }
                angle = work->angle;
                if (fabs(angle - teresa->rot.y + 180.0f) <= 90.0) {
                    MgPlayerMotionSet(player, 9);
                    work->speed = -18.0f;
                    work->angle = atan2df(player->trans.x, player->trans.z);
                } else {
                    MgPlayerMotionSet(player, 10);
                    work->speed = 18.0f;
                    work->angle = atan2df(player->trans.x, player->trans.z) + 180.0f;
                }
                MgPlayerEffectPlay(player, 5, teresa->pos.x, teresa->pos.y, teresa->pos.z, 0.0f, atan2df(player->trans.x, player->trans.z) + 180.0f);
                HuAudFXPlayPlayerChecked(324, 0);
                omVibrate(ghostGuess_PlayerNo, 20, 0, 20);
            case 11:
                teresa->pos.y = (sindf(ghostGuess_CircleAngle * ghostGuess_SwaySpeed[ghostGuess_Level]) * 0.2 + 1.0) * 100.0;
                teresa->rot.y = atan2df(player->trans.x - teresa->pos.x, player->trans.z - teresa->pos.z);
                teresa->shadowY = teresa->shadowX;
                break;
            case 12:
                teresa->mode = 7;
                teresa->rot.y = fmod(atan2df(teresa->pos.x, teresa->pos.z) + 180.0f, 360.0);
                teresa->rot.x = 18.0f;
                teresa->dist = sqrtf(teresa->pos.x * teresa->pos.x + teresa->pos.z * teresa->pos.z) - 70.0;
                teresa->move.x = sindf(teresa->rot.y) * teresa->dist * 0.05;
                teresa->move.z = cosdf(teresa->rot.y) * teresa->dist * 0.05;
                teresa->shadowY = teresa->shadowX;
            case 13:
                teresa->pos.y = (sindf(ghostGuess_CircleAngle * ghostGuess_SwaySpeed[ghostGuess_Level]) * 0.2 + 1.0) * 100.0;
                teresa->pos.x += teresa->move.x;
                teresa->pos.z += teresa->move.z;
                teresa->shadowX += teresa->dist * 0.05 / 362.5;
                teresa->shadowZ += teresa->dist * 0.05 / 100.0;
                teresa->shadowY = teresa->shadowX;
                break;
            case 14:
                teresa->move.x = teresa->shadowX * 0.03125;
                teresa->move.y = teresa->shadowY * 0.05;
                teresa->move.z = teresa->shadowZ * 0.085;
                teresa->timer = rand8() & 7;
                teresa->shadowY = teresa->shadowX;
                break;
            case 15:
                if (ghostGuess_StateTime < 13) {
                    teresa->shadowZ = ghostGuess_StateTime * teresa->move.z + 0.001;
                    teresa->shadowY = teresa->move.y;
                } else {
                    teresa->shadowY = (ghostGuess_StateTime - 12) * teresa->move.y;
                }
                teresa->shadowX = ghostGuess_StateTime * teresa->move.x + 0.001;
                teresa->pos.y = (ghostGuess_StateTime * 0.078125 + -1.5) * 100.0;
                if (ghostGuess_StateTime == 0) {
                    teresa->mode = 1;
                    Hu3DModelAttrChange(teresa->obj->model[0], 4, 4);
                    Hu3DModelAttrChange(teresa->obj->model[1], 4, 4);
                }
                break;
            case 16:
            case 18:
                if (ghostGuess_WinF == 0) {
                    teresa->shadowY = teresa->shadowX;
                }
                break;
        }
    }
    if (ghostGuess_StateTime <= 0) {
        switch (ghostGuess_GameState) {
            case 1:
                ghostGuess_GameState = 2;
                HuSndSePlayPlayer(GwPlayer[work->playerNo].character + 0x127, 0);
                ghostGuess_StateTime = 80;
                ghostGuess_CircleAngle = 0.0f;
                break;
            case 5:
                if (ghostGuess_WinF != 0) {
                    ghostGuess_GameState = 6;
                } else {
                    ghostGuess_GameState = 8;
                }
                break;
            case 8:
                if (ghostGuess_IslandF == 0) {
                    ghostGuess_GameState = 9;
                } else {
                    ghostGuess_GameState = 16;
                }
                ghostGuess_StateTime = 30;
                break;
            case 9:
                ghostGuess_GameState = 10;
                break;
            case 10:
                ghostGuess_GameState = 11;
                ghostGuess_StateTime = 12;
                break;
            case 11:
                ghostGuess_GameState = 12;
                break;
            case 12:
                HuAudFXPlayPlayerChecked(546, 2);
                ghostGuess_GameState = 13;
                ghostGuess_StateTime = 20;
                break;
            case 13:
                ghostGuess_GameState = 14;
                break;
            case 14:
                ghostGuess_GameState = 15;
                HuAudFXPlayPlayerChecked(549, 3);
                ghostGuess_StateTime = 32;
                break;
            case 7:
            case 17:
            case 18:
                ghostGuess_StateTime = 255;
                break;
        }
    }
    if (ghostGuess_CircleDir == 0) {
        ghostGuess_CircleAngle = fmod(ghostGuess_CircleAngle + ghostGuess_CircleSpeed[ghostGuess_Level], 360.0);
    } else if (ghostGuess_CircleDir == 1) {
        ghostGuess_CircleAngle = fmod(ghostGuess_CircleAngle + 360.0f - ghostGuess_CircleSpeed[ghostGuess_Level], 360.0);
    }
}

typedef struct { char pad_00[8]; s16 unk_08; s16 unk_0A; } SprFrame;
typedef struct { char pad_00[0x14]; f32 scaleX; f32 scaleY; char pad_1C[0x30]; struct { SprFrame *faces; } *anim; char pad_50[2]; s16 bankNo; } SmokeSprite;
SmokeSprite *HuSprGet(s16, u8);
void SprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);
void SprPosPerspectiveSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);

// The leader starts a new movement at random times. The others wait for a random time and copy it. The more movements
// there were, the longer they wait.
void ghostGuess_TeresaMain(omObjData *obj) {
    Teresa *teresa = ghostGuess_ObjPtrGet(obj);
    SmokeSprite *sprite;
    SprFrame *face;
    s32 i;
    f32 pulse;
    f32 swing;

    if (ghostGuess_GameState == 4) {
        if (teresa->timer == 0) {
            if (teresa->leaderF != 0) {
                switch (rand8() & 3) {
                    case 0:
                        teresa->mode = 2;
                        teresa->faceNo = rand8() % 3;
                        ghostGuess_ModelDataSet(obj->model[0], ghostGuess_TeresaModel[teresa->faceNo]);
                        break;
                    case 1:
                        teresa->mode = 3;
                        teresa->faceNo = rand8() % 3;
                        ghostGuess_ModelDataSet(obj->model[0], ghostGuess_TeresaModel[teresa->faceNo]);
                        break;
                    case 2:
                        teresa->mode = 2;
                        break;
                    case 3:
                        teresa->mode = 3;
                        break;
                }
                for (i = 0; i < 8; i++) {
                    ghostGuess_TeresaTbl[i].timer = rand8() % (ghostGuess_LeaderMoveNum * 2 + 6) + (ghostGuess_LeaderMoveNum >> 1) + 1;
                }
                teresa->timer = (rand8() & 0xF) + 64;
                teresa->move.x = teresa->move.y = teresa->move.z = 0.0f;
                ghostGuess_LeaderMoveNum++;
            } else {
                teresa->mode = ghostGuess_TeresaTbl[ghostGuess_LeaderNo].mode;
                if (teresa->faceNo != ghostGuess_TeresaTbl[ghostGuess_LeaderNo].faceNo) {
                    teresa->faceNo = ghostGuess_TeresaTbl[ghostGuess_LeaderNo].faceNo;
                    ghostGuess_ModelDataSet(obj->model[0], ghostGuess_TeresaModel[teresa->faceNo]);
                }
                teresa->move.x = teresa->move.y = teresa->move.z = 0.0f;
                teresa->timer = -1;
                teresa->laughTime = -1 - rand8() % 50;
            }
        } else if (teresa->timer >= -60) {
            if (teresa->timer == teresa->laughTime) {
                HuAudFXPlayPlayerChecked(0x224, 1);
            }
            teresa->timer--;
        }
    }
    switch (teresa->mode) {
        case 1:
            if (ghostGuess_GameState == 5) {
                teresa->faceNo = 0;
                ghostGuess_ModelDataSet(obj->model[0], ghostGuess_TeresaModel[0]);
                teresa->timer = 0;
            }
            break;
        case 2:
            teresa->move.y += 8.0;
            if (teresa->move.y >= 360.0) {
                teresa->move.y = 0.0f;
                teresa->mode = 1;
            }
            teresa->scale.y = 1.0 - sindf(teresa->move.y) * 0.7;
            teresa->shadowY *= teresa->scale.y;
            break;
        case 3:
            teresa->move.x += 8.0;
            if (teresa->move.x >= 360.0) {
                teresa->move.x = 0.0f;
                teresa->mode = 1;
            }
            teresa->scale.x = 1.0 - sindf(teresa->move.x) * 0.7;
            teresa->shadowX *= teresa->scale.x;
            break;
        case 4:
            teresa->shadowX = teresa->shadowY = 362.5 / (ghostGuess_CircleRadius - 100.0);
            teresa->faceNo = 2;
            ghostGuess_ModelDataSet(obj->model[0], ghostGuess_TeresaModel[2]);
            if (teresa->timer > 0) {
                teresa->pos.x += teresa->move.x;
                teresa->pos.z += teresa->move.z;
                teresa->shadowZ -= 0.25;
                teresa->timer--;
            }
            break;
        case 5:
            teresa->faceNo = 2;
            ghostGuess_ModelDataSet(obj->model[0], ghostGuess_TeresaModel[2]);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            teresa->pos.y = 5.0f;
            teresa->rot.x = 0.0f;
            teresa->scale.x = teresa->scale.z = 1.2f;
            teresa->scale.y = 0.01f;
            teresa->timer = 0;
            break;
        case 6:
            teresa->timer++;
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            pulse = sindf(fmod(teresa->timer * 14.4, 180.0));
            teresa->pos.y = teresa->timer * 0.04 * 100.0;
            teresa->scale.x = teresa->shadowX = (cosdf(teresa->timer * 3.6) * 0.3 + 1.0) * ((1.0f - pulse) * 0.6 + 0.4);
            teresa->scale.y = teresa->shadowY = sindf(teresa->timer * 3.6) + sindf(teresa->timer * 3.6) * pulse;
            teresa->scale.z = 1.0f;
            if (teresa->timer >= 25) {
                teresa->mode = 1;
                teresa->timer = 0;
            }
            break;
        case 7:
            teresa->timer++;
            if (ghostGuess_GameState == 15) {
                teresa->scale.y = sindf(fmod(((teresa->timer >> 2) + 18) * teresa->timer, 180.0)) * 0.8 + 1.0;
            } else {
                teresa->scale.y = sindf(fmod(teresa->timer * 16, 180.0)) * 0.8 + 1.0;
            }
            teresa->shadowY *= teresa->scale.y;
            break;
        case 9:
            sprite = HuSprGet(ghostGuess_SmokeSprite, teresa->no);
            if (teresa->timer == 0) {
                HuAudFXPlayPlayerChecked(0x21F, 3);
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                SprAttrReset(ghostGuess_SmokeSprite, teresa->no, 0x8000);
                SprPosPerspectiveSet(ghostGuess_SmokeSprite, teresa->no, 0, teresa->pos.x, teresa->pos.y, teresa->pos.z);
                sprite->scaleX *= 4.0;
                sprite->scaleY *= 4.0;
                if (teresa->no == ghostGuess_LeaderNo) {
                    ghostGuess_PrizeCoinNum = 10 - (ghostGuess_LeaderMoveNum >> 1);
                    if (ghostGuess_PrizeCoinNum <= 0) {
                        ghostGuess_PrizeCoinNum = 1;
                    }
                    ghostGuess_PrizeStart(teresa->pos.x, teresa->pos.y, teresa->pos.z, ghostGuess_PrizeCoinNum);
                }
            }
            SprBankSet(ghostGuess_SmokeSprite, teresa->no, teresa->timer >> 1);
            SprPos3DSet(ghostGuess_SmokeSprite, teresa->no, 0, teresa->pos.x, teresa->pos.y, teresa->pos.z);
            face = &sprite->anim->faces[sprite->bankNo];
            face->unk_0A = 32;
            if (teresa->timer >> 1 < 14) {
                teresa->timer++;
            }
            break;
    }
    omSetTra(obj, teresa->pos.x, teresa->pos.y, teresa->pos.z);
    omSetRot(obj, teresa->rot.x, teresa->rot.y + ghostGuess_SwingAngle, teresa->rot.z);
    omSetSca(obj, teresa->scale.x, teresa->scale.y, teresa->scale.z);
    swing = sindf(ghostGuess_CircleAngle * ghostGuess_SwaySpeed[ghostGuess_Level]) * 0.5 * 100.0;
    Hu3DModelPosSet(obj->model[1], teresa->pos.x - swing * sindf(teresa->shadowAngle), 4.0f, teresa->pos.z - swing * cosdf(teresa->shadowAngle));
    Hu3DModelRotSet(obj->model[1], 0.0f, ghostGuess_SwingAngle / 3.0f + teresa->shadowAngle, 0.0f);
    if (teresa->rot.y >= 100.0f && teresa->rot.y <= 260.0f) {
        Hu3DModelScaleSet(obj->model[1], teresa->shadowX, teresa->shadowY, teresa->shadowZ * 1.25);
    } else {
        Hu3DModelScaleSet(obj->model[1], teresa->shadowX, teresa->shadowY, teresa->shadowZ * 1.1);
    }
}

// Does nothing.
void ghostGuess_Dummy(void) {
}

// Stores a pointer in the four work bytes of an object.
void ghostGuess_ObjPtrSet(omObjData* obj, u32 ptr) {
    obj->work[0] = ptr >> 24;
    obj->work[1] = ptr >> 16;
    obj->work[2] = ptr >> 8;
    obj->work[3] = ptr;
}

void *ghostGuess_ObjPtrGet(omObjData* obj) {
    return  (obj->work[0] << 24) |
            (obj->work[1] << 16) |
            (obj->work[2] << 8) |
            obj->work[3];
}

// Shows the data of another model in this model.
void ghostGuess_ModelDataSet(s16 modelNo, s16 srcNo) {
    HmfData *oldHmf;
    HmfData *newHmf;
    HmfModel *model;

    model = &HmfModelData[modelNo];
    oldHmf = model->hmf;
    oldHmf->linkNum = (u16) oldHmf->linkNum - 1;
    newHmf = HmfModelData[srcNo].hmf;
    model->hmf = newHmf;
    newHmf->linkNum = (u16) newHmf->linkNum + 1;
}

extern HmfTexEntry *HuTexTbl;

// Writes the alpha value into the textures of a model.
void ghostGuess_ModelAlphaSet(s32 modelNo, s32 alpha) {
    HmfData *target = HmfModelData[modelNo].hmf;
    HmfTexEntry *entry;
    u32 *color;
    u32 base;
    u8 value;
    s32 i = -1;
    s32 j;

    do {
        i++;
        if (HuTexTbl[i].file == target) {
            entry = &HuTexTbl[i];
            color = (u32 *) HuTexTbl[i].img;
            for (j = 0; j < entry->width * entry->height; j++, color++) {
                base = *color >> 8;
                value = alpha;
                if (value >= 255) {
                    value = 255;
                }
                *color = (base << 8) | value;
            }
        }
    } while (i != 0x80);
}
