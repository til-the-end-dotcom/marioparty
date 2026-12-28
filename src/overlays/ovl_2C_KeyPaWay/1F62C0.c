// Key-Pa-Way: the four players bring the key to the lock on the high stand. A player who has the key can throw it to
// another one. The enemies on the field knock the key away. Everybody gets 10 coins, or loses 5.

#include "KeyPaWay.h"

typedef struct {
    f32 x;
    f32 z;
} FieldPos;

FieldPos keyPaWay_EnemyPosTbl[] = {
    { -600.0f, -100.0f },
    { -300.0f, -350.0f },
    { 0.0f, -600.0f },
    { 300.0f, -350.0f },
    { 600.0f, -100.0f }
};

Vec keyPaWay_StartPosTbl[] = {
    { 0.0f, 0.0f, 900.0f },
    { 300.0f, 0.0f, 900.0f },
    { 450.0f, 0.0f, 900.0f },
    { 600.0f, 0.0f, 900.0f }
};

Vec keyPaWay_OpeningPosTbl[] = {
    { 0.0f, 0.0f, 0.0f },
    { -200.0f, 0.0f, 900.0f },
    { 0.0f, 0.0f, 900.0f },
    { 200.0f, 0.0f, 900.0f }
};

s32 keyPaWay_LongShadowFile[] = { 7, 8, 9, 10, 11, 12 };

// Places where a computer player waits for the key: column and row.
FieldPos keyPaWay_ComPosTbl[][3] = {
    { { -450.0f, 750.0f }, { -450.0f, 0.0f }, { -450.0f, -850.0f } },
    { { 0.0f, 750.0f }, { 0.0f, 0.0f }, { 0.0f, -750.0f } },
    { { 450.0f, 750.0f }, { 450.0f, 0.0f }, { 450.0f, -850.0f } }
};

f32 keyPaWay_KeyRotY = 0.0f;
f32 keyPaWay_KeyFlashAngle = 0.0f;
f32 keyPaWay_KeyFlashY = 0.0f;
u16 keyPaWay_KeyFlashWait = 1;
f32 keyPaWay_KeyScaleX = 0.0f;
f32 keyPaWay_KeyScaleZ = 0.0f;
u16 keyPaWay_KeyWait = 30;
u16 keyPaWay_MusicWait = 30;
s32 keyPaWay_StartPosNo = 1;
u16 keyPaWay_ThrowWait = 0;
s16 keyPaWay_FallWait = 0;
omObjData *keyPaWay_EnemyModelObj = NULL;
u16 keyPaWay_KeyHeldF = 0;
u16 keyPaWay_EnemyThinkWait = 1;
f32 keyPaWay_DoorLeftX = 0.0f;
f32 keyPaWay_DoorRightX = 0.0f;
// Counted up, but never read.
f32 keyPaWay_UnusedValue = 0.0f;
f32 keyPaWay_StandShadowScale = 1.0f;
// Never used.
s32 keyPaWay_UnusedTbl[] = { 0, 0, 0, 0 };
u16 keyPaWay_ExitF = 0;

s32 MgPlayerMotionForce(omObjData *obj, u16 motion);
s32 MgPlayerStateGet(omObjData *obj);
void MgPlayerGrabEnd(omObjData *obj);

// Starts the overlay: sets up the systems and creates the objects.
void keyPaWay_OvlEntry(void) {
    void* data;
    s32 i;

    omInitObjMan(60, 0);
    omSysObjInit();
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    HmfSprInit(15);
    Hu3DAnimInit(1);
    MgPhysicsInit();
    keyPaWay_HumanNum = 0;
    
    for (i = 0; i < 4; i++) {
        if (!(GwPlayer[i].flags & 1)) {
            keyPaWay_HumanNum += 1;
        }
    }
    
    omCameraInit(1);
    keyPaWay_CameraPos.x = 0;
    keyPaWay_CameraPos.y = -100.0f;
    keyPaWay_CameraPos.z = 1880.0f;
    keyPaWay_CameraAt.x = 0;
    keyPaWay_CameraAt.y = 300.0f;
    keyPaWay_CameraAt.z = 700.0f;
    keyPaWay_CameraUp.x = 0;
    keyPaWay_CameraUp.y = 1.0f;
    keyPaWay_CameraUp.z = 0;
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, &keyPaWay_CameraMain), 0xA0);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 44, 44, 64);
    HmfLightColorSet(1, 96, 96, 16);
    HmfLightDirSet(1, 100.0f, 80.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 100.0f, 80.0f, 100.0f);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, 100.0f, 80.0f, 100.0f);
    omMakeGroup(0, 4);
    omMakeGroup(1, 5);
    keyPaWay_EnemyObj = omGetGroupMemberList(1);
    keyPaWay_PlayerObj = omGetGroupMemberList(0);
    omSetStatBit(omAddObj(100, 0, 0, -1, &keyPaWay_Dummy), 0xA0);
    omAddObj(10, 11, 37, 0, &keyPaWay_Player0Init);
    omAddObj(10, 11, 37, 0, &keyPaWay_Player1Init);
    omAddObj(10, 11, 37, 0, &keyPaWay_Player2Init);
    omAddObj(10, 11, 37, 0, &keyPaWay_Player3Init);
    keyPaWay_EnemyCtrlObj = omAddObj(15, 0, 0, -1, &keyPaWay_EnemyCtrlInit);
    omAddObj(20, 6, 4, 1, &keyPaWay_Enemy0Init);
    omAddObj(20, 6, 4, 1, &keyPaWay_Enemy1Init);
    omAddObj(20, 6, 4, 1, &keyPaWay_Enemy2Init);
    omAddObj(20, 6, 4, 1, &keyPaWay_Enemy3Init);
    omAddObj(20, 6, 4, 1, &keyPaWay_Enemy4Init);
    keyPaWay_KeyObj = omAddObj(30, 2, 0, -1, &keyPaWay_KeyInit);
    keyPaWay_StarObj = omAddObj(40, 10, 0, -1, &keyPaWay_StarInit);
    keyPaWay_FlashObj = omAddObj(40, 11, 0, -1, &keyPaWay_FlashInit);
    keyPaWay_StandObj = omAddObj(50, 1, 0, -1, &keyPaWay_StandInit);
    omAddObj(0, 0, 0, -1, &keyPaWay_GameInit);
    keyPaWay_StageObj = omAddObj(6, 6, 0, -1, &keyPaWay_StageInit);
    omAddObj(0x2710, 0, 0, -1, &keyPaWay_ExitWatch);
    keyPaWay_CameraObj = omAddObj(60, 0, 0, -1, &keyPaWay_CameraObjInit);
    keyPaWay_LightObj = omAddObj(40, 2, 0, -1, &keyPaWay_LightInit);
    keyPaWay_LightObj->data = HuMemAllocTag(sizeof(LightWork), 0x7918);
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71", 1); // "ＳＴＡＲ"
    data = DataRead(42);
    keyPaWay_FlashAnim = HuAnimDataRead(data);
    HuMemDirectFree(data);
    data = DataRead(38);
    keyPaWay_EnemyFlashAnim = HuAnimDataRead(data);
    HuMemDirectFree(data);
    keyPaWay_IslandF = _CheckFlag(FLAG_ISLAND);
    keyPaWay_OpeningState = 0;
    SetFadeInTypeAndTime(0, 16);
}

// Clears the values of the game. It lasts 30 seconds.
void keyPaWay_GameInit(omObjData* obj) {
    s32 i;

    keyPaWay_GameState = 0;
    keyPaWay_ResultObj = 0;
    keyPaWay_OpeningObj = 0;
    keyPaWay_Timer = 30;
    keyPaWay_TimerCount = 30;
    keyPaWay_ClearF = 0;
    keyPaWay_ClearPlayerObj = 0;
    
    for (i = 0; i < 4; i++) {
        keyPaWay_PlayerTargetF[i] = 0;
    }
    
    mgPlayStat = 1;
    obj->func_ptr = &keyPaWay_GameMain;
}

extern s16 keyPaWay_ResultMesNo;
extern s16 keyPaWay_ResultState;

void keyPaWay_OpeningMain(omObjData *arg0);
void keyPaWay_ResultMain(void);
// Runs the phases of the minigame.
void keyPaWay_GameMain(void) {
    GMesTimerValueSet((s16) keyPaWay_Timer);
    switch (keyPaWay_GameState) {
        case 0:
            if (keyPaWay_OpeningObj == 0) {
                keyPaWay_OpeningObj = omAddObj(4, 0, 0, -1, keyPaWay_OpeningMain);
            }
            break;
        case 1:
            keyPaWay_TimerCount--;
            if (keyPaWay_TimerCount == 0) {
                keyPaWay_Timer--;
                keyPaWay_TimerCount = 30;
            }
            if (keyPaWay_Timer == 0) {
                keyPaWay_GameState = 2;
                keyPaWay_ResultState = 15;
                keyPaWay_ResultMesNo = 16;
            }
            break;
        case 2:
            if (keyPaWay_ResultObj == 0) {
                keyPaWay_ResultObj = omAddObj(4, 0, 0, -1, keyPaWay_ResultMain);
            }
            break;
    }
}

void keyPaWay_LightInit(omObjData* obj) {
    LightWork* work;

    work = obj->data;
    work->rate = 0;
    work->speed = 0;
    obj->model[0] = LoadFormFile(0x400011, 0xD);
    obj->model[1] = LoadFormFile(0x400010, 0xD);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->func_ptr = NULL;
}

void keyPaWay_LightSet(u16 wait, f32 rate, f32 speed, f32 max) {
    LightWork* work;

    work = keyPaWay_LightObj->data;
    work->rate = rate;
    work->speed = speed;
    work->max = max;
    work->wait = wait;
    Hu3DModelAttrChange(keyPaWay_LightObj->model[0], 4, 0);
    omSetStatBit(keyPaWay_LightObj, 0xA0);
    keyPaWay_LightObj->func_ptr = &keyPaWay_LightMain;
}

// The light that comes in through the open door gets longer.
void keyPaWay_LightMain(omObjData* obj) {
    LightWork* work = obj->data;
    f32 rate;
    
    if (work->wait != 0) {
        work->wait -= 1;
    } else if ((omPauseChk() + omAllPauseF) == 0) {
        rate = work->rate + work->speed;
        work->rate = rate;
        if (work->max < rate) {
            work->rate = work->max;
        }
    }
    Hu3DModelVtxBlend(obj->model[0], obj->model[1], work->rate);
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; char pad_3C[0xC]; f32 radius; } SpreadWork;
f32 keyPaWay_PlayerWayGet(omObjData *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);

extern s8 ContStkY[4];
// Moves a player who stands on another one's place at the end of the game.
void keyPaWay_PlayerSpreadMain(omObjData *playerObj, u8 port) {
    SpreadWork *playerWork = playerObj->data;
    SpreadWork *otherWork;
    omObjData *other;
    f32 x;
    f32 dist;
    f32 angle;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = keyPaWay_PlayerObj[i];
        if (other == keyPaWay_ClearPlayerObj) {
            continue;
        }
        otherWork = other->data;
        if (otherWork->fallSpeed == 1000.0f) {
            continue;
        }
        dist = kmc_sqrtf((playerObj->trans.x - other->trans.x) * (playerObj->trans.x - other->trans.x) + (playerObj->trans.z - other->trans.z) * (playerObj->trans.z - other->trans.z));
        if (dist <= kmc_sqrtf((playerWork->radius + otherWork->radius) * (playerWork->radius + otherWork->radius))) {
            if (kmc_sqrtf(playerObj->trans.x * playerObj->trans.x + playerObj->trans.z * playerObj->trans.z) <= 400.0f) {
                x = 700.0f;
                if (playerObj->trans.x <= 0.0f) {
                    x = -700.0f;
                }
                angle = keyPaWay_PlayerWayGet(playerObj, x, playerObj->trans.z <= 0.0f ? -1000.0f : 1000.0f, 45.0f, 220.0f);
                ContStkX[port] = sindf(angle) * 80.0f;
                ContStkY[port] = -cosdf(angle) * 80.0f;
            } else {
                angle = keyPaWay_PlayerWayGet(playerObj, 0.0f, 0.0f, 45.0f, 220.0f);
                ContStkX[port] = sindf(angle) * 80.0f;
                ContStkY[port] = -cosdf(angle) * 80.0f;
            }
            break;
        }
    }
}

typedef struct { char pad_00[0x40]; f32 speed; char pad_44[4]; f32 radius; } PlayerWayWork;
typedef struct { f32 dist[4]; f32 angle[4]; } Near_800F7134;
// Set, but never read.
extern s16 keyPaWay_ComNoWayF;
extern u16 keyPaWay_ComTurnNum;
f32 keyPaWay_AngleDiffGet(f32 arg0, f32 arg1);

// Direction to the target. Turns by 10 degrees while another player is in the way.
f32 keyPaWay_PlayerWayGet(omObjData *playerObj, f32 targetX, f32 targetZ, f32 angleRange, f32 distRange) {
    Near_800F7134 near;
    PlayerWayWork *work;
    omObjData *obj;
    f32 angle;
    f32 x;
    f32 z;
    s32 i;
    u16 count;
    u16 tries;

    angle = atan2df(targetX - playerObj->trans.x, targetZ - playerObj->trans.z);
    count = 0;
    for (i = 0; i < 4; i++) {
        obj = keyPaWay_PlayerObj[i];
        if (obj != playerObj && obj != keyPaWay_ClearPlayerObj) {
            x = obj->trans.x;
            z = obj->trans.z;
            near.dist[count] = kmc_sqrtf((x - playerObj->trans.x) * (x - playerObj->trans.x) + (z - playerObj->trans.z) * (z - playerObj->trans.z));
            near.angle[count] = atan2df(x - playerObj->trans.x, z - playerObj->trans.z);
            count++;
        }
    }
    if (count != 0) {
        tries = 0;
        keyPaWay_ComTurnNum = keyPaWay_ComNoWayF = 0;
        work = playerObj->data;
        while (1) {
            for (i = 0; i < count; i++) {
                if (keyPaWay_AngleDiffGet(near.angle[i], angle) <= angleRange && near.dist[i] <= distRange) {
                    break;
                }
            }
            if (i == count) {
                x = sindf(angle) * work->speed + playerObj->trans.x;
                z = cosdf(angle) * work->speed + playerObj->trans.z;
                if (work->radius + -700.0f <= x && x <= 700.0f - work->radius && work->radius + -1000.0f <= z && z <= 1000.0f - work->radius) {
                    break;
                }
            }
            keyPaWay_ComTurnNum++;
            if (++tries == 36) {
                keyPaWay_ComNoWayF = 1;
                break;
            }
            angle += 10.0f;
            if (angle > 180.0f) {
                angle -= 360.0f;
            }
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
    }
    return angle;
}

typedef struct {
    /* 0x00 */ char pad_00[20];
    /* 0x14 */ s32 func;
    /* 0x18 */ char pad_18[40];
    /* 0x40 */ void *model;
    /* 0x44 */ char pad_44[12];
    /* 0x50 */ void *data;
} StageObjWork;
typedef struct {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 unk_05;
} StageBoxWork;
typedef struct {
    /* 0x00 */ u16 field;
    /* 0x02 */ u16 doorLeft;
    /* 0x04 */ u16 doorRight;
    /* 0x06 */ char pad_06[2];
    /* 0x08 */ u16 wall;
    /* 0x0A */ u16 light;
} StageModel;
extern s16 keyPaWay_KeybarAnim;
extern omObjData *MgFloorObjs[];
void HmfAnimFlagSet(s16 player, u8 clearBits, u8 setBits);
void HmfAnimBankSet(s32 player, u8 bank);

// Loads the field, the doors and the wall.
void keyPaWay_StageInit(s32 obj) {
    StageObjWork *work = (StageObjWork *) obj;
    u16 floorNo;
    void *data;
    void *data2;
    StageBoxWork *box;

    ((StageModel *) work->model)->field = LoadFormFile(0x400012, 0x289);
    data = DataRead(0x27);
    HmfAnimCreate(HmfModelData[(s16) ((StageModel *) work->model)->field].hmf, data, 0, "00mt001s_IA44");
    Hu3DModelRemakeStatic((s16) ((StageModel *) work->model)->field);
    Hu3DModelDynamicFree((s16) ((StageModel *) work->model)->field);
    HuMemDirectFree(data);
    ((StageModel *) work->model)->doorLeft = LoadFormFile(0x40000E, 0x299);
    ((StageModel *) work->model)->doorRight = LoadFormFile(0x40000F, 0x289);
    ((StageModel *) work->model)->wall = LoadFormFile(0x400013, 0x2029D);
    Hu3DModelPosSet((s16) ((StageModel *) work->model)->wall, 0.0f, 0.0f, -15.0f);
    ((StageModel *) work->model)->light = LoadFormFile(0x40000D, 0x69D);
    data2 = DataRead(0x400014);
    keyPaWay_KeybarAnim = HmfAnimCreate(HmfModelData[(s16) ((StageModel *) work->model)->doorRight].hmf, data2, 0, "keybar_DEF");
    Hu3DModelRemakeStatic((s16) ((StageModel *) work->model)->doorRight);
    Hu3DModelDynamicFree((s16) ((StageModel *) work->model)->doorRight);
    HuMemDirectFree(data2);
    HmfAnimBankSet((s32) keyPaWay_KeybarAnim, 1);
    HmfAnimFlagSet(keyPaWay_KeybarAnim, 1, 1);
    MgStageObjSet(MgFloorObjNum);
    floorNo = MgFloorObjNum;
    MgFloorObjNum = floorNo + 1;
    MgFloorObjs[floorNo] = obj;
    box = HuMemAllocTag(0x2C, 0x7918);
    work->data = box;
    memset(box, 0, 0x2C);
    box->unk_04 = 1;
    box->unk_05 = 0;
    MgObjBoxSet((omObjData *) obj, 0.0f, -700.0f, -1000.0f, 700.0f, 1000.0f);
    work->func = 0;
}

typedef struct {
    /* 0x00 */ char pad_00[52];
    /* 0x34 */ s32 height;
    /* 0x38 */ f32 fallSpeed;
    /* 0x3C */ s32 angle;
    /* 0x40 */ s32 speed;
    /* 0x44 */ f32 brake;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char pad_4C[4];
    /* 0x50 */ s16 flags;
    /* 0x52 */ s8 kind;
    /* 0x53 */ char pad_53;
    /* 0x54 */ s8 unk_54;
    /* 0x55 */ char pad_55[3];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 playerObj;
    /* 0x68 */ void *key;
} KeyObjWork;
typedef struct {
    /* 0x00 */ s16 heldF;
    /* 0x02 */ char pad_02[14];
    /* 0x10 */ f32 speedY;
    /* 0x14 */ char pad_14[4];
    /* 0x18 */ f32 moveX;
    /* 0x1C */ f32 moveZ;
    /* 0x20 */ s16 flashNum;
    /* 0x22 */ char pad_22[2];
    /* 0x24 */ s32 oldPlayerObj;
} KeyInitWork;
typedef struct {
    /* 0x00 */ char pad_00[20];
    /* 0x14 */ void (*func)(omObjData *);
    /* 0x18 */ char pad_18[40];
    /* 0x40 */ void *model;
    /* 0x44 */ char pad_44[12];
    /* 0x50 */ void *data;
} KeyObjPtr;
typedef struct {
    /* 0x00 */ u16 key;
    /* 0x02 */ u16 shadow;
} KeyModel;
extern omObjData *MgObjs[];
void keyPaWay_KeyOpeningMain(omObjData *arg0);

// Loads the key and its shadow.
void keyPaWay_KeyInit(s32 obj) {
    KeyObjPtr *work = (KeyObjPtr *) obj;
    u16 objNo;
    KeyObjWork *keyWork;
    KeyInitWork *key;

    ((KeyModel *) work->model)->key = LoadFormFile(0x400000, 0x699);
    ((KeyModel *) work->model)->shadow = LoadFormFile(6, 0x699);
    Hu3DModelAttrChange((s16) ((KeyModel *) work->model)->shadow, 4, 4);
    keyWork = HuMemAllocTag(0x6C, 0x7918);
    work->data = keyWork;
    keyWork->brake = 0.1f;
    keyWork->radius = 30.0f;
    keyWork->height = 0;
    keyWork->angle = 0;
    keyWork->unk_5C = 0;
    keyWork->kind = 3;
    keyWork->unk_60 = 0;
    keyWork->flags = 0x40;
    keyWork->unk_54 = 1;
    keyWork->fallSpeed = 1000.0f;
    keyWork->speed = 0;
    keyWork->unk_58 = 0.7f;
    keyWork->playerObj = 0;
    omSetTra((omObjData *) obj, 0.0f, 300.0f, 700.0f);
    omSetSca((omObjData *) obj, 0.0f, 1.0f, 0.0f);
    objNo = (u16) MgObjNum;
    MgObjNum = objNo + 1;
    MgObjs[objNo] = obj;
    key = HuMemAllocTag(0x28, 0x7918);
    keyWork->key = key;
    key->heldF = 0;
    key->speedY = key->moveZ = 0.0f;
    key->moveX = 0.0f;
    key->flashNum = 0;
    key->oldPlayerObj = 0;
    work->func = keyPaWay_KeyOpeningMain;
}

void keyPaWay_FlashCreate(f32 arg0, f32 arg1, f32 arg2, f32 arg3);

// The key appears and turns in the air until a player takes it.
void keyPaWay_KeyOpeningMain(omObjData *obj) {
    f32 x;
    f32 z;

    if (keyPaWay_KeyWait != 0) {
        keyPaWay_KeyWait--;
        return;
    }
    if (--keyPaWay_MusicWait == 0) {
        PlayMusic(0x1F);
    }
    if (keyPaWay_KeyScaleX == 0.0f) {
        PlaySound(0x316);
    }
    if (keyPaWay_KeyScaleX < 1.0f) {
        keyPaWay_KeyScaleX += 0.01f;
        keyPaWay_KeyScaleZ += 0.01f;
        if (keyPaWay_KeyScaleX >= 1.0f) {
            keyPaWay_OpeningState = 3;
            keyPaWay_KeyScaleX = keyPaWay_KeyScaleZ = 1.0f;
        }
        omSetSca(obj, keyPaWay_KeyScaleX, obj->scale.y, keyPaWay_KeyScaleZ);
    }
    keyPaWay_KeyFlashY += 1.5f;
    if (--keyPaWay_KeyFlashWait == 0) {
        x = cosdf(-keyPaWay_KeyFlashAngle) * 60.0f;
        z = sindf(-keyPaWay_KeyFlashAngle) * 60.0f;
        keyPaWay_FlashCreate(-9.0f, x + obj->trans.x, obj->trans.y + keyPaWay_KeyFlashY, z + obj->trans.z);
        keyPaWay_KeyFlashWait = 3;
    }
    keyPaWay_KeyFlashAngle += 12.0f;
    if (keyPaWay_KeyFlashAngle >= 360.0f) {
        keyPaWay_KeyFlashAngle -= 360.0f;
    }
    keyPaWay_KeyRotY += 5.0f;
    if (keyPaWay_KeyRotY >= 360.0f) {
        keyPaWay_KeyRotY -= 360.0f;
    }
    omSetRot(obj, obj->rot.x, keyPaWay_KeyRotY, obj->rot.z);
}

typedef struct { s16 heldF; f32 gravity; f32 bounceSpeed; f32 dirX; f32 speedY; f32 dirZ; f32 moveX; f32 moveZ; u16 flashNum; u16 flashWait; omObjData *oldPlayerObj; } KeyWork;
typedef struct { char pad_00[0x30]; s16 comState; } KeyPlayerExtra;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[4]; f32 radius; char pad_4C[4]; u16 flags; char pad_52[0x12]; omObjData *playerObj; KeyWork *key; char pad_6C[0x30]; s16 motTime; char pad_9E[0x10]; u16 hitTime; char pad_B0[0x34]; KeyPlayerExtra *extra; } ObjWork;
double fmod(double x, double y);
void keyPaWay_StarCreate(s16 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
s32 keyPaWay_StandHitCheck(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
// Player who has the key, or NULL.
extern omObjData *keyPaWay_KeyPlayerObj;

// A key that nobody holds flies, and bounces off the floor, the walls, the stand and players.
void keyPaWay_KeyMain(omObjData *obj) {
    ObjWork *work = obj->data;
    KeyWork *key = work->key;
    ObjWork *player;
    f32 scale;
    f32 distance;
    f32 x;
    f32 y;
    f32 z;
    f32 playerX;
    f32 playerY;
    f32 playerZ;
    s32 event;
    u32 i;

    if (work->playerObj != key->oldPlayerObj) {
        if (work->playerObj != NULL) {
            key->heldF = 1;
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            work->fallSpeed = 1000.0f;
            work->speed = 0.0f;
            keyPaWay_KeyPlayerObj = work->playerObj;
        } else {
            scale = (800.0f - obj->trans.y) / 800.0f;
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
            Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
            if (work->speed < 10.0f) {
                work->speed = 10.0f;
            }
            key->heldF = 0;
            player = keyPaWay_KeyPlayerObj->data;
            player->extra->comState = 0;
            keyPaWay_KeyPlayerObj = NULL;
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            key->bounceSpeed = 30.0f;
            key->speedY = 30.0f;
            key->gravity = 6.0f;
            work->speed = 2.0 * fabs(work->speed);
            key->dirX = sindf(work->angle);
            key->dirZ = cosdf(work->angle);
            key->moveX = key->dirX * work->speed;
            key->moveZ = key->dirZ * work->speed;
            work->fallSpeed = 0.0f;
            key->flashNum = 6;
            key->flashWait = 1;
        }
        key->oldPlayerObj = work->playerObj;
    }
    if (keyPaWay_GameState != 1) {
        return;
    }
    event = obj->signals;
    if (event != 0) {
        obj->signals = 0;
        if (event == 1) {
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            keyPaWay_ResultMesNo = 14;
            keyPaWay_GameState = 2;
            keyPaWay_ResultState = 14;
            HuAudSeqFadeOut(0x28);
            PlaySound(0x323);
            for (i = 0; i < 4; i++) {
                player = keyPaWay_PlayerObj[i]->data;
                player->flags |= 0x200;
                player->hitTime = 0;
                player->motTime = 0;
                player->flags &= 0xFFF8;
                omSetSca(keyPaWay_PlayerObj[i], 1.0f, 1.0f, 1.0f);
            }
            return;
        }
    }
    if (key->flashNum != 0) {
        if (--key->flashWait == 0) {
            keyPaWay_FlashCreate(0.0f, obj->trans.x, obj->trans.y, obj->trans.z);
            key->flashWait = 2;
            key->flashNum--;
        }
    }
    if (work->fallSpeed != 1000.0f) {
        if ((u16) keyPaWay_StandHitCheck(obj->trans.x + key->moveX, obj->trans.y, obj->trans.z + key->moveZ, work->radius) == 1) {
            work->speed *= 0.7f;
            key->bounceSpeed -= 5.0f;
            key->dirZ = -key->dirZ;
            key->dirX = -key->dirX;
            key->moveZ = key->dirZ * work->speed;
            key->moveX = key->dirX * work->speed;
        }
        for (i = 0; i < 4; i++) {
            player = keyPaWay_PlayerObj[i]->data;
            if (player->hitTime != 0) {
                x = obj->trans.x + key->moveX;
                y = obj->trans.y + key->speedY;
                z = obj->trans.z + key->moveZ;
                playerX = keyPaWay_PlayerObj[i]->trans.x;
                playerY = keyPaWay_PlayerObj[i]->trans.y;
                playerZ = keyPaWay_PlayerObj[i]->trans.z;
                distance = kmc_sqrtf((playerX - x) * (playerX - x) + (playerY - y) * (playerY - y) + (playerZ - z) * (playerZ - z));
                if (distance <= kmc_sqrtf((player->radius + work->radius) * (player->radius + work->radius))) {
                    work->angle = fmod((f32) (rand8() + rand8()), 360.0);
                    if (key->bounceSpeed < 15.0f) {
                        key->bounceSpeed = 15.0f;
                    }
                    key->speedY = key->bounceSpeed;
                    if (work->speed < 10.0f) {
                        work->speed = 10.0f;
                    }
                    key->dirX = sindf(work->angle);
                    key->dirZ = cosdf(work->angle);
                    key->moveX = key->dirX * work->speed;
                    key->moveZ = key->dirZ * work->speed;
                    break;
                }
            }
        }
        if (obj->trans.x + key->moveX >= 670.0f || obj->trans.x + key->moveX <= -670.0f) {
            work->speed *= 0.3f;
            key->bounceSpeed -= 9.0f;
            key->dirX = -key->dirX;
            key->moveX = key->dirX * work->speed;
            keyPaWay_StarCreate(2, 3, 1.5f, obj->trans.x, obj->trans.y, obj->trans.z);
        }
        if (obj->trans.z + key->moveZ >= 970.0f || obj->trans.z + key->moveZ <= -970.0f) {
            work->speed *= 0.3f;
            key->bounceSpeed -= 9.0f;
            key->dirZ = -key->dirZ;
            key->moveZ = key->dirZ * work->speed;
            keyPaWay_StarCreate(1, 3, 1.5f, obj->trans.x, obj->trans.y, obj->trans.z);
        }
        if (key->bounceSpeed <= 6.0f) {
            if (obj->trans.y <= 0.0f) {
                work->speed *= 0.9f;
                key->bounceSpeed -= 0.05f;
                if (key->bounceSpeed <= 0.0f) {
                    work->speed = 0.0f;
                    work->fallSpeed = 1000.0f;
                    key->moveX = key->speedY = key->moveZ = 0.0f;
                } else {
                    key->moveX = key->dirX * work->speed;
                    key->moveZ = key->dirZ * work->speed;
                }
            } else {
                key->bounceSpeed += 6.0f;
                work->speed += 2.0f;
            }
        }
        if (key->bounceSpeed > 6.0f) {
            obj->trans.y += key->speedY;
            key->speedY -= key->gravity;
            if ((u16) keyPaWay_StandHitCheck(obj->trans.x + key->moveX, obj->trans.y, obj->trans.z + key->moveZ, work->radius) == 1) {
                obj->trans.y = 201.0f;
                if (key->bounceSpeed > 6.0f) {
                    key->speedY = key->bounceSpeed;
                }
            } else if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                key->bounceSpeed -= 6.0f;
                if (key->bounceSpeed > 6.0f) {
                    key->speedY = key->bounceSpeed;
                    work->speed *= 0.9f;
                    key->moveX = key->dirX * work->speed;
                    key->moveZ = key->dirZ * work->speed;
                    keyPaWay_StarCreate(0, 3, 1.5f, obj->trans.x, obj->trans.y, obj->trans.z);
                }
            }
        }
    }
    obj->trans.x += key->moveX;
    obj->trans.z += key->moveZ;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
}

// Loads the stars that a hit throws up.
void keyPaWay_StarInit(omObjData *obj) {
    s16 *usedF = obj->data = HuMemAllocTag(6, 0x7918);
    s32 i;

    obj->model[0] = -1;
    for (i = 1; i < 10; i++) {
        if (i == 1) {
            obj->model[1] = LoadFormFile(3, 0x699);
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[1]);
        }
        Hu3DModelAttrChange(obj->model[i], 4, 4);
    }
    for (i = 0; i < 3; i++) {
        usedF[i] = 0;
    }
    obj->func_ptr = NULL;
}

typedef struct { s16 no; s16 time; s16 num; s16 plane; f32 dist; f32 scale; } StarInitWork;
void keyPaWay_StarMain(omObjData *arg0);

// plane: 0 = on the floor, 1 = on the front or back wall, 2 = on a side wall.
void keyPaWay_StarCreate(s16 plane, s16 num, f32 scale, f32 x, f32 y, f32 z) {
    u16 *usedF = keyPaWay_StarObj->data;
    omObjData *obj;
    StarInitWork *work;
    s16 *model;
    s16 no;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (usedF[i] == 0) {
            no = i;
            usedF[i] = 1;
            break;
        }
    }
    if (i == 3) {
        return;
    }
    obj = omAddObj(0x28, 0, 0, -1, keyPaWay_StarMain);
    work = obj->data = HuMemAllocTag(0x10, 0x7918);
    omSetTra(obj, x, y, z);
    work->no = no;
    work->time = 5;
    work->num = num;
    work->plane = plane;
    work->dist = 50.0f;
    work->scale = scale;
    model = &keyPaWay_StarObj->model[(u16) no * 3 + 1];
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrChange(*model++, 4, 0);
    }
}

typedef struct { u16 no; u16 time; u16 num; u16 plane; f32 dist; f32 scale; } StarWork;

// Moves the stars until they are gone.
void keyPaWay_StarMain(omObjData *obj) {
    s16 *usedF = keyPaWay_StarObj->data;
    StarWork *work = obj->data;
    s16 *model = &keyPaWay_StarObj->model[work->no * 3 + 1];
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    if (--work->time == 0) {
        for (i = 0; i < 3; i++) {
            Hu3DModelAttrChange(*model++, 4, 4);
        }
        usedF[work->no] = 0;
        omDelObj(obj);
        return;
    }
    x = y = z = 0.0f;
    for (i = 0; i < work->num; ) {
        switch (work->plane) {
            case 0:
                x = cosdf(360.0f / work->num * i) * work->dist;
                z = sindf(360.0f / work->num * i) * work->dist;
                break;
            case 1:
                x = cosdf(360.0f / work->num * i) * work->dist;
                y = sindf(360.0f / work->num * i) * work->dist;
                break;
            case 2:
                z = cosdf(360.0f / work->num * i) * work->dist;
                y = sindf(360.0f / work->num * i) * work->dist;
                break;
        }
        Hu3DModelPosSet(*model, x + obj->trans.x, y + obj->trans.y, z + obj->trans.z);
        Hu3DModelScaleSet(*model, work->scale, work->scale, work->scale);
        i++;
        model++;
    }
    work->dist += 40.0f;
}

typedef struct { s16 usedF[10]; s16 spr[10]; } FlashPoolInit;
void HmfSprAttrChange(s16 index, u8 arg1, u8 arg2);

// Creates the sprites of the flash.
void keyPaWay_FlashInit(omObjData *obj) {
    FlashPoolInit *work;
    s32 i;

    work = obj->data = HuMemAllocTag(0x28, 0x7918);
    obj->model[0] = -1;
    for (i = 0; i < 10; i++) {
        work->usedF[i] = 0;
        work->spr[i] = HmfSprModelCreate((void *) -1, 0x69D, 8);
        HmfSprData[work->spr[i]].texture = keyPaWay_FlashAnim;
        HmfModelObjAttrSet(HmfSprData[work->spr[i]].model, 0x40000000, 0x40000000);
        HmfSprAttrChange(work->spr[i], 4, 4);
        HmfSprAlphaSet(work->spr[i], 0xE0);
        HmfSprColorSet(work->spr[i], 0xFF, 0xFF, 0xBE);
    }
    obj->func_ptr = NULL;
}

typedef struct { s16 time; s16 no; f32 speedY; } FlashInitWork;
typedef struct { u16 usedF[10]; s16 spr[10]; } FlashPool;
void HmfSprFrameSet(s16 index, u16 arg1);
void keyPaWay_FlashMain(omObjData *arg0);

// A flash that rises with this speed.
void keyPaWay_FlashCreate(f32 speedY, f32 x, f32 y, f32 z) {
    FlashPool *pool = keyPaWay_FlashObj->data;
    omObjData *obj;
    FlashInitWork *work;
    s16 no;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (pool->usedF[i] == 0) {
            no = i;
            pool->usedF[i] = 1;
            break;
        }
    }
    if (i == 10) {
        return;
    }
    obj = omAddObj(0x28, 1, 0, -1, keyPaWay_FlashMain);
    obj->data = HuMemAllocTag(8, 0x7918);
    omSetTra(obj, x, y, z);
    omSetSca(obj, 3.0f, 3.0f, 3.0f);
    work = obj->data;
    work->time = 30;
    work->speedY = speedY;
    work->no = no;
    obj->model[0] = HmfSprData[pool->spr[(u16) no]].model;
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    HmfSprFrameSet(pool->spr[(u16) no], 0);
}

typedef struct { u16 time; u16 no; f32 speedY; } FlashWork;

// A flash rises for a few frames and is then free again.
void keyPaWay_FlashMain(omObjData *obj) {
    s16 *usedF = keyPaWay_FlashObj->data;
    FlashWork *work = obj->data;

    obj->trans.y += work->speedY;
    if (obj->trans.y < 0.0f) {
        obj->trans.y = 0.0f;
    }
    omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
    if (--work->time == 0) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        usedF[work->no] = 0;
        omDelObj(obj);
    }
}

void keyPaWay_PlayerCreate(omObjData *obj, u16 index);

void keyPaWay_Player0Init(s32 obj) {
    keyPaWay_PlayerCreate(obj, 0);
}

void keyPaWay_Player1Init(omObjData *obj) {
    keyPaWay_PlayerCreate(obj, 1);
}

void keyPaWay_Player2Init(omObjData *obj) {
    keyPaWay_PlayerCreate(obj, 2);
}

void keyPaWay_Player3Init(omObjData *obj) {
    keyPaWay_PlayerCreate(obj, 3);
}

typedef struct {
    s16 hitF;
    char pad_02[0x12];
    s16 throwF;
    u16 comColumn;
    u16 comRow;
    char pad_1A[2];
    f32 comX;
    f32 comZ;
    char pad_24[2];
    s16 shadowF;
    s16 comGoF;
    char pad_2A[6];
    s16 comState;
    char pad_32[0xA];
} PlayerExtraInit;
typedef struct {
    char pad_00[0x3C];
    f32 angle;
    char pad_40[0x18];
    s8 playerNo;
    char pad_59[0x7F];
    s16 *motData;
    s32 (*hitFunc)(omObjData *, omObjData *);
    char pad_E0[4];
    PlayerExtraInit *extra;
} PlayerInitWork;
extern u16 keyPaWay_PlayerPosNo[];
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void keyPaWay_PlayerOpeningMain(omObjData *arg0);
s32 keyPaWay_PlayerHitFunc(omObjData *arg0, omObjData *arg1);

// Loads the character with the motions and sets the start values.
void keyPaWay_PlayerCreate(omObjData *obj, u16 playerNo) {
    PlayerInitWork *work;
    PlayerExtraInit *extra;
    u8 charNo = GwPlayer[playerNo].character;
    u16 shadowNo = CharFileNoTbl[charNo].charNo;
    s32 dir = CharFileNoTbl[charNo].motionDir;
    s32 modelFile = CharFileNoTbl[charNo].model[0];
    s32 anim;

    MgPlayerCreate(obj, dir, modelFile, playerNo, 0x20699, 0xA99);
    work = obj->data;
    work->angle = 180.0f;
    work->hitFunc = keyPaWay_PlayerHitFunc;
    extra = work->extra = HuMemAllocTag(sizeof(PlayerExtraInit), 31000);
    extra->hitF = 0;
    extra->comState = 1;
    extra->comGoF = 0;
    extra->throwF = 0;
    extra->shadowF = 1;
    if (MgPlayerNum == 0) {
        obj->model[3] = LoadFormFile(0x19, 0x69D);
        obj->model[4] = LoadFormFile(0x1A, 0x69D);
    } else {
        obj->model[3] = Hu3DModelLink(keyPaWay_PlayerObj[0]->model[3]);
        obj->model[4] = Hu3DModelLink(keyPaWay_PlayerObj[0]->model[4]);
    }
    obj->model[9] = LoadFormFile(keyPaWay_LongShadowFile[shadowNo] | 0x400000, 0x69D);
    switch (charNo) {
        case 0:
            anim = 0xF;
            break;
        case 1:
            anim = 0x38;
            break;
        case 2:
            anim = 0x38;
            break;
        case 3:
            anim = 0x38;
            break;
        case 4:
            anim = 0xF;
            break;
        case 5:
            anim = 0x38;
            break;
    }
    MgPlayerMotionRegisterData(obj, 13, dir | anim, 1, 120);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 19);
    MgPlayerMotionRegisterData(obj, 9, dir | 0xA, 1, 39);
    MgPlayerMotionRegisterData(obj, 14, dir | 0x10, 1, 120);
    MgPlayerMotionRegisterData(obj, 17, dir | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 18, dir | 0x1C, 0, 0);
    MgPlayerMotionRegisterData(obj, 19, dir | 0x1D, 0, 0);
    MgPlayerMotionRegisterData(obj, 10, dir | 0x1E, 1, 39);
    MgPlayerMotionRegisterData(obj, 22, dir | 0x65, 1, 0);
    MgPlayerMotionRegisterData(obj, 21, dir | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 20, dir | 0x5F, 2, 0);
    MgPlayerMotionRegisterData(obj, 32, dir | 0x67, 0, 0);
    MgPlayerMotionRegisterData(obj, 33, dir | 0x68, 0, 0);
    MgPlayerMotionRegisterData(obj, 34, dir | 0x69, 0, 0);
    MgPlayerMotionRegister(obj, 35, dir | 0x6C, 2, 0);
    obj->motion[36] = obj->motion[1];
    work->motData[72] = work->motData[2];
    work->motData[73] = work->motData[3];
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    if (((u32) dir >> 16) == 5) {
        obj->scale.x = obj->scale.y = obj->scale.z = 0.95f;
    }
    if (((u32) dir >> 16) == 3) {
        obj->scale.x = obj->scale.y = obj->scale.z = 1.1f;
    }
    if (GwPlayer[work->playerNo].group == 0) {
        omSetTra(obj, keyPaWay_StartPosTbl[0].x, keyPaWay_StartPosTbl[0].y, keyPaWay_StartPosTbl[0].z);
        Hu3DModelPosSet(obj->model[1], keyPaWay_StartPosTbl[0].x, keyPaWay_StartPosTbl[0].y, keyPaWay_StartPosTbl[0].z);
        extra->comColumn = 1;
        extra->comRow = 1;
        extra->comX = keyPaWay_ComPosTbl[1][1].x;
        extra->comZ = keyPaWay_ComPosTbl[1][1].z;
        keyPaWay_PlayerPosNo[MgPlayerNum] = 0;
    } else {
        omSetTra(obj, keyPaWay_StartPosTbl[keyPaWay_StartPosNo].x, keyPaWay_StartPosTbl[keyPaWay_StartPosNo].y, keyPaWay_StartPosTbl[keyPaWay_StartPosNo].z);
        Hu3DModelPosSet(obj->model[1], keyPaWay_StartPosTbl[keyPaWay_StartPosNo].x, keyPaWay_StartPosTbl[keyPaWay_StartPosNo].y, keyPaWay_StartPosTbl[keyPaWay_StartPosNo].z);
        extra->comColumn = keyPaWay_StartPosNo - 1;
        extra->comRow = 1;
        extra->comX = keyPaWay_ComPosTbl[keyPaWay_StartPosNo - 1][1].x;
        extra->comZ = keyPaWay_ComPosTbl[keyPaWay_StartPosNo - 1][extra->comRow].z;
        keyPaWay_PlayerPosNo[MgPlayerNum] = keyPaWay_StartPosNo;
        keyPaWay_StartPosNo++;
    }
    MgPlayerObjs[MgPlayerNum++] = obj;
    obj->func_ptr = keyPaWay_PlayerOpeningMain;
}

typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x16]; s8 padNo; char pad_57; s8 playerNo; } PlayerPadWork;
void keyPaWay_PlayerMain(omObjData *arg0);

extern u16 ContBtn[4];
// The first player takes the key while the others walk to their places.
void keyPaWay_PlayerOpeningMain(omObjData *obj) {
    PlayerPadWork *work;
    s16 stickX;
    s16 stickY;
    u16 trigger;
    u16 button;

    if ((u16) keyPaWay_GameState != 0) {
        obj->func_ptr = keyPaWay_PlayerMain;
        keyPaWay_PlayerMain(obj);
        return;
    }
    work = obj->data;
    stickX = (s8) (u8) ContStkX[work->padNo];
    stickY = (s8) (u8) ContStkY[work->padNo];
    trigger = ContBtnTrg[work->padNo];
    button = ContBtn[work->padNo];
    ContStkX[work->padNo] = ContStkY[work->padNo] = 0;
    ContBtnTrg[work->padNo] &= 0x3FFF;
    ContBtn[work->padNo] &= 0x3FFF;
    if ((u16) keyPaWay_OpeningState == 3 || (u16) keyPaWay_OpeningState == 4) {
        if ((u16) keyPaWay_OpeningState == 3) {
            if (GwPlayer[work->playerNo].group == 0) {
                if (keyPaWay_KeyPlayerObj == 0) {
                    ContStkY[work->padNo] = 80;
                    if (obj->trans.z < 750.0f && keyPaWay_KeyPlayerObj == 0) {
                        ContBtn[work->padNo] |= 0x8000;
                        ContBtnTrg[work->padNo] |= 0x8000;
                    }
                } else if (keyPaWay_KeyObj->func_ptr != keyPaWay_KeyMain) {
                    keyPaWay_KeyObj->func_ptr = keyPaWay_KeyMain;
                    omSetRot(keyPaWay_KeyObj, 0.0f, 0.0f, 0.0f);
                }
            } else if (obj->trans.x > keyPaWay_OpeningPosTbl[keyPaWay_PlayerPosNo[work->playerNo]].x) {
                ContStkX[work->padNo] = -80;
            }
        } else if (GwPlayer[work->playerNo].group != 0) {
            if (keyPaWay_OpeningPosTbl[keyPaWay_PlayerPosNo[work->playerNo]].x + 80.0f < obj->trans.x) {
                ContStkX[work->padNo] = -80;
            } else if (work->angle != 180.0f) {
                ContStkY[work->padNo] = 80;
            }
        }
    }
    MgPlayerMain(obj);
    ContStkX[work->padNo] = stickX;
    ContStkY[work->padNo] = stickY;
    ContBtnTrg[work->padNo] = trigger;
    ContBtn[work->padNo] = button;
}

typedef struct { s16 hitF; char pad_02[6]; f32 rotSpeed; f32 moveX; f32 moveZ; char pad_14[0x10]; s16 moveTime; } PlayerExtra;
typedef struct { char pad_00[0x3C]; f32 angle; f32 speed; char pad_44[0xC]; u16 flags; char pad_52; s8 floorNo; char pad_54[2]; s8 padNo; char pad_57; s8 playerNo; char pad_59[0x55]; u16 hitTime; char pad_B0[0x34]; PlayerExtra *extra; } PlayerWork;
typedef struct { char pad_00[0x2A]; s16 flashSpr; s16 flashModel; } EnemyFlash;
typedef struct { char pad_00[0x68]; EnemyFlash *enemy; } EnemyFlashPtr;
#define STATE ((u16) keyPaWay_ResultState)
void keyPaWay_PlayerEndMain(omObjData *arg0);
void keyPaWay_ComMain(omObjData *arg0);
extern f32 keyPaWay_ClearPosX;
extern f32 keyPaWay_ClearPosZ;

// The game is won when the player with the key stands on the stand.
void keyPaWay_PlayerMain(omObjData *obj) {
    PlayerWork *work = obj->data;
    PlayerExtra *extra = work->extra;
    u16 button = ContBtn[work->padNo];
    u16 trigger = ContBtnTrg[work->padNo];
    s8 stickX = ContStkX[work->padNo];
    s8 stickY = ContStkY[work->padNo];
    EnemyFlash *enemy;
    s16 i;

    if (keyPaWay_GameState == 2) {
        MgSeStopAll();
        obj->func_ptr = keyPaWay_PlayerEndMain;
        keyPaWay_PlayerEndMain(obj);
        return;
    }
    if (GwPlayer[work->playerNo].flags & 1) {
        ContBtn[work->padNo] = ContBtnTrg[work->padNo] = ContStkX[work->padNo] = ContStkY[work->padNo] = 0;
        keyPaWay_ComMain(obj);
    }
    MgPlayerMain(obj);
    ContBtn[work->padNo] = button;
    ContBtnTrg[work->padNo] = trigger;
    ContStkX[work->padNo] = stickX;
    ContStkY[work->padNo] = stickY;
    if (work->hitTime == 0) {
        extra->hitF = 0;
    }
    // Floor 1 is the stand.
    if (keyPaWay_KeyPlayerObj == obj && work->floorNo == 1) {
        keyPaWay_ClearPosX = obj->trans.x;
        keyPaWay_ClearPosZ = obj->trans.z;
        keyPaWay_ClearF = 1;
        keyPaWay_ResultMesNo = 2;
        keyPaWay_GameState = 2;
        keyPaWay_ResultState = 4;
        extra->rotSpeed = (180.0 - fabs(work->angle)) / 5.0;
        if (work->angle < 0.0f) {
            extra->rotSpeed = -extra->rotSpeed;
        }
        work->speed = 0.0f;
        extra->moveX = (work->speed - obj->trans.x) / 5.0f;
        extra->moveZ = (-850.0f - obj->trans.z) / 5.0f;
        extra->moveTime = 5;
        keyPaWay_ClearPlayerObj = obj;
        for (i = 0; i < 4; i++) {
            work = keyPaWay_PlayerObj[i]->data;
            extra = work->extra;
            MgStickSmoothReset(keyPaWay_PlayerObj[i]);
            work->speed = 0.0f;
            work->flags |= 0x200;
            extra->rotSpeed = (180.0 - fabs(work->angle)) / 5.0;
            if (work->angle < 0.0f) {
                extra->rotSpeed = -extra->rotSpeed;
            }
            extra->moveTime = 5;
            GwPlayer[i].coins_mg += 10;
        }
        PlaySound(0x326);
        for (i = 0; i < 5; i++) {
            Hu3DModelAttrChange(keyPaWay_EnemyObj[i]->model[0], 4, 4);
            enemy = ((EnemyFlashPtr *) keyPaWay_EnemyObj[i]->data)->enemy;
            Hu3DModelAttrChange(enemy->flashModel, 4, 0);
            Hu3DModelPosSet(enemy->flashModel, keyPaWay_EnemyObj[i]->trans.x, keyPaWay_EnemyObj[i]->trans.y + 50.0f, keyPaWay_EnemyObj[i]->trans.z + 100.0f);
            HmfSprAttrChange(enemy->flashSpr, 4, 4);
            HmfSprAttrChange(enemy->flashSpr, 1, 0);
            HmfSprFrameSet(enemy->flashSpr, 0);
        }
    }
}

typedef struct { char pad_00[8]; f32 rotSpeed; f32 moveX; f32 moveZ; u16 throwF; char pad_16[0xE]; u16 moveTime; u16 shadowF; } PlayerEndExtra;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; s32 speed; char pad_44[0xC]; u16 flags; char pad_52[4]; u8 padNo; char pad_57; s8 playerNo; char pad_59[0x43]; s16 motTime; char pad_9E[0x10]; s16 hitTime; char pad_B0[0x34]; PlayerEndExtra *extra; } PlayerEndWork;
void keyPaWay_CameraMoveSet(u16 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);
void Hu3DMotionCopy(s16 modelId, s16 srcId);
void MgPlayerThrow(omObjData *, f32);

#define STATE ((u16) keyPaWay_ResultState)
// After a win: the player on the stand throws the key into the lock.
void keyPaWay_PlayerEndMain(omObjData *obj) {
    PlayerEndWork *work = obj->data;
    u8 padNo = work->padNo;
    u8 stickX = ContStkX[padNo];
    u8 stickY = ContStkY[padNo];
    u16 trigger = ContBtnTrg[padNo];
    u16 button = ContBtn[padNo];
    PlayerEndExtra *extra;
    f32 frame;
    s16 i;
    s16 count;
    f32 speed;

    ContStkX[padNo] = ContStkY[padNo] = 0;
    ContBtnTrg[padNo] = ContBtn[padNo] = 0;
    if (STATE == 4) {
        keyPaWay_ResultState = 5;
    }
    extra = work->extra;
    if (obj == keyPaWay_ClearPlayerObj && STATE != 15) {
        if (STATE == 6) {
            if (extra->moveTime != 0) {
                MgPlayerMain(obj);
                work->angle += extra->rotSpeed;
                omSetTra(obj, obj->trans.x + extra->moveX, 200.0f, obj->trans.z + extra->moveZ);
                extra->moveTime--;
            } else {
                for (i = 0; i < 5; i++) {
                }
                if (i == 5) {
                    keyPaWay_ResultState = 7;
                    work->angle = 180.0f;
                    keyPaWay_ThrowWait = 20;
                    keyPaWay_CameraMoveSet(20, 0.0f, 250.0f, 800.0f, 0.0f, 250.0f, -700.0f);
                }
                MgPlayerMain(obj);
            }
        } else if (STATE == 5) {
            keyPaWay_FallWait++;
            MgPlayerMain(obj);
            omSetTra(obj, keyPaWay_ClearPosX, 200.0f, keyPaWay_ClearPosZ);
        } else if (STATE == 7) {
            if (--keyPaWay_ThrowWait == 0) {
                keyPaWay_ResultState = 8;
                MgPlayerGrabEnd(obj);
                Hu3DMotionCopy(obj->model[0], ((u16 *) obj->motion)[0x23] & 0x3FFF);
            }
        } else if (STATE == 8) {
            frame = Hu3DMotionTimeGet(obj->model[0]);
            if (Hu3DModelMotionMaxTimeGet(obj->model[0]) <= frame) {
                keyPaWay_ResultState = 9;
                for (i = 0; i < 5; i++) {
                    Hu3DMotionCopy(keyPaWay_EnemyObj[i]->model[0], keyPaWay_EnemyObj[i]->motion[2]);
                }
                MgPlayerMotionSet(obj, 0);
            } else if (Hu3DMotionTimeGet(obj->model[0]) > 50.0f && extra->throwF == 0) {
                PlaySound(0x320);
                extra->throwF = 1;
                MgPlayerThrow(obj, 0.0f);
                omSetTra(keyPaWay_KeyObj, obj->trans.x, obj->trans.y + 90.0f, obj->trans.z - 30.0f);
                omSetRot(keyPaWay_KeyObj, 270.0f, 0.0f, 0.0f);
                ((PlayerEndWork *) keyPaWay_KeyObj->data)->flags &= 0xFFDF;
                MgStickSmoothReset(obj);
            }
            HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, work->angle, 0.0f);
        } else {
            MgPlayerMain(obj);
            if (extra->shadowF == 0) {
                Hu3DModelAttrChange(obj->model[1], 4, 4);
            }
        }
    } else if ((STATE == 5) | (STATE == 14)) {
        if ((STATE == 5 && obj->trans.y > 0.0f) || (STATE == 14 && work->fallSpeed != 1000.0f)) {
            if ((obj->trans.x <= 0.0f) ? !(obj->trans.x <= -550.0f) : (obj->trans.x >= 550.0f)) {
                ContStkX[padNo] = -80;
            } else {
                ContStkX[padNo] = 80;
            }
            if ((obj->trans.z <= 0.0f) ? !(obj->trans.z <= -750.0f) : (obj->trans.z >= 750.0f)) {
                ContStkY[padNo] = 80;
            } else {
                ContStkY[padNo] = -80;
            }
            ContBtn[padNo] |= 0x8000;
            ContBtnTrg[padNo] |= 0x8000;
        } else {
            keyPaWay_PlayerSpreadMain(obj, padNo);
        }
        MgPlayerMain(obj);
        if (STATE == 14 && work->playerNo == 0) {
            keyPaWay_FallWait++;
        }
    } else {
        if (STATE == 6 && extra->moveTime != 0) {
            work->angle += extra->rotSpeed;
            if (--extra->moveTime == 0) {
                MgPlayerMotionSet(obj, 0);
            }
        }
        MgPlayerMain(obj);
        if (extra->shadowF == 0) {
            Hu3DModelAttrChange(obj->model[1], 4, 4);
        }
    }
    ContStkX[padNo] = stickX;
    ContStkY[padNo] = stickY;
    ContBtnTrg[padNo] = trigger;
    ContBtn[padNo] = button;
    if ((STATE == 5 && obj == keyPaWay_ClearPlayerObj) || (u16) keyPaWay_FallWait == 150) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (keyPaWay_PlayerObj[i] == keyPaWay_ClearPlayerObj) {
                count++;
            } else if (keyPaWay_PlayerObj[i]->trans.y <= 0.0f) {
                count++;
            }
        }
        if (count == 4 || (u16) keyPaWay_FallWait == 150) {
            mgPlayStat = 2;
            if (STATE != 14) {
                for (i = 0; i < 4; i++) {
                    work = keyPaWay_PlayerObj[i]->data;
                    work->hitTime = 0;
                    work->motTime = 0;
                    work->flags &= 0xFFF8;
                    omSetSca(keyPaWay_PlayerObj[i], 1.0f, 1.0f, 1.0f);
                    extra = work->extra;
                    MgStickSmoothReset(keyPaWay_PlayerObj[i]);
                    MgPlayerMotionForce(keyPaWay_PlayerObj[i], 0x24);
                    work->speed = 0;
                    speed = (180.0 - fabs(work->angle)) / 5.0;
                    extra->rotSpeed = speed;
                    if (work->angle < 0.0f) {
                        extra->rotSpeed = -speed;
                    }
                    extra->moveTime = 5;
                }
                keyPaWay_ResultState = 6;
            }
        }
    }
}

void keyPaWay_EnemyCreate(omObjData *obj, u16 link, u16 idx);

void keyPaWay_Enemy0Init(omObjData *obj) {
    keyPaWay_EnemyCreate(obj, 0, 0);
}

void keyPaWay_Enemy1Init(omObjData *obj) {
    keyPaWay_EnemyCreate(obj, 1, 0);
}

void keyPaWay_Enemy2Init(omObjData *obj) {
    keyPaWay_EnemyCreate(obj, 2, 0);
}

void keyPaWay_Enemy3Init(omObjData *obj) {
    keyPaWay_EnemyCreate(obj, 3, 0);
}

void keyPaWay_Enemy4Init(omObjData *obj) {
    keyPaWay_EnemyCreate(obj, 4, 0);
}

typedef struct { char pad_00[2]; s16 no; } EnemyNoWork;
typedef struct { char pad_00[0x34]; f32 height; f32 fallSpeed; f32 angle; f32 speed; f32 brake; f32 radius; char pad_4C[4]; s16 flags; s8 kind; char pad_53; s8 unk_54; char pad_55[7]; s32 unk_5C; s32 unk_60; char pad_64[4]; EnemyNoWork *enemy; } EnemyObjInitWork;
void keyPaWay_EnemyModelSet(omObjData *arg0, u16 arg1);

// kind is always 0.
void keyPaWay_EnemyCreate(omObjData *obj, u16 no, u16 kind) {
    EnemyObjInitWork *work = HuMemAllocTag(0x6C, 0x7918);
    u16 objNo;

    obj->data = work;
    work->brake = 0.1f;
    work->radius = 45.0f;
    work->height = 100.0f;
    work->angle = 0.0f;
    work->unk_5C = 0;
    work->kind = 7;
    work->unk_60 = 0;
    work->flags = 0;
    work->unk_54 = 1;
    work->enemy = NULL;
    work->fallSpeed = 1000.0f;
    work->speed = 0.0f;
    keyPaWay_EnemyModelSet(obj, kind);
    work->enemy->no = no;
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    omSetTra(obj, keyPaWay_EnemyPosTbl[no].x, 0.0f, keyPaWay_EnemyPosTbl[no].z);
    objNo = MgObjNum++;
    MgObjs[objNo] = (s32) obj;
}

typedef struct { char pad_00[4]; s16 state; s16 kind; s16 unk_08; s16 unk_0A; char pad_0C[0xC]; f32 speed; f32 unk_1C; char pad_20[4]; f32 radius; s16 awayTime; s16 flashSpr; s16 flashModel; char pad_2E[6]; s16 unk_34; char pad_36[2]; } EnemyInitWork;
typedef struct { char pad_00[0x40]; f32 speed; char pad_44[0x24]; EnemyInitWork *enemy; } EnemyObjPtr;
void keyPaWay_EnemyMain(omObjData *arg0);

// Only the first enemy loads the model. The others link to it. Enemies are faster with more human players.
void keyPaWay_EnemyModelSet(omObjData *obj, u16 kind) {
    EnemyObjPtr *work = obj->data;
    EnemyInitWork *enemy;

    enemy = work->enemy = HuMemAllocTag(0x38, 0x7918);
    enemy->kind = kind;
    enemy->unk_0A = 0;
    enemy->unk_1C = 0.0f;
    enemy->awayTime = 0;
    enemy->unk_34 = 1;
    if (kind == 0) {
        if (keyPaWay_EnemyModelObj == NULL) {
            obj->model[0] = LoadFormFile(0x400002, 0x20699);
            MotionRead(obj, 0, 0x400004);
            MotionRead(obj, 1, 0x400003);
            MotionRead(obj, 2, 0x400005);
            keyPaWay_EnemyModelObj = obj;
        } else {
            obj->model[0] = Hu3DModelLink(keyPaWay_EnemyModelObj->model[0]);
            obj->motion[0] = keyPaWay_EnemyModelObj->motion[0];
            obj->motion[1] = keyPaWay_EnemyModelObj->motion[1];
            obj->motion[2] = keyPaWay_EnemyModelObj->motion[2];
        }
        enemy->flashSpr = HmfSprModelCreate((void *) -1, 0x69D, 8);
        HmfSprData[enemy->flashSpr].texture = keyPaWay_EnemyFlashAnim;
        enemy->flashModel = HmfSprData[enemy->flashSpr].model;
        HmfModelObjAttrSet(enemy->flashModel, 0x40000000, 0x40000000);
        Hu3DModelScaleSet(enemy->flashModel, 2.0f, 2.0f, 2.0f);
        HmfSprAttrChange(enemy->flashSpr, 1, 1);
        enemy->state = 0;
        work->speed = enemy->speed = (370.0f + keyPaWay_HumanNum * 2.5f) / 30.0f;
        enemy->unk_08 = 10;
        enemy->radius = 200.0f;
        obj->func_ptr = keyPaWay_EnemyMain;
    }
}

void keyPaWay_EnemyCtrlInit(omObjData* obj) {
    obj->work[0] = 0;
    obj->func_ptr = &keyPaWay_EnemyCtrlMain;
}

typedef struct { char pad_00[4]; s16 state; char pad_06[6]; omObjData *targetObj; f32 targetX; f32 targetZ; } EnemyGoalWork;
typedef struct { char pad_00[0x68]; EnemyGoalWork *enemy; } EnemyGoalPtr;
void keyPaWay_EnemyGuardSet(omObjData *arg0, omObjData *arg1);

// Gives the enemies a new goal every few frames. The nearest one goes to the key.
void keyPaWay_EnemyCtrlMain(void) {
    f32 dist[5];
    f32 min;
    omObjData *obj;
    omObjData *nearest;
    EnemyGoalWork *enemy;
    EnemyGoalPtr *work;
    s32 i;

    if (keyPaWay_GameState == 1 && --keyPaWay_EnemyThinkWait == 0) {
        keyPaWay_EnemyThinkWait = (u8) (rand8() % 3) + 4;
        if (keyPaWay_KeyHeldF == 1 && keyPaWay_KeyPlayerObj == NULL) {
            keyPaWay_KeyHeldF = 0;
        }
        if (keyPaWay_KeyHeldF == 0 && keyPaWay_KeyPlayerObj != NULL) {
            keyPaWay_KeyHeldF = 1;
        }
        if (keyPaWay_KeyHeldF == 0) {
            min = 10000.0f;
            for (i = 0; i < 5; i++) {
                obj = keyPaWay_EnemyObj[i];
                dist[i] = kmc_sqrtf((keyPaWay_KeyObj->trans.x - obj->trans.x) * (keyPaWay_KeyObj->trans.x - obj->trans.x) + (keyPaWay_KeyObj->trans.z - obj->trans.z) * (keyPaWay_KeyObj->trans.z - obj->trans.z));
                if (dist[i] < min) {
                    min = dist[i];
                    nearest = obj;
                }
            }
            if (min <= 300.0f) {
                keyPaWay_EnemyGuardSet(nearest, keyPaWay_KeyObj);
                // Original quirk: nearest has no value when no player was found.
                work = nearest->data;
                enemy = work->enemy;
                enemy->state = 2;
                enemy->targetObj = keyPaWay_KeyObj;
                enemy->targetX = keyPaWay_KeyObj->trans.x;
                enemy->targetZ = keyPaWay_KeyObj->trans.z;
            } else {
                for (i = 0; i < 5; i++) {
                    work = keyPaWay_EnemyObj[i]->data;
                    enemy = work->enemy;
                    enemy->state = 2;
                    enemy->targetObj = keyPaWay_KeyObj;
                    enemy->targetX = keyPaWay_KeyObj->trans.x;
                    enemy->targetZ = keyPaWay_KeyObj->trans.z;
                }
            }
        } else {
            min = 10000.0f;
            for (i = 0; i < 5; i++) {
                obj = keyPaWay_EnemyObj[i];
                dist[i] = kmc_sqrtf((keyPaWay_KeyPlayerObj->trans.x - obj->trans.x) * (keyPaWay_KeyPlayerObj->trans.x - obj->trans.x) + (keyPaWay_KeyPlayerObj->trans.z - obj->trans.z) * (keyPaWay_KeyPlayerObj->trans.z - obj->trans.z));
                if (dist[i] < min) {
                    min = dist[i];
                    nearest = obj;
                }
            }
            keyPaWay_EnemyGuardSet(nearest, keyPaWay_KeyPlayerObj);
            work = nearest->data;
            enemy = work->enemy;
            enemy->state = 3;
            enemy->targetObj = keyPaWay_KeyPlayerObj;
            enemy->targetX = keyPaWay_KeyPlayerObj->trans.x;
            enemy->targetZ = keyPaWay_KeyPlayerObj->trans.z;
        }
    }
}

typedef struct { char pad_00[4]; u16 state; char pad_06[6]; omObjData *targetObj; f32 targetX; f32 targetZ; } EnemyGuardWork;
typedef struct { char pad_00[0x68]; EnemyGuardWork *enemy; } EnemyGuardPtr;
typedef struct { f32 dist[4]; f32 x[4]; f32 z[4]; u16 order[4]; } GuardPos;

// The other enemies go between a player and the key.
void keyPaWay_EnemyGuardSet(omObjData *skipObj, omObjData *keyObj) {
    GuardPos path;
    omObjData *obj;
    omObjData *playerObj;
    EnemyGuardWork *enemy;
    f32 length;
    f32 other;
    f32 angle;
    f32 angle2;
    u16 temp;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        keyPaWay_PlayerTargetF[i] = 0;
    }
    for (j = 0; j < 5; j++) {
        obj = keyPaWay_EnemyObj[j];
        if (obj != skipObj) {
            enemy = ((EnemyGuardPtr *) obj->data)->enemy;
            for (i = 0; i < 4; i++) {
                playerObj = keyPaWay_PlayerObj[i];
                path.x[i] = (keyObj->trans.x - playerObj->trans.x) * 0.75f + playerObj->trans.x;
                path.z[i] = (keyObj->trans.z - playerObj->trans.z) * 0.75f + playerObj->trans.z;
                path.dist[i] = kmc_sqrtf((path.x[i] - obj->trans.x) * (path.x[i] - obj->trans.x) + (path.z[i] - obj->trans.z) * (path.z[i] - obj->trans.z));
                path.order[i] = i;
            }
            for (i = 0; i < 3; i++) {
                if (path.dist[path.order[i]] > path.dist[path.order[i + 1]]) {
                    temp = path.order[i + 1];
                    path.order[i + 1] = path.order[i];
                    path.order[i] = temp;
                }
            }
            for (i = 0; i < 4; i++) {
                if ((u16) keyPaWay_PlayerTargetF[path.order[i]] != 1) {
                    enemy->targetObj = keyPaWay_PlayerObj[path.order[i]];
                    enemy->targetX = path.x[path.order[i]];
                    enemy->targetZ = path.z[path.order[i]];
                    keyPaWay_PlayerTargetF[path.order[i]] = 1;
                    length = kmc_sqrtf((enemy->targetObj->trans.x - obj->trans.x) * (enemy->targetObj->trans.x - obj->trans.x) + (enemy->targetObj->trans.z - obj->trans.z) * (enemy->targetObj->trans.z - obj->trans.z));
                    if (keyPaWay_KeyPlayerObj == NULL) {
                        angle = atan2df(obj->trans.z - keyPaWay_KeyObj->trans.z, obj->trans.x - keyPaWay_KeyObj->trans.x);
                        other = kmc_sqrtf((enemy->targetObj->trans.x - keyPaWay_KeyObj->trans.x) * (enemy->targetObj->trans.x - keyPaWay_KeyObj->trans.x) + (enemy->targetObj->trans.z - keyPaWay_KeyObj->trans.z) * (enemy->targetObj->trans.z - keyPaWay_KeyObj->trans.z));
                        angle2 = atan2df(keyPaWay_KeyObj->trans.z - enemy->targetObj->trans.z, keyPaWay_KeyObj->trans.x - enemy->targetObj->trans.x);
                    } else {
                        angle = atan2df(obj->trans.z - enemy->targetObj->trans.z, obj->trans.x - enemy->targetObj->trans.x);
                        other = kmc_sqrtf((enemy->targetObj->trans.x - keyPaWay_KeyPlayerObj->trans.x) * (enemy->targetObj->trans.x - keyPaWay_KeyPlayerObj->trans.x) + (enemy->targetObj->trans.z - keyPaWay_KeyPlayerObj->trans.z) * (enemy->targetObj->trans.z - keyPaWay_KeyPlayerObj->trans.z));
                        angle2 = atan2df(keyPaWay_KeyPlayerObj->trans.z - enemy->targetObj->trans.z, keyPaWay_KeyPlayerObj->trans.x - enemy->targetObj->trans.x);
                    }
                    if ((u8) (rand8() % 10) < 3 || (keyPaWay_AngleDiffGet(angle, angle2) < 20.0f && length < other)) {
                        enemy->state = 4;
                    } else {
                        enemy->state = 1;
                    }
                    break;
                }
            }
        }
    }
}

typedef struct { char pad_00[0x3C]; f32 angle; } EnemyAngleWork;
// state: 0 = stands, 1 = goes to a player's way, 2 = goes to the key, 3 = goes to the player with the key, 4 = only
// turns, 5 = turns away.
typedef struct {
    u16 unk_00;
    u16 no;
    u16 state;
    char pad_06[0xA];
    f32 targetX;
    f32 targetZ;
    f32 speed;
    char pad_1C[0xC];
    u16 awayTime;
    char pad_2A[6];
    f32 awayAngle;
} EnemyWork;
typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x10]; u16 flags; char pad_52[0x16]; EnemyWork *enemy; } EnemyObjWork;
void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name);
f32 keyPaWay_EnemyTurn(EnemyAngleWork *arg0, f32 arg1);
s32 keyPaWay_EnemyHitCheck(omObjData *arg0, f32 arg1, f32 arg2, f32 *arg3);

// An enemy that gets the key ends the game.
void keyPaWay_EnemyMain(omObjData *obj) {
    f32 hitPos[2];
    EnemyObjWork *work = obj->data;
    EnemyWork *enemy = work->enemy;
    f32 moveX;
    f32 moveZ;
    f32 angle;
    u16 turns;
    u16 done;
    u16 temp;

    if (keyPaWay_GameState == 2) {
        return;
    }
    if (keyPaWay_GameState != 1) {
        return;
    }
    moveX = moveZ = 0.0f;
    angle = work->angle;
    switch (enemy->state) {
        case 0:
            break;
        case 1:
        case 2:
            if (enemy->awayTime == 0) {
                angle = keyPaWay_EnemyTurn((EnemyAngleWork *) work, atan2df(enemy->targetX - obj->trans.x, enemy->targetZ - obj->trans.z));
            } else {
                enemy->awayTime--;
            }
            moveX = sindf(angle) * enemy->speed;
            moveZ = cosdf(angle) * enemy->speed;
            break;
        case 3:
            if (enemy->awayTime == 0) {
                angle = keyPaWay_EnemyTurn((EnemyAngleWork *) work, atan2df(enemy->targetX - obj->trans.x, enemy->targetZ - obj->trans.z));
            } else {
                enemy->awayTime--;
            }
            moveX = sindf(angle) * enemy->speed;
            moveZ = cosdf(angle) * enemy->speed;
            break;
        case 4:
            keyPaWay_EnemyTurn((EnemyAngleWork *) work, atan2df(enemy->targetX - obj->trans.x, enemy->targetZ - obj->trans.z));
            break;
        case 5:
            keyPaWay_EnemyTurn((EnemyAngleWork *) work, enemy->awayAngle);
            break;
    }
    if (work->angle < 0.0f) {
        work->angle += 360.0f;
    }
    if (work->angle >= 360.0f) {
        work->angle -= 360.0f;
    }
    turns = 0;
    done = 0;
    angle = work->angle;
    do {
        switch ((u16) keyPaWay_EnemyHitCheck(obj, moveX + obj->trans.x, moveZ + obj->trans.z, hitPos)) {
            case 1:
            case 2:
                angle += 45.0f;
                if (angle >= 360.0f) {
                    angle -= 360.0f;
                }
                moveX = sindf(angle) * enemy->speed;
                moveZ = cosdf(angle) * enemy->speed;
                if (++turns == 8) {
                    angle -= 180.0f;
                    done = 1;
                    if (angle < 0.0f) {
                        angle += 360.0f;
                    }
                    moveX = moveZ = 0.0f;
                }
                enemy->state = 5;
                enemy->awayAngle = angle;
                enemy->awayTime = 300;
                break;
            case 3:
                ((EnemyObjWork *) keyPaWay_KeyObj->data)->flags |= 0x20;
                omSetObjFlagBit(keyPaWay_KeyObj, 1);
                if (enemy->no != 4) {
                    temp = keyPaWay_EnemyObj[4]->model[0];
                    keyPaWay_EnemyObj[4]->model[0] = keyPaWay_EnemyObj[enemy->no]->model[0];
                    keyPaWay_EnemyObj[enemy->no]->model[0] = temp;
                }
                done = 1;
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                Hu3DMotionAttrChange(obj->model[0], 2, 2);
                Hu3DModelHookSet(keyPaWay_KeyObj->model[0], obj->model[0], "c110_4_2-item");
                Hu3DModelAttrChange(keyPaWay_KeyObj->model[0], 0x4000, 0x4000);
                break;
            case 4:
                enemy->awayTime = 0;
                break;
            case 5:
                enemy->state = 4;
                moveX = moveZ = 0.0f;
                done = 1;
                break;
            default:
                if (angle == work->angle) {
                    done = 1;
                    break;
                }
                if (enemy->state == 5) {
                    done = 1;
                    break;
                }
                work->angle = angle;
                done = 1;
                break;
        }
    } while (done == 0);
    omSetRot(obj, 0.0f, work->angle, 0.0f);
    omSetTra(obj, moveX + obj->trans.x, obj->trans.y, moveZ + obj->trans.z);
}

// Turns by at most 10 degrees.
f32 keyPaWay_EnemyTurn(EnemyAngleWork *work, f32 goalAngle) {
    f32 angle = work->angle;
    f32 diff;

    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    if (angle != goalAngle) {
        diff = goalAngle - angle;
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff < 180.0f) {
            if (diff > 10.0f) {
                angle += 10.0f;
            } else {
                angle += diff;
            }
        } else {
            if (360.0f - diff > 10.0f) {
                angle -= 10.0f;
            } else {
                angle -= 360.0f - diff;
            }
        }
    }
    work->angle = angle;
    return angle;
}

typedef struct { char pad_00[0x24]; f32 radius; } EnemyRadiusWork;
typedef struct { char pad_00[0x48]; f32 radius; char pad_4C[0x1C]; EnemyRadiusWork *enemy; } EnemyHitWork;

// 0 = nothing, 1 = another enemy, 2 = the stand, 3 = the key, 4 = a wall.
s32 keyPaWay_EnemyHitCheck(omObjData *enemyObj, f32 x, f32 z, f32 *depth) {
    EnemyHitWork *work = enemyObj->data;
    EnemyRadiusWork *enemy = work->enemy;
    f32 radius = work->radius;
    f32 radius2;
    f32 dist;
    f32 min;
    omObjData *obj;
    s32 i;

    if (keyPaWay_KeyPlayerObj == 0) {
        obj = keyPaWay_KeyObj;
        radius2 = ((EnemyHitWork *) obj->data)->radius;
        dist = kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (enemyObj->trans.y - obj->trans.y) * (enemyObj->trans.y - obj->trans.y) + (z - obj->trans.z) * (z - obj->trans.z));
        if (dist < kmc_sqrtf((radius + radius2) * (radius + radius2))) {
            return 3;
        }
    }
    if ((keyPaWay_StandHitCheck(x, enemyObj->trans.y, z, radius) & 0xFFFF) == 1) {
        dist = kmc_sqrtf((x - 0.0f) * (x - 0.0f) + (z - -850.0f) * (z - -850.0f));
        *depth = kmc_sqrtf((radius + 115.0f) * (radius + 115.0f)) - dist;
        return 2;
    }
    if (x < -655.0f) {
        enemyObj->trans.x += -655.0f - x;
        return 4;
    }
    if (x > 655.0f) {
        enemyObj->trans.x += 655.0f - x;
        return 4;
    }
    if (z < -955.0f) {
        enemyObj->trans.z += -955.0f - z;
        return 4;
    }
    if (z > 955.0f) {
        enemyObj->trans.z += 955.0f - z;
        return 4;
    }
    radius = enemy->radius;
    for (i = 0; i < 5; i++) {
        if (keyPaWay_EnemyObj[i] != enemyObj) {
            obj = keyPaWay_EnemyObj[i];
            radius2 = ((EnemyHitWork *) obj->data)->enemy->radius;
            dist = kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (z - obj->trans.z) * (z - obj->trans.z));
            min = kmc_sqrtf((radius + radius2) * (radius + radius2));
            if (dist < min) {
                *depth = min - dist;
                return 1;
            }
        }
    }
    return 0;
}

typedef struct { s16 hitF; char pad_02[0x2E]; s16 comState; } PlayerHitExtra;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[0xC]; u16 flags; u8 kind; char pad_53[5]; s8 playerNo; char pad_59[0x55]; u16 hitTime; char pad_B0[0x34]; PlayerHitExtra *extra; } PlayerHitWork;
extern f32 MgJumpSpeed;
extern f32 MgSpeedMax;
extern f32 MgSpeedWalk;
s32 MgPlayerGrab(omObjData *, omObjData *);
void MgPlayerMotionTexSet(omObjData *);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
f32 HuAngleWrap(f32 angle);

// Called when a player touches the key or an enemy.
s32 keyPaWay_PlayerHitFunc(omObjData *obj, omObjData *hitObj) {
    PlayerHitWork *work = obj->data;
    PlayerHitExtra *extra = work->extra;
    PlayerHitWork *hitWork = hitObj->data;
    f32 dot;

    if (keyPaWay_GameState == 2) {
        return 1;
    }
    {
        if (hitWork->kind == 3 && work->hitTime == 0) {
            if (MgPlayerGrab(obj, hitObj) == 1) {
                MgPlayerMotionTexSet(obj);
                keyPaWay_KeyPlayerObj = obj;
                extra->comState = 2;
                if (keyPaWay_GameState != 0) {
                    HuAudFXPlayPlayerChecked(0x15F, work->playerNo);
                }
            }
        } else if (hitWork->kind == 7) {
            CharFXPlayPlayer(0x145, work->playerNo);
            omVibrate(work->playerNo, 2, 2, 0x14);
            extra->hitF = 1;
            extra->comState = 0;
            dot = sindf(work->angle);
            dot = MgDirDot(dot, cosdf(work->angle), obj->trans.x - hitObj->trans.x, obj->trans.z - hitObj->trans.z);
            if (work->flags & 0x20) {
                MgPlayerThrow(obj, MgSpeedWalk);
            }
            if (dot < 0.0f) {
                MgPlayerMotionSet(obj, 0x1E);
                if (work->fallSpeed == 1000.0f) {
                    work->speed = -MgSpeedMax;
                } else {
                    work->speed = -MgSpeedMax;
                    work->fallSpeed = -MgJumpSpeed * 0.8f;
                }
                work->angle = HuAngleWrap(hitWork->angle) + 180.0f;
            } else {
                MgPlayerMotionSet(obj, 0x1F);
                if (work->fallSpeed == 1000.0f) {
                    work->speed = MgSpeedMax;
                } else {
                    work->speed = MgSpeedMax;
                    work->fallSpeed = -MgJumpSpeed * 0.8f;
                }
                work->angle = hitWork->angle;
            }
        }
    }
    return 1;
}

typedef struct {
    /* 0x00 */ char pad_00[20];
    /* 0x14 */ s32 func;
    /* 0x18 */ char pad_18[40];
    /* 0x40 */ u16 *model;
    /* 0x44 */ char pad_44[12];
    /* 0x50 */ void *data;
} StandObjWork;
typedef struct {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 unk_05;
    /* 0x06 */ char pad_06[2];
    /* 0x08 */ f32 unk_08;
} StandCylWork;

// Loads the stand with the lock and makes it solid.
void keyPaWay_StandInit(s32 obj) {
    StandObjWork *work = (StandObjWork *) obj;
    u16 floorNo;
    StandCylWork *cyl;

    *work->model = LoadFormFile(0x400001, 0x20699);
    omSetTra((omObjData *) obj, 0.0f, 0.0f, -850.0f);
    floorNo = MgFloorObjNum;
    MgFloorObjNum = floorNo + 1;
    MgFloorObjs[floorNo] = obj;
    cyl = HuMemAllocTag(0x2C, 0x7918);
    work->data = cyl;
    memset(cyl, 0, 0x2C);
    cyl->unk_04 = 1;
    cyl->unk_05 = 1;
    cyl->unk_08 = 0.8f;
    MgObjBoxWallSet((omObjData *) obj, 200.0f, 200.0f, -90.0f, -180.0f, 90.0f, 90.0f);
    work->func = 0;
}

// Set, but never read.
extern s16 keyPaWay_UnusedValue2;
extern u16 keyPaWay_OpeningTime;
void keyPaWay_CameraZoomSet(f32 arg0, f32 arg1);

// Runs the opening until the game starts.
void keyPaWay_OpeningMain(omObjData *obj) {
    f32 angle;
    u16 time;

    switch ((u16) keyPaWay_OpeningState) {
    case 0:
        keyPaWay_OpeningState = 1;
        return;
    case 1:
        if (WipeStatGet() == 0) {
            keyPaWay_OpeningState = 2;
            keyPaWay_UnusedValue2 = 0x16;
            return;
        }
    default:
        return;
    case 3:
        if (keyPaWay_KeyObj->func_ptr == keyPaWay_KeyMain) {
            keyPaWay_OpeningTime = 0x16;
            keyPaWay_CameraMoveSet(0x16, 0.0f, 1100.0f, 2700.0f, 0.0f, 0.0f, -120.0f);
            keyPaWay_OpeningState = 4;
            return;
        }
        break;
    case 4:
        time = keyPaWay_OpeningTime - 1;
        keyPaWay_OpeningTime = time;
        if (!(time & 0xFFFF)) {
            keyPaWay_OpeningState = 5;
            return;
        }
        break;
    case 5:
        keyPaWay_OpeningState = 6;
        GMesCreate(0);
        return;
    case 6:
        if (GMesStatAllGet() == 0) {
            angle = atan2df(1100.0f, 2100.0f);
            keyPaWay_CameraZoomSet(angle, kmc_sqrtf(9.1624e6f));
            keyPaWay_GameState = 1;
            mgPlayStat = 1;
            omDelObj(obj);
            GMesCreate(8, (u16) keyPaWay_Timer, 0xA0, 0x20);
        }
        break;
    }
}

typedef struct {
    char pad_00[0x26];
    s16 shadowF;
    char pad_28[4];
    f32 shadowScale;
} ResultExtra;
typedef struct {
    char pad_00[0x38];
    f32 fallSpeed;
    f32 angle;
    f32 speed;
    char pad_44[0xC];
    u16 flags;
    char pad_52[0x4A];
    s16 motTime;
    char pad_9E[0x10];
    s16 hitTime;
    char pad_B0[0x34];
    ResultExtra *extra;
} ResultWork;
extern u16 keyPaWay_ResultTime;
// Set, but never read.
extern u16 keyPaWay_UnusedValue3;
extern f32 keyPaWay_ShakeY;
void keyPaWay_CameraPosGet(Vec *arg0);

// States 9 to 13 open the door, 14 and 15 are for a lost game, 0 to 3 show the result.
void keyPaWay_ResultMain(void) {
    Vec pos;
    omObjData *obj;
    ResultWork *work;
    ResultExtra *extra;
    s32 i;
    s32 j;

    switch ((u16) keyPaWay_ResultState) {
        case 9:
            Hu3DModelAttrChange(keyPaWay_KeyObj->model[1], 4, 4);
            keyPaWay_ResultTime = 20;
            keyPaWay_UnusedValue3 = 0;
            PlaySound(798);
            keyPaWay_ResultState = 10;
            break;
        case 10:
            omSetRot(keyPaWay_KeyObj, keyPaWay_KeyObj->rot.x, keyPaWay_KeyObj->rot.y, keyPaWay_KeyObj->rot.z - 4.5f);
            if (--keyPaWay_ResultTime == 0) {
                PlaySound(799);
                keyPaWay_ResultState = 11;
                keyPaWay_ResultTime = 10;
            } else if (keyPaWay_ResultTime == 5) {
                PlaySound(796);
            }
            break;
        case 11:
            if (--keyPaWay_ResultTime == 0) {
                HmfAnimFlagSet(keyPaWay_KeybarAnim, 1, 0);
                keyPaWay_ResultState = 12;
                PlaySound(801);
                keyPaWay_ResultTime = 15;
            }
            break;
        case 12:
            if (--keyPaWay_ResultTime == 0) {
                keyPaWay_ShakeY = 0.0f;
                keyPaWay_ResultState = 13;
                Hu3DModelAttrChange(keyPaWay_StageObj->model[4], 4, 0);
                keyPaWay_LightSet(1, 0.0f, 0.02f, 1.0f);
                keyPaWay_CameraPosGet(&pos);
                if (pos.z >= 2500.0f) {
                    pos.z = 2500.0f;
                }
                keyPaWay_CameraMoveSet(50, pos.x, pos.y, pos.z, 0.0f, 250.0f, -700.0f);
                HmfLightColorSet(0, 128, 128, 120);
                HmfLightColorSet(2, 255, 255, 240);
                HmfLightDirSet(2, 0.0f, 80.0f, -1000.0f);
                for (i = 0; i < 4; i++) {
                    work = keyPaWay_PlayerObj[i]->data;
                    extra = work->extra;
                    extra->shadowF = 0;
                    extra->shadowScale = 1.0f;
                    Hu3DModelAttrChange(keyPaWay_PlayerObj[i]->model[9], 4, 0);
                    if (keyPaWay_ClearPlayerObj == keyPaWay_PlayerObj[i]) {
                        Hu3DModelPosSet(keyPaWay_ClearPlayerObj->model[9], 0.0f, 3.0f, keyPaWay_StandShadowScale * 200.0f + -850.0f);
                    } else {
                        Hu3DModelPosSet(keyPaWay_PlayerObj[i]->model[9], keyPaWay_PlayerObj[i]->trans.x, 3.0f, keyPaWay_PlayerObj[i]->trans.z);
                    }
                }
                Hu3DModelAttrChange(keyPaWay_StageObj->model[5], 4, 0);
                Hu3DModelPosSet(keyPaWay_StageObj->model[5], 0.0f, 3.0f, -850.0f);
                PlaySound(792);
            }
            break;
        case 13:
            keyPaWay_DoorLeftX -= 8.0f;
            keyPaWay_DoorRightX += 8.0f;
            Hu3DModelPosSet(keyPaWay_StageObj->model[1], keyPaWay_DoorLeftX, 0.0f, 0.0f);
            Hu3DModelPosSet(keyPaWay_StageObj->model[2], keyPaWay_DoorRightX, 0.0f, 0.0f);
            omSetTra(keyPaWay_KeyObj, keyPaWay_KeyObj->trans.x + 8.0f, keyPaWay_KeyObj->trans.y, keyPaWay_KeyObj->trans.z);
            for (i = 0; i < 4; i++) {
                omVibrate(i, 2, 0, 2);
            }
            if (keyPaWay_DoorRightX >= 400.0f) {
                PlaySound(794);
                keyPaWay_ResultState = 16;
                keyPaWay_ResultTime = 10;
                MgPlayerMotionForce(keyPaWay_ClearPlayerObj, 36);
                keyPaWay_CameraMoveSet(keyPaWay_ResultTime, 0.0f, 250.0f, 500.0f, 0.0f, 250.0f, -700.0f);
            } else {
                if (keyPaWay_DoorRightX >= 300.0f) {
                    HuAudSeqFadeOut(40);
                }
                keyPaWay_UnusedValue += 0.02f;
                keyPaWay_CameraPos.y -= keyPaWay_ShakeY;
                keyPaWay_CameraAt.y -= keyPaWay_ShakeY;
                keyPaWay_ShakeY = rand8() % 7 - 3;
                keyPaWay_CameraPos.y += keyPaWay_ShakeY;
                keyPaWay_CameraAt.y += keyPaWay_ShakeY;
                keyPaWay_StandShadowScale += 0.328f;
                Hu3DModelScaleSet(keyPaWay_StageObj->model[5], 1.0f, 1.0f, keyPaWay_StandShadowScale);
                for (i = 0; i < 4; i++) {
                    work = keyPaWay_PlayerObj[i]->data;
                    extra = work->extra;
                    extra->shadowScale += 0.3f;
                    Hu3DModelScaleSet(keyPaWay_PlayerObj[i]->model[9], 1.0f, 1.0f, extra->shadowScale);
                }
            }
            break;
        case 16:
            for (i = 0; i < 4; i++) {
                work = keyPaWay_PlayerObj[i]->data;
                work->angle -= 18.0f;
                MgPlayerMain(keyPaWay_PlayerObj[i]);
            }
            if (--keyPaWay_ResultTime == 0) {
                for (i = 0; i < 4; i++) {
                    MgPlayerMotionForce(keyPaWay_PlayerObj[i], 0);
                    MgPlayerMotionUpdate(keyPaWay_PlayerObj[i]);
                }
                keyPaWay_ResultState = 17;
            }
            break;
        case 17:
            keyPaWay_ResultState = 0;
            keyPaWay_CameraPos.y = keyPaWay_CameraAt.y = 250.0f;
            break;
        case 0:
            if (keyPaWay_IslandF == 0) {
                GMesCreate(keyPaWay_ResultMesNo);
                keyPaWay_ResultState = 1;
            } else {
                GMesCreate(2);
                keyPaWay_ResultState = 18;
            }
            GMesTimerEnd();
            break;
        case 1:
            if (GMesStatAllGet() & 2) {
                if ((u16) keyPaWay_ClearF == 1) {
                    keyPaWay_ResultTime = 165;
                    PlayMusic(54);
                    for (i = 0; i < 4; i++) {
                        MgPlayerMotionForce(keyPaWay_PlayerObj[i], 13);
                    }
                } else {
                    keyPaWay_ResultTime = 150;
                    PlayMusic(52);
                    for (i = 0; i < 4; i++) {
                        MgPlayerMotionSet(keyPaWay_PlayerObj[i], 14);
                        obj = keyPaWay_PlayerObj[i];
                        work = obj->data;
                        work->speed = 0.0f;
                        if (GwPlayer[i].coins < 5) {
                            GwPlayer[i].coins_mg -= GwPlayer[i].coins;
                        } else {
                            GwPlayer[i].coins_mg -= 5;
                        }
                    }
                }
                keyPaWay_ResultState = 2;
            }
            break;
        case 2:
            if (--keyPaWay_ResultTime == 0) {
                keyPaWay_ResultState = 3;
                InitFadeOut(0, 20);
            }
            break;
        case 3:
            if (WipeStatGet() == 0) {
                keyPaWay_ExitF = 1;
            }
            break;
        case 14:
            for (i = 0; i < 4; i++) {
                obj = keyPaWay_PlayerObj[i];
                work = obj->data;
                if (work->fallSpeed != 1000.0f) {
                    break;
                }
            }
            if (i == 4) {
                for (j = 0; j < 4; j++) {
                    if (MgPlayerStateGet(keyPaWay_PlayerObj[j]) != 2) {
                        break;
                    }
                }
                if (j == 4) {
                    mgPlayStat = 2;
                    keyPaWay_ResultState = 0;
                }
            }
            break;
        case 15:
            if (keyPaWay_KeyPlayerObj != NULL) {
                obj = keyPaWay_KeyPlayerObj;
                MgPlayerGrabEnd(obj);
            } else {
                obj = keyPaWay_KeyObj;
            }
            keyPaWay_KeyPlayerObj = NULL;
            Hu3DModelAttrChange(keyPaWay_KeyObj->model[0], 4, 4);
            Hu3DModelAttrChange(keyPaWay_KeyObj->model[1], 4, 4);
            keyPaWay_FlashCreate(-3.0f, obj->trans.x, obj->trans.y, obj->trans.z);
            keyPaWay_FlashCreate(-3.0f, obj->trans.x - 100.0f + rand8() % 201, obj->trans.y - 2.0f + rand8() % 5, obj->trans.z - 2.0f + rand8() % 5);
            keyPaWay_FlashCreate(-8.0f, obj->trans.x - 100.0f + rand8() % 201, obj->trans.y - 2.0f + rand8() % 5, obj->trans.z - 2.0f + rand8() % 5);
            keyPaWay_FlashCreate(-8.0f, obj->trans.x - 100.0f + rand8() % 201, obj->trans.y - 2.0f + rand8() % 5, obj->trans.z - 2.0f + rand8() % 5);
            keyPaWay_FlashCreate(-13.0f, obj->trans.x - 100.0f + rand8() % 201, obj->trans.y - 2.0f + rand8() % 5, obj->trans.z - 2.0f + rand8() % 5);
            keyPaWay_FlashCreate(-13.0f, obj->trans.x - 100.0f + rand8() % 201, obj->trans.y - 2.0f + rand8() % 5, obj->trans.z - 2.0f + rand8() % 5);
            keyPaWay_ResultState = 14;
            for (i = 0; i < 4; i++) {
                obj = keyPaWay_PlayerObj[i];
                work = obj->data;
                work->flags |= 0x200;
                work->hitTime = 0;
                work->motTime = 0;
                work->flags &= 0xFFF8;
                omSetSca(keyPaWay_PlayerObj[i], 1.0f, 1.0f, 1.0f);
            }
            break;
        case 18:
            if (GMesWait() != 1) {
                keyPaWay_ResultState = 3;
                InitFadeOut(0, 20);
            }
            break;
    }
}

// Leaves the overlay at the end, or when the system asks for it.
void keyPaWay_ExitWatch(void) {
    if ((keyPaWay_ExitF != 0) || (omSysExitReq != 0)) {
        keyPaWay_OvlExit(0x83);
        HuAudSeqFadeOut(0x28);
    }
}

typedef struct {
    char pad_00[0xC];
    f32 dirX;
    f32 speedY;
    f32 dirZ;
    f32 moveX;
    f32 moveZ;
} ComKeyWork;
// comState: 0 = goes to the key, 1 = waits for the key, 2 = has the key, 3 to 5 = throws it to another player.
typedef struct {
    char pad_00[0x16];
    u16 comColumn;
    u16 comRow;
    char pad_1A[2];
    f32 comX;
    f32 comZ;
    char pad_24[4];
    u16 comGoF;
    char pad_2A[6];
    u16 comState;
    u16 throwWait;
    f32 throwAngle;
    f32 throwDist;
} ComExtra;
typedef struct {
    char pad_00[0x38];
    f32 fallSpeed;
    f32 angle;
    char pad_40[0x16];
    u8 padNo;
    char pad_57;
    s8 playerNo;
    char pad_59[0xF];
    ComKeyWork *key;
    char pad_6C[0x50];
    f32 throwPower;
    char pad_C0[0x24];
    ComExtra *extra;
} ComWork;
extern u16 keyPaWay_EnemyNearDist;
f32 keyPaWay_ComWayGet(omObjData *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
omObjData* keyPaWay_ComFreePlayerGet(omObjData* arg0);
omObjData* keyPaWay_ComPassPlayerGet(omObjData* arg0);

// Chooses the direction and the buttons of a computer player.
void keyPaWay_ComMain(omObjData *playerObj) {
    omObjData *found[5];
    u16 zone = rand8() % 3;
    ComWork *work = playerObj->data;
    ComExtra *extra = work->extra;
    u16 padNo = (s8) work->padNo;
    u16 level;
    u16 column;
    u16 count;
    ComKeyWork *key;
    omObjData *passObj;
    f32 speed;
    f32 near;
    f32 reach;
    f32 angle;
    f32 dist;
    f32 range;
    f32 away;
    f32 heading;

    if (keyPaWay_KeyPlayerObj == NULL) {
        extra->comState = 0;
    } else if (keyPaWay_KeyPlayerObj != playerObj) {
        extra->comState = 1;
    }
    level = GwPlayer[work->playerNo].cpu_difficulty;
    switch (level) {
        case 0:
            speed = rand8() % 11 + 35.0f;
            near = 200.0f;
            reach = 340.0f;
            break;
        case 1:
            speed = rand8() % 11 + 40.0f;
            near = 240.0f;
            reach = 310.0f;
            break;
        case 2:
            speed = rand8() % 11 + 45.0f;
            near = reach = 280.0f;
            break;
        case 3:
            speed = rand8() % 11 + 50.0f;
            near = 320.0f;
            reach = 250.0f;
            break;
    }
    switch (extra->comState) {
        case 0:
            key = ((ComWork *) keyPaWay_KeyObj->data)->key;
            range = kmc_sqrtf(key->moveX * key->moveX + key->moveZ * key->moveZ) * 6.0f;
            away = atan2df(playerObj->trans.z - keyPaWay_KeyObj->trans.z, playerObj->trans.x - keyPaWay_KeyObj->trans.x);
            heading = atan2df(key->dirZ, key->dirX);
            dist = kmc_sqrtf((keyPaWay_KeyObj->trans.x - playerObj->trans.x) * (keyPaWay_KeyObj->trans.x - playerObj->trans.x) + (keyPaWay_KeyObj->trans.z - playerObj->trans.z) * (keyPaWay_KeyObj->trans.z - playerObj->trans.z));
            if (((range / 2.0f < dist) & (dist < range)) && key->speedY < 0.0f && keyPaWay_KeyObj->trans.y > 150.0f && keyPaWay_KeyObj->trans.y < 300.0f && keyPaWay_AngleDiffGet(away, heading) < 30.0f && level >= 2) {
                ContBtnTrg[padNo] |= 0x8000;
            }
            if (dist < near) {
                angle = atan2df(keyPaWay_KeyObj->trans.x - playerObj->trans.x, keyPaWay_KeyObj->trans.z - playerObj->trans.z);
                ContStkX[padNo] = sindf(angle) * 80.0f;
                ContStkY[padNo] = -cosdf(angle) * 80.0f;

            } else {
                angle = keyPaWay_ComWayGet(playerObj, keyPaWay_KeyObj->trans.x, keyPaWay_KeyObj->trans.z, 50.0f, 250.0f);
                ContStkX[padNo] = sindf(angle) * speed;
                ContStkY[padNo] = -cosdf(angle) * speed;

            }
            break;
        case 1:
            kmc_sqrtf((keyPaWay_KeyPlayerObj->trans.x - playerObj->trans.x) * (keyPaWay_KeyPlayerObj->trans.x - playerObj->trans.x) + (keyPaWay_KeyPlayerObj->trans.z - playerObj->trans.z) * (keyPaWay_KeyPlayerObj->trans.z - playerObj->trans.z));
            if (playerObj->trans.x < -200.0f) {
                column = 0;
            } else if (playerObj->trans.x > 200.0f) {
                column = 2;
            } else {
                column = 1;
            }
            if (column == extra->comColumn) {
                if (playerObj->trans.z < 500.0f) {
                    if (playerObj->trans.z > -500.0f) {
                        zone = 1;
                    } else {
                        zone = 2;
                    }
                } else {
                    zone = 0;
                }
                extra->comColumn = column;
                extra->comX = keyPaWay_ComPosTbl[column][extra->comRow].x;
            }
            if (zone == extra->comRow) {
                if (zone == 2) {
                    if (keyPaWay_KeyPlayerObj->trans.z > 0.0f) {
                        extra->comRow = 0;
                        extra->comZ = keyPaWay_ComPosTbl[extra->comColumn][0].z;
                    } else {
                        extra->comRow = 1;
                        extra->comZ = keyPaWay_ComPosTbl[extra->comColumn][1].z;
                    }
                } else {
                    extra->comRow = zone + 1;
                    extra->comZ = keyPaWay_ComPosTbl[extra->comColumn][extra->comRow].z;
                }
            }
            angle = keyPaWay_ComWayGet(playerObj, extra->comX, extra->comZ, 45.0f, reach);
            ContStkX[padNo] = sindf(angle) * speed;
            ContStkY[padNo] = -cosdf(angle) * speed;

            break;
        case 2:
            dist = kmc_sqrtf((0.0f - playerObj->trans.x) * (0.0f - playerObj->trans.x) + (-850.0f - playerObj->trans.z) * (-850.0f - playerObj->trans.z));
            away = keyPaWay_AngleDiffGet(work->angle, atan2df(0.0f - playerObj->trans.x, -850.0f - playerObj->trans.z));
            if (((dist < 250.0f) & (away <= 10.0f)) || extra->comGoF == 1) {
                extra->comGoF = 1;
                angle = atan2df(0.0f - playerObj->trans.x, -850.0f - playerObj->trans.z);
                ContStkX[padNo] = sindf(angle) * 80.0f;
                ContStkY[padNo] = -cosdf(angle) * 80.0f;

                ContBtn[padNo] |= 0x8000;
                ContBtnTrg[padNo] |= 0x8000;
                break;
            }
            extra->comGoF = 0;
            angle = keyPaWay_ComWayGet(playerObj, 0.0f, -850.0f, 60.0f, 300.0f);
            count = keyPaWay_EnemyNearGet(playerObj->trans.x, playerObj->trans.z, reach, found);
            if ((((keyPaWay_ComTurnNum >= 17) & (count != 0)) && ((keyPaWay_EnemyNearDist < 250.0f) & (dist >= 400.0f))) || (((keyPaWay_EnemyNearDist <= 100.0f) & (count != 0)) && dist >= 400.0f)) {
                passObj = keyPaWay_ComPassPlayerGet(playerObj);
                if (keyPaWay_EnemyNearGet(passObj->trans.x, passObj->trans.z, 250.0f, found) >= 2) {
                    passObj = keyPaWay_ComFreePlayerGet(playerObj);
                }
                if (passObj == NULL) {
                    if (keyPaWay_EnemyNearGet(keyPaWay_StandObj->trans.x, keyPaWay_StandObj->trans.z, 350.0f, found) < 2) {
                        passObj = keyPaWay_StandObj;
                    }
                    if (passObj == NULL) {
                        angle = keyPaWay_ComWayGet(playerObj, 0.0f, -850.0f, 35.0f, reach);
                        ContStkX[padNo] = sindf(angle) * speed;
                        ContStkY[padNo] = -cosdf(angle) * speed;

                        break;
                    }
                }
                angle = atan2df(passObj->trans.x - playerObj->trans.x, passObj->trans.z - playerObj->trans.z);
                ContStkX[padNo] = sindf(angle) * 20.0f;
                ContStkY[padNo] = -cosdf(angle) * 20.0f;

                dist = kmc_sqrtf((passObj->trans.x - playerObj->trans.x) * (passObj->trans.x - playerObj->trans.x) + (passObj->trans.z - playerObj->trans.z) * (passObj->trans.z - playerObj->trans.z));
                if (dist >= 300.0f) {
                    if (dist < 500.0f && work->fallSpeed != 1000.0f) {
                        extra->comState = 4;
                        extra->throwAngle = angle;
                        extra->throwDist = dist;
                        work->throwPower = dist / 100.0f + 1.0f;
                        if (work->throwPower > 3.6f) {
                            work->throwPower = 3.6f;
                        }
                    } else {
                        extra->comState = 3;
                        extra->throwWait = 4;
                        extra->throwAngle = angle;
                        work->throwPower = dist / 500.0f;
                        if (work->throwPower > 3.6f) {
                            work->throwPower = 3.6f;
                        }
                        if (work->fallSpeed != 1000.0f) {
                            work->throwPower /= 2.0f;
                        }
                    }
                }
            } else {
                ContStkX[padNo] = sindf(angle) * speed;
                ContStkY[padNo] = -cosdf(angle) * speed;

            }
            break;
        case 3:
            if (work->angle != extra->throwAngle) {
                work->angle = extra->throwAngle;
            } else if (work->fallSpeed == 1000.0f) {
                extra->throwWait = 2;
                ContBtnTrg[padNo] |= 0x8000;
                ContBtn[padNo] |= 0x8000;
            } else {
                extra->comState = 5;
            }
            break;
        case 4:
            if (work->angle != extra->throwAngle) {
                work->angle = extra->throwAngle;
            } else {
                work->throwPower = extra->throwDist / 400.0f * 0.5f + 0.5f;
                ContBtnTrg[padNo] |= 0x4000;
            }
            break;
        case 5:
            if (--extra->throwWait == 0) {
                ContBtnTrg[padNo] |= 0x4000;
            }
            break;
    }
}

// Direction to the target. Turns by 10 degrees while an enemy or another player is in the way.
f32 keyPaWay_ComWayGet(omObjData *playerObj, f32 targetX, f32 targetZ, f32 angleRange, f32 distRange) {
    f32 distances[8];
    f32 angles[8];
    f32 angle;
    f32 x;
    f32 z;
    omObjData *obj;
    ObjWork *work;
    s32 i;
    u16 count;

    angle = atan2df(targetX - playerObj->trans.x, targetZ - playerObj->trans.z);
    for (i = 0; i < 5; i++) {
        ObjWork *work;

        obj = keyPaWay_EnemyObj[i];
        work = obj->data;

        x = sindf(work->angle) * work->speed * 4.0f + obj->trans.x;
        z = cosdf(work->angle) * work->speed * 4.0f + obj->trans.z;
        distances[i] = kmc_sqrtf((x - playerObj->trans.x) * (x - playerObj->trans.x) + (z - playerObj->trans.z) * (z - playerObj->trans.z));
        angles[i] = atan2df(x - playerObj->trans.x, z - playerObj->trans.z);
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (keyPaWay_PlayerObj[i] != playerObj) {
            obj = keyPaWay_PlayerObj[i];
            x = obj->trans.x;
            z = obj->trans.z;
            distances[5 + count] = kmc_sqrtf((x - playerObj->trans.x) * (x - playerObj->trans.x) + (z - playerObj->trans.z) * (z - playerObj->trans.z));
            angles[5 + count] = atan2df(x - playerObj->trans.x, z - playerObj->trans.z);
            count++;
        }
    }
    keyPaWay_ComNoWayF = 0;
    keyPaWay_ComTurnNum = 0;
    work = playerObj->data;
    count = 0;
    while (1) {
        for (i = 0; i < 8; i++) {
            if (keyPaWay_AngleDiffGet(angles[i], angle) <= angleRange && distances[i] <= distRange) {
                break;
            }
        }
        if (i == 8) {
            x = sindf(angle) * work->speed + playerObj->trans.x;
            z = cosdf(angle) * work->speed + playerObj->trans.z;
            if (work->radius + -700.0f <= x && x <= 700.0f - work->radius && work->radius + -1000.0f <= z && z <= 1000.0f - work->radius) {
                break;
            }
        }
        keyPaWay_ComTurnNum++;
        if (++count == 36) {
            keyPaWay_ComNoWayF = 1;
            break;
        }
        angle += 10.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
    }
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return angle;
}

// Finds the enemies within the distance and returns their number.
u16 keyPaWay_EnemyNearGet(f32 x, f32 z, f32 dist, omObjData **found) {
    u16 count = 0;
    f32 nearest = 10000.0f;
    omObjData *obj;
    f32 enemyDist;
    s32 i;

    for (i = 0; i < 5; i++) {
        obj = keyPaWay_EnemyObj[i];
        enemyDist = kmc_sqrtf((obj->trans.x - x) * (obj->trans.x - x) + (obj->trans.z - z) * (obj->trans.z - z));
        if (enemyDist < nearest) {
            nearest = enemyDist;
        }
        if (enemyDist <= dist) {
            found[count++] = obj;
        }
    }
    keyPaWay_EnemyNearDist = nearest;
    return count;
}

// Player with the fewest enemies around.
omObjData* keyPaWay_ComFreePlayerGet(omObjData* obj) {
    omObjData* sp10[6]; //likely some unknown struct
    omObjData* playerObj;
    u16 num;
    s32 i;
    omObjData* skipObj = obj;
    u16 minNum = 15;
    omObjData* found = NULL;
    unkGlobalStruct_00* work;

    for (i = 0; i < 4; i++) {
        playerObj = keyPaWay_PlayerObj[i];
        if (playerObj == skipObj) {
            continue;
        } else {
            work = playerObj->data;
            num = keyPaWay_EnemyNearGet(playerObj->trans.x, playerObj->trans.z, 700.0f, sp10);
            if ((num < minNum) && (work->unkAE == 0)) {
                minNum = num;
                found = playerObj;
            }
        }
    }
    return found;
}

// Player for a pass. See the comment before the return.
omObjData* keyPaWay_ComPassPlayerGet(omObjData* obj) {
    omObjData* playerObj;
    f32 dx;
    f32 dist;
    f32 dz;
    f32 minDist = 100000.0f;
    s32 i;

    for (i = 0; i < 4; i++) {
        playerObj = keyPaWay_PlayerObj[i];
        if (playerObj != obj) {
            dx = 0.0f - playerObj->trans.x;
            dx *= dx;
            dz = -850.0f - playerObj->trans.z;
            dist = kmc_sqrtf((dx) + SQ(dz));
            if (dist < minDist) {
                minDist = dist;
            }
        }        
    }
    // Looks for the player nearest to the stand, but always returns the last player.
    return playerObj;
}

// 1 when the ball around the position touches the stand.
s32 keyPaWay_StandHitCheck(f32 x, f32 y, f32 z, f32 radius) {
    f32 range;
    f32 dist;
    f32 dx;
    f32 standX = 0.0f;
    f32 standHeight = 200.0f;
    f32 dz = -850.0f;
    f32 standRadius = 115.0f;
    
    dx = standX - x;
    dx *= dx;
    dz = dz - z;
    dist = kmc_sqrtf(dx + SQ(dz));
    range = radius + standRadius;
    
    if ((dist <= kmc_sqrtf(range * range)) && (y <= standHeight)) {
        return 1;
    } else {
        return 0;
    }
}

f32 keyPaWay_AngleDiffGet(f32 a, f32 b) {
    f32 diff = fabsf(a - b);

    if (diff > 180.0f) {
        diff = 360.0f - diff;
    }

    return diff;
}
