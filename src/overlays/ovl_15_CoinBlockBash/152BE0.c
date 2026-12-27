// Coin Block Bash: the players jump against nine blocks until they break, or hit them with the hammer. The coin or coin
// bag from a block is for the player who takes it.

#include "common.h"

typedef struct { u8 unk_00; u8 coinNum; } CoinValue;
typedef struct {
    s16 count;
    s16 animNo;
    s16 bank;
    s16 scale;
    s16 alpha;
    s16 time;
    u16 flags;
    s16 unk_0E;
} EffectKind;
typedef struct {
    s16 time;
    char pad_02;
    u8 motNo;
} SwingMot;
typedef struct {
    u8 start;
    u8 end;
} SwingHitTime;

CoinValue coinBlockBash_CoinValueTbl[] = { { 0, 1 }, { 1, 5 } };

// With a negative count, new effects replace old ones.
EffectKind coinBlockBash_EffectKindTbl[] = {
    { -8, 0, 0, 200, 100, 8, 1, 0 },
    { 1, 1, 0, 100, 100, 11, 1, 0 },
    { 5, 0, 0, 100, 100, 8, 1, 0 },
    { 2, 2, 0, 100, 100, 999, 2, 0 },
    { 1, 3, 0, 100, 100, 30, 3, 0 },
    { 3, 1, 0, 80, 100, 11, 1, 0 },
    { -3, 0, 0, 80, 100, 60, 1, 0 },
    { 1, 0, 0, 100, 100, 1, 1, 0 }
};

// Points of the hammer that touch the floor.
Vec coinBlockBash_HammerPoint[] = {
    { 0.0f, 90.0f, 0.0f },
    { 0.0f, -90.0f, 0.0f },
    { 0.0f, 0.0f, -70.0f }
};

f32 coinBlockBash_HammerPointHeight[] = { 50.0f, 50.0f, 30.0f };
SwingMot coinBlockBash_SwingMotTbl[] = { { 32, 0, 19 }, { 24, 0, 20 } };

// For each character and swing: the frames in which the hammer hits.
SwingHitTime coinBlockBash_HammerTimes[] = {
    { 15, 21 },
    { 9, 13 },
    { 15, 20 },
    { 9, 16 },
    { 13, 20 },
    { 10, 15 },
    { 12, 18 },
    { 10, 16 },
    { 13, 19 },
    { 8, 13 },
    { 13, 19 },
    { 8, 13 }
};

void coinBlockBash_BlockCoinInit(void);
void coinBlockBash_CameraInit(void);
void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name);
void Hu3DMotionOverlayClear(s16 modelId);
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr);

// state: 0 = start, 1 = game, 2 = end, 3 = result.
typedef struct { s16 state; s16 unk_02; s16 time; s16 timer; } GameWork;
extern GameWork coinBlockBash_GameData;

// Played for Minigame Island.
extern s16 coinBlockBash_IslandF;
void coinBlockBash_PlayerCreate(void);
void coinBlockBash_StageCreate(void);
void coinBlockBash_EffectInit(void);

extern s16 MgObjNum;
// Player who has the hammer at the start.
extern s16 coinBlockBash_HammerStartNo;
extern omObjData *MgFloorObjs[];
void coinBlockBash_GameInit(omObjData *arg0);
// Starts the overlay: sets up the systems and creates the objects.
void coinBlockBash_OvlEntry(void) {
    coinBlockBash_IslandF = _CheckFlag(FLAG_ISLAND) != 0;
    Hu3DAnimInit(0x32);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    coinBlockBash_CameraInit();
    coinBlockBash_GameData.state = 0;
    coinBlockBash_GameData.time = 0;
    coinBlockBash_GameData.unk_02 = 0;
    coinBlockBash_GameData.timer = 1800;
    coinBlockBash_HammerStartNo = -1;
    coinBlockBash_PlayerCreate();
    coinBlockBash_StageCreate();
    coinBlockBash_EffectInit();
    coinBlockBash_BlockCoinInit();
    MgFloorObjs[MgFloorObjNum++] = omAddObj(0x14, 0, 0, -1, coinBlockBash_GameInit);
}

// A computer player already goes to this block.
extern u8 coinBlockBash_BlockTargetF[];
void coinBlockBash_GameMain(omObjData *arg0);
void coinBlockBash_HammerInit(void);

// Gives out the hammer and loads the letters of the messages.
void coinBlockBash_GameInit(omObjData *obj) {
    s32 i;

    coinBlockBash_HammerInit();
    i = 0;
    do {
        coinBlockBash_BlockTargetF[i] = 0;
        i += 1;
    } while (i < 9);
    obj->func_ptr = coinBlockBash_GameMain;
    omSetStatBit(obj, 0xA0);
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "ＳＴＡＲＴ"
    GMesPreload("\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58", 0); // "０１２３４５６７８９"
}

// flags: 4 = on the floor, 8 = turns to moveAngle, 0x10 = hurt, 0x20 = flies from a hit with the hammer, 0x40 = can hit
// a block.
typedef struct { u8 flags; char pad_01[2]; s8 state; f32 radius; Vec pos; char pad_14[0x18]; f32 moveAngle; char pad_30[8]; f32 gravity; char pad_3C[4]; s16 stampNo; s16 motTime; s16 safeTime; char pad_46[0xA]; s16 stateTime; char pad_52[4]; s16 unk_56; char pad_58[0xA]; s16 coinF; char pad_64[0x14]; omObjData *obj; f32 padAngle; char pad_80[0x30]; } PlayerWork;
extern PlayerWork coinBlockBash_PlayerData[];

void coinBlockBash_EffectMain(void);
void coinBlockBash_HammerMain(void);
void coinBlockBash_HammerBlockHitCheck(void);
void coinBlockBash_HammerHitCheck(void);
void coinBlockBash_CoinGetCheck(void);
void coinBlockBash_BlockCoinMain(void);
s16 coinBlockBash_BlockNumGet(void);
s16 coinBlockBash_CoinNumGet(void);
void coinBlockBash_BlockEndStart(void);
void coinBlockBash_CameraMain(void);
void coinBlockBash_KillAll(void);
void coinBlockBash_ExitWait(void);
void coinBlockBash_PlayerBlinkMain(void);

extern u8 omAllPauseF;
extern f32 coinBlockBash_CameraRate;
extern s32 coinBlockBash_PlayerNum;
// Runs the phases of the minigame.
void coinBlockBash_GameMain(omObjData *obj) {
    s32 i;
    s32 mask;

    if (omPauseChk() + omAllPauseF != 0) {
        coinBlockBash_PlayerBlinkMain();
        return;
    }
    switch (coinBlockBash_GameData.state) {
        case 0:
            if (coinBlockBash_GameData.time == 2) {
                SetFadeInTypeAndTime(0, 16);
            } else if (coinBlockBash_GameData.time == 86) {
                GMesCreate(0);
            } else if (coinBlockBash_GameData.time == 40) {
                PlayMusic(27);
            } else if (coinBlockBash_GameData.time == 142) {
                GMesCreate(8, (s16) (coinBlockBash_GameData.timer / 30), 160, 32);
                coinBlockBash_GameData.state = 1;
                coinBlockBash_GameData.time = -1;
            }
            if (coinBlockBash_GameData.time >= 61) {
                coinBlockBash_CameraRate += 0.03;
                if (coinBlockBash_CameraRate > 1.0) {
                    coinBlockBash_CameraRate = 1.0f;
                }
            }
            coinBlockBash_CameraMain();
            break;
        case 1:
            coinBlockBash_GameData.timer--;
            if ((coinBlockBash_BlockNumGet() == 0 && coinBlockBash_CoinNumGet() == 0) || coinBlockBash_GameData.timer <= 0) {
                coinBlockBash_GameData.state = 2;
                coinBlockBash_GameData.time = -1;
                GMesCreate(coinBlockBash_GameData.timer != 0 ? 2 : 16);
                HuAudSeqFadeOut(90);
                GMesTimerEnd();
            }
            GMesTimerValueSet((coinBlockBash_GameData.timer + 29) / 30);
            coinBlockBash_HammerBlockHitCheck();
            coinBlockBash_HammerHitCheck();
            coinBlockBash_CoinGetCheck();
            break;
        case 2:
            if (GMesStatAllGet() == 2) {
                coinBlockBash_GameData.time = 500;
            }
            if (coinBlockBash_GameData.time >= 500) {
                mask = 0;
                for (i = 0; i < coinBlockBash_PlayerNum; i++) {
                    if ((u8) coinBlockBash_PlayerData[i].state != 15) {
                        break;
                    }
                    mask |= coinBlockBash_PlayerData[i].coinF;
                }
                if (i >= coinBlockBash_PlayerNum) {
                    if (coinBlockBash_IslandF == 0) {
                        if (mask == 0) {
                            PlayMusic(52);
                        } else {
                            PlayMusic(coinBlockBash_GameData.timer != 0 ? 54 : 60);
                        }
                    }
                    coinBlockBash_GameData.state = 3;
                    coinBlockBash_GameData.time = -1;
                    coinBlockBash_BlockEndStart();
                }
            }
            break;
        case 3:
            if (coinBlockBash_IslandF != 0) {
                mask = GMesWait() != 0 ? 60 : 0;
            } else {
                mask = coinBlockBash_GameData.timer != 0 ? 105 : 120;
            }
            if (coinBlockBash_GameData.time >= mask) {
                if (coinBlockBash_IslandF == 0) {
                    HuAudSeqFadeOut(40);
                }
                if (coinBlockBash_IslandF != 0) {
                    HuAudFXAllFadeOut(40);
                }
                InitFadeOut(0, 20);
                obj->func_ptr = coinBlockBash_ExitWait;
                return;
            }
            break;
    }
    if (++coinBlockBash_GameData.time >= 0x7800) {
        coinBlockBash_GameData.time -= 0x800;
    }
    coinBlockBash_BlockCoinMain();
    coinBlockBash_EffectMain();
    coinBlockBash_PlayerBlinkMain();
    coinBlockBash_HammerMain();
    if (omSysExitReq == 1) {
        coinBlockBash_KillAll();
        omOvlReturnEx(1);
    }
}

// Leaves the overlay when the fade is over.
void coinBlockBash_ExitWait(void) {
    if (WipeStatGet() == 0) {
        coinBlockBash_KillAll();
        omOvlReturnEx(1);
    }
}

void coinBlockBash_PlayerPathKill(void);
void coinBlockBash_BlockCoinKill(void);

void coinBlockBash_KillAll(void) {
    coinBlockBash_PlayerPathKill();
    HuAudSeqStop();
    coinBlockBash_BlockCoinKill();
}

s16 coinBlockBash_AnimLoad(s32 file) {
    s16 animNo;
    void *data;

    data = DataRead(file);
    animNo = SprAnimRead(data);
    DataClose(data);
    return animNo;
}

extern Vec coinBlockBash_CameraAtStart;
extern Vec coinBlockBash_CameraAtEnd;
extern Vec coinBlockBash_CameraRotStart;
extern Vec coinBlockBash_CameraRotEnd;
extern f32 coinBlockBash_CameraZoomStart;
extern f32 coinBlockBash_CameraZoomEnd;
// Sets up the camera.
void coinBlockBash_CameraInit(void) {
    u16 cameraNo;

    omCameraInit(1);
    cameraNo = omCameraViewAdd() & 0xFF;
    ScissorSet(cameraNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 4500.0f);
    Center.x = -65.0f;
    Center.y = -100.0f;
    Center.z = -75.0f;
    CRot.x = -42.0f;
    CRot.y = 29.0f;
    CRot.z = 0.0f;
    CZoom = 3650.0f;
    coinBlockBash_CameraAtStart.x = coinBlockBash_CameraAtEnd.x = Center.x;
    coinBlockBash_CameraAtStart.y = coinBlockBash_CameraAtEnd.y = Center.y;
    coinBlockBash_CameraAtStart.z = coinBlockBash_CameraAtEnd.z = Center.z;
    coinBlockBash_CameraRotStart.x = coinBlockBash_CameraRotEnd.x = CRot.x;
    coinBlockBash_CameraRotStart.y = coinBlockBash_CameraRotEnd.y = CRot.y;
    coinBlockBash_CameraRotStart.z = coinBlockBash_CameraRotEnd.z = CRot.z;
    coinBlockBash_CameraZoomStart = coinBlockBash_CameraZoomEnd = CZoom;
    coinBlockBash_CameraRate = 0.0f;
    HmfLightColorSet(0, 100, 100, 100);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightDirSet(1, 200.0f, 200.0f, 500.0f);
}

// Moves the camera away from the player with the hammer to the full view.
void coinBlockBash_CameraMain(void) {
    f32 rest;
    f32 near;

    Center.x = (coinBlockBash_CameraAtEnd.x - coinBlockBash_CameraAtStart.x) * coinBlockBash_CameraRate + coinBlockBash_CameraAtStart.x;
    Center.y = (coinBlockBash_CameraAtEnd.y - coinBlockBash_CameraAtStart.y) * coinBlockBash_CameraRate + coinBlockBash_CameraAtStart.y;
    Center.z = (coinBlockBash_CameraAtEnd.z - coinBlockBash_CameraAtStart.z) * coinBlockBash_CameraRate + coinBlockBash_CameraAtStart.z;
    CRot.x = (coinBlockBash_CameraRotEnd.x - coinBlockBash_CameraRotStart.x) * coinBlockBash_CameraRate + coinBlockBash_CameraRotStart.x;
    CRot.y = (coinBlockBash_CameraRotEnd.y - coinBlockBash_CameraRotStart.y) * coinBlockBash_CameraRate + coinBlockBash_CameraRotStart.y;
    CRot.z = (coinBlockBash_CameraRotEnd.z - coinBlockBash_CameraRotStart.z) * coinBlockBash_CameraRate + coinBlockBash_CameraRotStart.z;
    CZoom = (coinBlockBash_CameraZoomEnd - coinBlockBash_CameraZoomStart) * coinBlockBash_CameraRate + coinBlockBash_CameraZoomStart;
    rest = 2.0 - coinBlockBash_CameraRate;
    near = CZoom - rest * 10.0 * 100.0;
    if (near < 80.0) {
        near = 80.0f;
    }
    Hu3DCamSetPerspective(0, 20.0f, near, CZoom + rest * 8.0 * 100.0);
}

typedef struct { f32 values[4]; } AngleTbl;

// The game starts with a view of the player who has the hammer.
void coinBlockBash_CameraStartSet(omObjData *playerObj) {
    AngleTbl angles = { { 29.0f, 0.0f, 90.0f, 29.0f } };
    s32 index = playerObj->trans.x > 0.0;

    if (playerObj->trans.z > 0.0) {
        index |= 2;
    }
    coinBlockBash_CameraAtStart.x = playerObj->trans.x;
    coinBlockBash_CameraAtStart.y = playerObj->trans.y + 100.0;
    coinBlockBash_CameraAtStart.z = playerObj->trans.z;
    coinBlockBash_CameraRotStart.x = -5.0f;
    coinBlockBash_CameraRotStart.y = angles.values[index];
    coinBlockBash_CameraZoomStart = 800.0f;
    coinBlockBash_CameraRate = 0.0f;
}

void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);

int abs(int);

// Pushes a player away from the others. Returns -1 when he jumps on another one.
s16 coinBlockBash_PlayerPush(s32 playerNo, Vec *pos, f32 moveX, f32 moveY, f32 moveZ) {
    s16 result = 0;
    f32 radius = 50.0f;
    f32 height = 50.0f;
    s16 i;

    for (i = 0; i < coinBlockBash_PlayerNum; i++) {
        if (i != playerNo && i != coinBlockBash_PlayerData[playerNo].stampNo) {
            PlayerWork *other = &coinBlockBash_PlayerData[i];
            omObjData *obj;
            f32 dx;
            f32 dy;
            f32 dz;
            f32 size;
            f32 dist;
            f32 x;
            f32 z;

            if (other->flags & 0x20) {
                continue;
            }
            obj = other->obj;
            dx = obj->trans.x - pos->x;
            dy = obj->trans.y - pos->y;
            dz = obj->trans.z - pos->z;
            size = height;
            if (abs((s32) dy) > 100.0) {
                continue;
            }
            dist = sqrtf(dx * dx + dz * dz);
            if (dist < radius + size) {
                if (moveY < 0.0 && dy < 0.0 && dy + moveY <= -100.0 && other->safeTime == 0) {
                    pos->y = height + height + obj->trans.y;
                    other->stampNo = playerNo;
                    if (other->safeTime == 0) {
                        Vec rot;

                        other->state = 8;
                        other->motTime = 30;
                        other->stateTime = 0;
                        rot.x = -90.0f;
                        rot.y = rot.z = 0.0f;
                        MgPlayerEffectPlay(obj, 5, pos->x, pos->y, pos->z, rot.x, rot.y);
                    }
                    result = -1;
                } else {
                    if (dist == 0.0) {
                        dx = pos->x - -25.0;
                        dz = pos->z - -14.999999999999972;
                        if (dx == 0.0 && dz == 0.0) {
                            f32 angle = (((rand8() & 0xFF) << 8) | (rand8() & 0xFF)) * 360 / 65536;

                            dx = sindf(angle);
                            dz = cosdf(angle);
                        } else if (dx == 0.0) {
                            dz /= abs((s32) dz);
                        } else if (dz == 0.0) {
                            dx /= abs((s32) dx);
                        } else {
                            dist = sqrtf(dx * dx + dz * dz);
                            dx /= dist;
                            dz /= dist;
                        }
                        dy = 100.0f;
                    } else {
                        dx /= dist;
                        dz /= dist;
                        dy = radius + size - dist;
                    }
                    x = pos->x - dx * dy;
                    z = pos->z - dz * dy;
                    pos->x = x;
                    pos->z = z;
                    result = 1;
                }
            }
        }
    }
    coinBlockBash_PlayerData[playerNo].stampNo = -1;
    return result;
}

typedef struct {
    s32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    char pad_14[24];
    f32 unk_2C;
    char pad_30[8];
    f32 unk_38;
    char pad_3C[4];
    s16 unk_40;
    s16 unk_42;
    s16 unk_44;
    char pad_46[10];
    s16 unk_50;
    char pad_52[4];
    s16 unk_56;
    s16 unk_58;
    char pad_5A[8];
    u16 unk_62;
    char pad_64[2];
    s16 unk_66;
    char pad_68[8];
    s32 unk_70;
    s32 unk_74;
    s32 unk_78;
    f32 unk_7C;
    char pad_80[48];
} PlayerWork2;

typedef struct PlayerPathWork {
    char unk_00[0x6A];
    s16 pathNum[2];
    f32 (*path[2])[4][4];
} PlayerPathWork;
PlayerPathWork *coinBlockBash_PlayerWorkGet(omObjData *obj) {
    return (PlayerPathWork *) &coinBlockBash_PlayerData[obj->work[0]];
}

s32 coinBlockBash_ObjDataGet(omObjData *obj) {
    return (s32) obj->data;
}

typedef struct {
    /* 0x00 */ char pad_00[86];
    /* 0x56 */ s8 padNo;
} PlayerPadWork;

s16 coinBlockBash_PadNoGet(omObjData *obj) {
    return ((PlayerPadWork *) obj->data)->padNo;
}

typedef struct BakedPath {
    s16 length;
    char unk_02[6];
    f32 (*mtx)[4][4];
} BakedPath;
BakedPath *Hu3DMotionObjBake(s16 model, s32 arg1, char *name);
void Hu3DMotionCopy(s16 model, s16 motion);
void Hu3DMotionBakeKill(BakedPath *path);

// Reads the path of the hammer during a motion.
void coinBlockBash_HammerPathRead(omObjData *obj, s16 motion, char *name) {
    PlayerPathWork *player;
    BakedPath *path;
    f32 (*src)[4][4];
    f32 (*dst)[4][4];
    s32 i;
    s32 j;

    Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
    path = Hu3DMotionObjBake(obj->model[0], 2, name);
    player = coinBlockBash_PlayerWorkGet(obj);
    for (i = 0; i < 2; i++) {
        if (player->pathNum[i] == 0) {
            break;
        }
    }
    if (i < 2) {
        player->pathNum[i] = path->length;
        player->path[i] = dst = HuMemAllocTag(player->pathNum[i] * sizeof(f32[4][4]), 31000);
        src = path->mtx;
        for (j = 0; j < player->pathNum[i]; j++) {
            Hu3DMtxCopy(*dst++, *src++);
        }
    }
    Hu3DMotionBakeKill(path);
}

typedef struct { char pad_00[0x48]; s16 slot; s16 mot0; s16 mot1; char pad_4E[0x10]; s16 motNo; } PlayerMotWork;
u16 MgPlayerMotionGet(omObjData *obj);
s32 MgPlayerMotionCheck(omObjData *obj, u16 motion);

// Changes the motion of a player.
void coinBlockBash_PlayerMotSet(omObjData *obj, u8 motNo) {
    s16 state = MgPlayerMotionGet(obj);
    PlayerMotWork *player = (PlayerMotWork *) coinBlockBash_PlayerWorkGet(obj);
    u8 modelNo;

    if (player->mot0 != state && player->mot1 != state) {
        if (player->slot != 0) {
            player->mot1 = state;
        } else {
            player->mot0 = state;
        }
        player->slot = 1 - player->slot;
    }
    if (obj->motion[motNo] >= 0) {
        modelNo = obj->model[0];
        if (MgPlayerMotionCheck(obj, motNo) != 0) {
            HmfModelData[modelNo].motionAttr |= 2;
        } else {
            HmfModelData[modelNo].motionAttr &= ~2;
        }
        MgPlayerMotionSet(obj, motNo);
        player->motNo = motNo;
    }
}

// Does nothing.
void coinBlockBash_Dummy(omObjData *obj, s32 winMot, s32 loseMot) {
    // Never used. Only the size of the stack frame in the ROM asks for it.
    s32 unused[4];
}

extern s16 coinBlockBash_EffectAnim[];
extern char coinBlockBash_EffectData[];
extern s16 coinBlockBash_EffectSpr;
extern s16 coinBlockBash_EffectAnimNum;
// Set, but never read.
extern s16 coinBlockBash_UnusedValue;

// Creates the 40 sprites of the effects.
void coinBlockBash_EffectInit(void) {
    s32 i;

    coinBlockBash_EffectAnimNum = 0;
    coinBlockBash_EffectAnim[coinBlockBash_EffectAnimNum++] = coinBlockBash_AnimLoad(0x270004);
    coinBlockBash_EffectAnim[coinBlockBash_EffectAnimNum++] = coinBlockBash_AnimLoad(0x390019);
    coinBlockBash_EffectAnimNum++;
    coinBlockBash_EffectSpr = SprCreate(0x28, 0);
    for (i = 0; i < 0x28; i++) {
        SprAnimSet(coinBlockBash_EffectSpr, i, coinBlockBash_EffectAnim[0], 0);
        SprScaleSet(coinBlockBash_EffectSpr, i, 1.0f, 1.0f);
        HuSprAlphaSet(coinBlockBash_EffectSpr, i, 0x100);
        SprAttrSet(coinBlockBash_EffectSpr, i, 0x9008);
        HuSprAnmModeSet(coinBlockBash_EffectSpr, i, 0);
    }
    memset(coinBlockBash_EffectData, 0, 0x960);
    coinBlockBash_UnusedValue = -1;
}

typedef struct {
    u16 flags;
    s16 kind;
    s16 animNo;
    s16 bank;
    Vec pos;
    Vec speed;
    f32 rot;
    f32 scale;
    f32 alpha;
    s16 no;
    s16 param;
    s16 playerNo;
    s16 seNo;
    s16 unk_34;
    s16 time;
    s16 centerX;
    s16 centerZ;
} EffectWork;
void coinBlockBash_ScreenPosGet(s16 camNo, Vec *pos, f32 *screenPos);

// Moves all effects and shows them at their place on the screen.
void coinBlockBash_EffectMain(void) {
    Vec pos;
    f32 screen[3];
    EffectWork *effect;
    s32 i;
    s32 time;
    f64 angle;
    f64 fullTurn;
    s32 digit;

    for (effect = (EffectWork *) coinBlockBash_EffectData, i = 0; i < 40; i++, effect++) {
        if (effect->flags & 0x80) {
            switch (effect->kind) {
                case 0:
                    effect->scale -= 0.2;
                    break;
                case 2:
                    effect->scale -= effect->param != 0 ? 0.2 : 0.1;
                    break;
                case 1:
                    effect->scale += 0.01;
                case 5:
                    effect->bank++;
                    break;
                case 3:
                    effect->flags |= 1;
                    time = (s16) (coinBlockBash_GameData.timer / 30);
                    if (effect->no != 0) {
                        digit = time / 10;
                    } else {
                        digit = time % 10;
                    }
                    effect->bank = digit;
                    if (coinBlockBash_GameData.state == 1) {
                        effect->time = 60;
                    }
                    break;
                case 6:
                    effect->param += 12.0;
                    angle = effect->param;
                    fullTurn = 360.0;
                    if (angle >= fullTurn) {
                        effect->param = angle - fullTurn;
                    }
                    effect->pos.x = effect->centerX + sindf(effect->param) * 0.5 * 100.0;
                    effect->pos.z = effect->centerZ + cosdf(effect->param) * 0.5 * 100.0;
                    effect->speed.y = sindf((effect->param * 2) % 360) * 0.03 * 100.0;
                    break;
            }
            effect->pos.x += effect->speed.x;
            effect->pos.y += effect->speed.y;
            effect->pos.z += effect->speed.z;
            if (effect->time == 0) {
                if (effect->seNo >= 0) {
                    HuAudFXStop(effect->seNo);
                }
                effect->seNo = -1;
                effect->flags = 0;
            }
            effect->time--;
        }
    }
    for (effect = (EffectWork *) coinBlockBash_EffectData, i = 0; i < 40; i++, effect++) {
        if (effect->flags & 1) {
            SprAttrReset(coinBlockBash_EffectSpr, i, 0x8000);
            if (effect->flags & 2) {
                SprPosSet(coinBlockBash_EffectSpr, i, effect->pos.x, effect->pos.y);
                SprScaleSet(coinBlockBash_EffectSpr, i, effect->scale, effect->scale);
            } else {
                pos.x = effect->pos.x;
                pos.y = effect->pos.y;
                pos.z = effect->pos.z;
                coinBlockBash_ScreenPosGet(0, &pos, screen);
                SprPosSet(coinBlockBash_EffectSpr, i, screen[0] + 160.0f, screen[1] + 120.0f);
                SprScaleSet(coinBlockBash_EffectSpr, i, screen[2] * effect->scale, screen[2] * effect->scale);
            }
            HuSprAlphaSet(coinBlockBash_EffectSpr, i, effect->alpha * 256.0f);
            SprRotSet(coinBlockBash_EffectSpr, i, effect->rot * 360.0f);
            SprBankSet(coinBlockBash_EffectSpr, i, effect->bank);
        } else {
            SprAttrSet(coinBlockBash_EffectSpr, i, 0x8000);
        }
    }
}

f32 coinBlockBash_FloorHeightGet(Vec *);

// A player who can't be hit blinks.
void coinBlockBash_PlayerBlinkMain(void) {
    Vec pos;
    PlayerWork *player;
    omObjData *obj;
    s32 i;

    for (i = 0; i < coinBlockBash_PlayerNum; i++) {
        player = &coinBlockBash_PlayerData[i];
        obj = player->obj;
        if ((omPauseChk() & 0xFFFF) + omAllPauseF == 0) {
            if (((u16) player->safeTime & 1) && !(player->flags & 0x10) && coinBlockBash_GameData.state == 1) {
                Hu3DModelPosSet(obj->model[0], 1500.0f, 500.0f, 1500.0f);
                Hu3DModelPosSet(obj->model[1], 1500.0f, 500.0f, 1500.0f);
            }
            player->pos.x = obj->trans.x;
            player->pos.y = obj->trans.y;
            player->pos.z = obj->trans.z;
        } else {
            pos.x = obj->trans.x;
            pos.z = obj->trans.z;
            pos.y = coinBlockBash_FloorHeightGet(&pos);
            Hu3DModelPosSet(obj->model[1], obj->trans.x, pos.y, obj->trans.z);
        }
    }
}

typedef struct { s32 x; s32 y; s32 z; } Vec3i;
void coinBlockBash_EffectCreate(void *arg0, s16 arg1, Vec *arg2, Vec *arg3, s16 arg4);

void coinBlockBash_EffectCreatePos(s16 kind, f32 x, f32 y, f32 z, s16 param) {
    Vec pos;
    Vec rot;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    rot.x = rot.y = rot.z = 0.0f;
    coinBlockBash_EffectCreate(NULL, kind, &pos, &rot, param);
}

void coinBlockBash_MtxVecMul(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out);

// Each player has 8 effects, and 8 more are for all.
void coinBlockBash_EffectCreate(void *obj, s16 kind, Vec *pos, Vec *rot, s16 param) {
    f32 speed[3];
    f32 mtx[4][4];
    s16 sprNo[16];
    EffectWork *effects[16];
    EffectWork *effect;
    s16 count = 0;
    s32 remaining;
    s32 replace;
    s32 base;
    s32 slot;
    s32 i;
    f32 angle;

    replace = coinBlockBash_EffectKindTbl[kind].count < 0;
    remaining = abs(coinBlockBash_EffectKindTbl[kind].count);
    if (obj != NULL) {
        base = ((omObjData *) obj)->work[0] * 8;
    } else {
        base = 32;
    }
    effect = &((EffectWork *) coinBlockBash_EffectData)[base];
    for (i = 0; i < 8; i++, effect++) {
        if (replace || (s16) effect->flags == 0) {
            effect->flags = coinBlockBash_EffectKindTbl[kind].flags | 0x80;
            effect->kind = kind;
            effect->animNo = coinBlockBash_EffectKindTbl[kind].animNo;
            effect->bank = coinBlockBash_EffectKindTbl[kind].bank;
            effect->scale = coinBlockBash_EffectKindTbl[kind].scale / 100.0;
            effect->alpha = coinBlockBash_EffectKindTbl[kind].alpha / 100.0;
            effect->time = coinBlockBash_EffectKindTbl[kind].time;
            effect->rot = 0.0f;
            effect->speed.x = effect->speed.y = effect->speed.z = 0.0f;
            effect->unk_34 = effect->centerX = effect->centerZ = 0;
            effect->seNo = -1;
            if (obj != NULL) {
                effect->playerNo = ((omObjData *) obj)->work[0];
            } else {
                effect->playerNo = 0;
            }
            effect->pos.x = pos->x;
            effect->pos.y = pos->y;
            effect->pos.z = pos->z;
            slot = base + i;
            SprAnimSet(coinBlockBash_EffectSpr, slot, coinBlockBash_EffectAnim[effect->animNo], 0);
            HuSprAnmModeSet(coinBlockBash_EffectSpr, slot, 0);
            effect->no = count;
            effect->param = param;
            sprNo[count] = slot;
            effects[count++] = effect;
            if (--remaining <= 0) {
                break;
            }
        }
    }
    if (count == 0) {
        return;
    }
    effect = effects[0];
    HuMtxIdentF(mtx);
    MtxRotate(mtx, rot->x, rot->y, rot->z);
    switch (kind) {
        case 0:
            angle = 0.0f;
            for (i = 0; i < count; i++) {
                effect = effects[i];
                effect->speed.x = sindf(angle) * 0.2 * 100.0;
                effect->speed.y = 10.0f;
                effect->speed.z = cosdf(angle) * 0.2 * 100.0;
                effect->pos.x += effect->speed.x * 2.0f;
                effect->pos.z += effect->speed.z * 2.0f;
                angle += 360.0 / count;
            }
            break;
        case 1: {
                f32 x;
                f32 y;

                x = (((rand8() & 0xFF) << 8) | (rand8() & 0xFF)) * 100 / 65536 * 0.01 * 0.15 * 100.0;
                y = (((rand8() & 0xFF) << 8) | (rand8() & 0xFF)) * 100 / 65536 * 0.01 * 0.15 * 100.0;
                coinBlockBash_MtxVecMul(mtx, x, y, ((((rand8() & 0xFF) << 8) | (rand8() & 0xFF)) * 50 / 65536 * 0.01 + 0.5) * 0.1 * 100.0, speed);
                effect->speed.x = speed[0];
                effect->speed.y = speed[1];
                effect->speed.z = speed[2];
                HuSprColorSet(coinBlockBash_EffectSpr, sprNo[0], 255, 255, 255);
                effect->alpha = param * 0.00390625;
                break;
            }
        case 2:
            angle = (((rand8() & 0xFF) << 8) | (rand8() & 0xFF)) * (360 / count) / 65536;
            for (i = 0; i < count; i++) {
                f32 x;
                f32 y;

                effect = effects[i];
                x = cosdf(angle) * 0.2 * 100.0;
                y = sindf(angle) * 0.2 * 100.0;
                coinBlockBash_MtxVecMul(mtx, x, y, ((((rand8() & 0xFF) << 8) | (rand8() & 0xFF)) * 80 / 65536 * 0.01 + 1.0) * 0.1 * 100.0, speed);
                effect->speed.x = speed[0];
                effect->speed.y = speed[1];
                effect->speed.z = speed[2];
                if (param != 0) {
                    effect->scale *= 2.0;
                }
                angle += 360 / count;
            }
            break;
        case 3:
            effect->pos.x += 8.0;
            effect = effects[1];
            effect->pos.x -= 8.0;
            break;
        case 4:
            effect->bank = param;
            PlaySound(0x101);
            break;
        case 5:
            angle = (((rand8() & 0xFF) << 8) | (rand8() & 0xFF)) * (360 / count) / 65536;
            for (i = 0; i < count; i++) {
                effect = effects[i];
                effect->speed.x = sindf(angle) * 0.08 * 100.0;
                effect->speed.y = 5.0f;
                effect->speed.z = cosdf(angle) * 0.08 * 100.0;
                HuSprColorSet(coinBlockBash_EffectSpr, sprNo[i], 208, 208, 184);
                angle += 360.0 / count;
            }
            break;
        case 6:
            angle = 0.0f;
            for (i = 0; i < count; i++) {
                effect = effects[i];
                effect->centerX = effect->pos.x;
                effect->pos.x += sindf(angle) * 0.5 * 100.0;
                effect->pos.y += 150.0;
                effect->centerZ = effect->pos.z;
                effect->pos.z += cosdf(angle) * 0.5 * 100.0;
                effect->param = angle;
                angle += 360.0 / count;
                if (i == 0) {
                    effect->seNo = PlaySound(0x155);
                }
            }
            break;
    }
}

typedef struct { s16 model; char pad_02[0x72]; } HammerInitWork;
// playerNo is -1 when the hammer lies on the floor.
typedef struct { s16 model; s16 shadow; s16 playerNo; s16 swingNo; s16 hitStart; s16 hitEnd; u8 hitF; u8 blockHitF; s16 landF; Vec pos; Vec speed; Vec rot; } HammerWork;
extern HammerWork coinBlockBash_HammerData;
extern s16 coinBlockBash_HammerShadow;
typedef struct {
/* 0x00 */ s16 playerNo;
/* 0x02 */ char pad_02[6];
/* 0x08 */ u8 hitF;
/* 0x0C */ Vec pos;
} HammerHoldWork;
extern HammerHoldWork coinBlockBash_HammerHold;
extern f32 coinBlockBash_HammerPosX;
extern f32 coinBlockBash_HammerPosY;
extern f32 coinBlockBash_HammerPosZ;
typedef struct {
    s32 obj;
    char pad_04[172];
} PlayerObjWork;
// Field obj of PlayerData.
extern PlayerObjWork coinBlockBash_PlayerObjTbl[];
void coinBlockBash_HammerTake(omObjData *arg0);

// Loads the hammer and gives it to the first player.
void coinBlockBash_HammerInit(void) {
    s32 playerNo;
    HammerInitWork *hammer = &coinBlockBash_HammerData;

    memset(hammer, 0, sizeof(HammerInitWork));
    hammer->model = LoadFormFile(0x270001, 0xB9);
    coinBlockBash_HammerShadow = ModelRead(6, 0x89);
    coinBlockBash_HammerHold.playerNo = -1;
    coinBlockBash_HammerPosX = 0.0f;
    coinBlockBash_HammerPosY = 0.0f;
    coinBlockBash_HammerPosZ = 0.0f;
    playerNo = coinBlockBash_HammerStartNo;
    if (playerNo < 0) {
        playerNo = 0;
    }
    coinBlockBash_HammerTake((omObjData *) coinBlockBash_PlayerObjTbl[playerNo].obj);
    coinBlockBash_CameraStartSet((omObjData *) coinBlockBash_PlayerObjTbl[playerNo].obj);
}

f32 coinBlockBash_AngleGet(f32 x, f32 y);
void coinBlockBash_MtxRotGet(Matrix4f mtx, Vec *rot);
void coinBlockBash_AxisRotGet(Vec *arg0, Vec *arg1, Vec *arg2, Vec *arg3);

// Moves the hammer when nobody has it: it flies, turns and then lies flat on the floor.
void coinBlockBash_HammerMain(void) {
    f32 mtx[4][4];
    Vec pos;
    Vec rot;
    f32 points[3][3];
    f32 axes[3][3];
    f32 edges[3][3];
    HammerWork *hammer = &coinBlockBash_HammerData;
    s32 i;
    s32 j;
    f32 shadowY;

    if (coinBlockBash_HammerHold.playerNo >= 0) {
        Hu3DModelAttrChange(coinBlockBash_HammerShadow, 4, 4);
        return;
    }
    if (hammer->pos.y > 100.0 || hammer->speed.y > 0.0) {
        if (hammer->pos.x < -480.0) {
            hammer->speed.x = hammer->speed.x < 0.0 ? (f32) (hammer->speed.x * -0.8) : hammer->speed.x;
        } else if (hammer->pos.x > 430.0) {
            hammer->speed.x = hammer->speed.x > 0.0 ? (f32) (hammer->speed.x * -0.8) : hammer->speed.x;
        }
        if (hammer->pos.z < -470.0) {
            hammer->speed.z = hammer->speed.z < 0.0 ? (f32) (hammer->speed.z * -0.8) : hammer->speed.z;
        } else if (hammer->pos.z > 400.0 * 1.1) {
            hammer->speed.z = hammer->speed.z > 0.0 ? (f32) (hammer->speed.z * -0.8) : hammer->speed.z;
        }
        hammer->pos.x += hammer->speed.x;
        hammer->pos.y += hammer->speed.y;
        hammer->pos.z += hammer->speed.z;
        hammer->speed.y -= 5.0;
        {
            f32 temp = hammer->rot.x + 20.0;

            hammer->rot.x = temp - (s32) (temp / 360.0f) * 360;
        }
        if (hammer->rot.x < 0.0) {
            hammer->rot.x += 360.0;
        }
        {
            f32 temp = hammer->rot.y + 5.0;

            hammer->rot.y = temp - (s32) (temp / 360.0f) * 360;
        }
        if (hammer->rot.y < 0.0) {
            hammer->rot.y += 360.0;
        }
    } else if (hammer->speed.y != 0.0) {
        HuMtxIdentF(mtx);
        MtxTranslate(mtx, hammer->pos.x, hammer->pos.y, hammer->pos.z);
        MtxRotate(mtx, hammer->rot.x, hammer->rot.y, hammer->rot.z);
        for (i = 0; i < 3; i++) {
            coinBlockBash_MtxVecMul(mtx, coinBlockBash_HammerPoint[i].x, coinBlockBash_HammerPoint[i].y, coinBlockBash_HammerPoint[i].z, points[i]);
            points[i][1] += hammer->speed.y;
            if (points[i][1] < coinBlockBash_HammerPointHeight[i]) {
                points[i][1] = coinBlockBash_HammerPointHeight[i];
            }
        }
        for (i = 0; i < 3; i++) {
            j = i != 0 ? i - 1 : 2;
            edges[i][0] = points[i][0] - points[j][0];
            edges[i][1] = points[i][1] - points[j][1];
            edges[i][2] = points[i][2] - points[j][2];
        }
        axes[0][0] = edges[0][1] * edges[1][2] - edges[0][2] * edges[1][1];
        axes[0][1] = edges[0][2] * edges[1][0] - edges[0][0] * edges[1][2];
        axes[0][2] = edges[0][0] * edges[1][1] - edges[0][1] * edges[1][0];
        for (i = 0; i < 3; i++) {
            axes[1][i] = -edges[1][i];
            axes[2][i] = (points[2][i] - points[0][i]) + edges[1][i] * 0.5;
        }
        coinBlockBash_AxisRotGet((Vec *) axes[0], (Vec *) axes[1], (Vec *) axes[2], &hammer->rot);
        hammer->pos.y = points[0][1] + edges[1][1] * 0.5;
        if (hammer->pos.y < 70.0 && hammer->landF == 0) {
            coinBlockBash_EffectCreatePos(5, hammer->pos.x, 30.0f, hammer->pos.z, 0);
            hammer->landF = 1;
        }
    }
    if (coinBlockBash_GameData.state >= 2 && hammer->landF != 0) {
        Hu3DModelAttrChange(hammer->model, 4, 4);
        Hu3DModelAttrChange(hammer->shadow, 4, 4);
        return;
    }
    for (j = 0; j < 3; j++) {
        shadowY = (&hammer->rot.x)[j];
        for (i = 0; i <= 360; i += 90) {
            shadowY -= 90.0;
            if (shadowY >= -1.0 && shadowY < 0.0) {
                (&hammer->rot.x)[j] -= 2.0;
            } else if (shadowY >= 0.0 && shadowY <= 1.0) {
                (&hammer->rot.x)[j] += 2.0;
            }
        }
        if ((&hammer->rot.x)[j] >= 360.0f) {
            (&hammer->rot.x)[j] -= 360.0;
        }
    }
    HuMtxIdentF(mtx);
    MtxTranslate(mtx, hammer->pos.x, hammer->pos.y, hammer->pos.z);
    MtxRotate(mtx, hammer->rot.x, hammer->rot.y, hammer->rot.z);
    coinBlockBash_MtxVecMul(mtx, 0.0f, 0.0f, -120.0f, (f32 *) &pos);
    coinBlockBash_MtxRotGet(mtx, &rot);
    Hu3DModelPosSet(hammer->model, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(hammer->model, rot.x, rot.y, rot.z);
    shadowY = coinBlockBash_FloorHeightGet(&hammer->pos);
    Hu3DModelPosSet(hammer->shadow, hammer->pos.x, shadowY, hammer->pos.z);
    coinBlockBash_MtxVecMul(mtx, 0.0f, 90.0f, 0.0f, (f32 *) &pos);
    pos.x -= hammer->pos.x;
    pos.z -= hammer->pos.z;
    rot.y = coinBlockBash_AngleGet(pos.z, pos.x);
    Hu3DModelRotSet(hammer->shadow, 0.0f, rot.y, 0.0f);
    pos.z = sqrtf(pos.x * pos.x + pos.z * pos.z) / 90.0 + 1.0;
    shadowY = (1.0 - (hammer->pos.y - shadowY) / 800.0) * 1.2;
    Hu3DModelScaleSet(hammer->shadow, shadowY, 1.0f, shadowY * pos.z);
    Hu3DModelAttrChange(hammer->shadow, 4, 0);
}

typedef struct { s16 start; s16 end; u8 hitF; u8 blockHitF; char pad_06[0x26]; f32 mtx[4][4]; } HammerHitWork;
extern HammerHitWork coinBlockBash_HammerHit;
s16 MtxInv(Mat4 a, Mat4 b);
void guMtxCatF(float mf[4][4], float nf[4][4], float res[4][4]);

// Matrix from the stage to the hammer, and the frames in which it hits.
void coinBlockBash_HammerMtxGet(omObjData *obj, f32 (*hook)[4]) {
    f32 mtx[4][4];

    if (coinBlockBash_HammerHit.start != 0) {
        if (--coinBlockBash_HammerHit.start == 0) {
            coinBlockBash_HammerHit.hitF = coinBlockBash_HammerHit.blockHitF = 1;
        }
    }
    if (coinBlockBash_HammerHit.end != 0) {
        if (--coinBlockBash_HammerHit.end == 0) {
            coinBlockBash_HammerHit.hitF = coinBlockBash_HammerHit.blockHitF = 0;
        }
    }
    if (coinBlockBash_HammerHit.hitF | coinBlockBash_HammerHit.blockHitF) {
        guMtxIdentF(mtx);
        MtxTranslate(mtx, obj->trans.x, obj->trans.y, obj->trans.z);
        MtxRotate(mtx, obj->rot.x, obj->rot.y, obj->rot.z);
        MtxScale(mtx, obj->scale.x, obj->scale.y, obj->scale.z);
        guMtxCatF(hook, mtx, mtx);
        guMtxIdentF(coinBlockBash_HammerHit.mtx);
        MtxInv(mtx, coinBlockBash_HammerHit.mtx);
        HuMtxTransF(mtx, -mtx[3][0], -mtx[3][1], -mtx[3][2]);
        guMtxCatF(mtx, coinBlockBash_HammerHit.mtx, coinBlockBash_HammerHit.mtx);
        coinBlockBash_HammerHit.mtx[3][2] += -70.0;
    }
}

extern f32 coinBlockBash_HammerMtx[4][4];

// 1 when the hammer reaches this position.
s32 coinBlockBash_HammerReachCheck(f32 x, f32 y, f32 z, f32 radius) {
    Vec pos;
    f32 limit;
    f32 dist;

    coinBlockBash_MtxVecMul(coinBlockBash_HammerMtx, x, y, z, &pos);
    limit = radius * radius + 10000.0;
    dist = pos.x * pos.x + pos.z * pos.z;
    if (limit < dist) {
        return 0;
    }
    if (radius + 90.0 < abs((s32) pos.y)) {
        return 0;
    }
    limit = abs((s32) pos.y) - 90.0;
    if (limit <= 0.0f) {
        return 1;
    }
    limit = sqrtf(limit * limit + radius * radius);
    limit = limit * limit + 10000.0;
    if (limit < dist) {
        return 0;
    }
    return 1;
}

typedef struct { char pad_00[0x10]; s16 hitRest; char pad_12[0xA]; f32 radius; Vec pos; } BlockHitWork;
extern BlockHitWork *coinBlockBash_BlockData;
s16 coinBlockBash_BlockHit(omObjData *, s32, BlockHitWork *);

void omVibrate(s16 player, s16 duration, s16 off, s16 on);

// A swing with the hammer breaks a block at once.
void coinBlockBash_HammerBlockHitCheck(void) {
    BlockHitWork *block;
    s32 i;

    if (coinBlockBash_HammerData.blockHitF != 0 && coinBlockBash_HammerData.swingNo == 0) {
        block = coinBlockBash_BlockData;
        for (i = 0; i < 9; i++, block++) {
            if (block->hitRest != 0) {
                if (coinBlockBash_HammerReachCheck(block->pos.x, block->pos.y, block->pos.z, block->radius * 1.2) != 0) {
                    coinBlockBash_BlockHit((omObjData *) coinBlockBash_PlayerObjTbl[coinBlockBash_HammerData.playerNo].obj, 10, block);
                    omVibrate(coinBlockBash_HammerData.playerNo, 2, 3, 10);
                }
            }
        }
    }
}

// Swing 0 makes the players flat, swing 1 throws them away.
void coinBlockBash_HammerHitCheck(void) {
    Vec pos;
    Vec rot;
    PlayerWork *player;
    omObjData *obj;
    omObjData *holderObj;
    f32 angle;
    // Never used. Only the size of the stack frame in the ROM asks for it.
    s32 unused[2];
    s32 i;

    if (coinBlockBash_HammerData.hitF == 0) {
        return;
    }
    holderObj = coinBlockBash_PlayerData[coinBlockBash_HammerData.playerNo].obj;
    player = coinBlockBash_PlayerData;
    for (i = 0; i < coinBlockBash_PlayerNum; i++, player++) {
        if (i != coinBlockBash_HammerData.playerNo && player->safeTime == 0 && !(player->flags & 0x10)) {
            obj = player->obj;
            if (coinBlockBash_HammerReachCheck(obj->trans.x, obj->trans.y + player->radius, obj->trans.z, player->radius) != 0) {
                if (coinBlockBash_HammerData.swingNo == 0) {
                    player->state = 8;
                    player->stateTime = 0;
                    pos.x = obj->trans.x;
                    pos.y = obj->trans.y + player->radius;
                    pos.z = obj->trans.z;
                    rot.x = -90.0f;
                    rot.y = rot.z = 0.0f;
                    player->motTime = 60;
                } else {
                    player->state = 10;
                    angle = coinBlockBash_AngleGet(holderObj->trans.z - obj->trans.z, holderObj->trans.x - obj->trans.x) + 90.0;
                    if (angle >= 360.0) {
                        angle -= 360.0;
                    }
                    player->moveAngle = player->padAngle = obj->rot.y = angle;
                    pos.x = obj->trans.x;
                    pos.y = obj->trans.y + player->radius;
                    pos.z = obj->trans.z;
                    rot.x = rot.z = 0.0f;
                    rot.y = obj->rot.y;
                }
                MgPlayerEffectPlay(obj, 5, pos.x, pos.y, pos.z, rot.x, rot.y);
                PlaySound(0x271);
                omVibrate(coinBlockBash_HammerData.playerNo, 2, 3, 0xA);
                player->stateTime = 0;
            }
        }
    }
}

typedef struct { u8 flags; char pad_01[3]; f32 radius; Vec pos; char pad_14[0x64]; omObjData *obj; } PlayerHitWork;

// 1 = hits a block from below, -1 = has broken it or touches its side.
s32 coinBlockBash_BlockHitCheck(PlayerHitWork *player, Vec *pos, Vec *move, Vec *newPos) {
    BlockHitWork *block;
    f32 radius;
    f32 dx;
    f32 dz;
    f32 y;
    s32 result = 0;
    s32 i;

    newPos->x = pos->x;
    newPos->y = pos->y;
    newPos->z = pos->z;
    block = coinBlockBash_BlockData;
    for (i = 0; i < 9; i++, block++) {
        if (block->hitRest != 0) {
            radius = player->radius + block->radius;
            if (abs((s32) (pos->x - block->pos.x)) <= radius && abs((s32) (pos->z - block->pos.z)) <= radius && block->pos.y - pos->y < radius + player->radius) {
                dx = abs((s32) (player->pos.x - block->pos.x));
                dz = abs((s32) (player->pos.z - block->pos.z));
                if ((dx < radius) & (dz < radius)) {
                    if (move->y > 0.0f) {
                        result = 1;
                        y = block->pos.y - (radius + player->radius);
                        if ((player->flags & 0x40) && coinBlockBash_BlockHit(player->obj, 1, block) != 0) {
                            result = -1;
                        } else {
                            newPos->y = y;
                        }
                        player->flags &= ~0x40;
                        omVibrate(player->obj->work[0], 2, 3, 0xA);
                    }
                } else {
                    if (dz <= dx) {
                        if (pos->x > block->pos.x) {
                            newPos->x = radius + block->pos.x;
                        } else {
                            newPos->x = block->pos.x - radius;
                        }
                    } else {
                        if (pos->z > block->pos.z) {
                            newPos->z = radius + block->pos.z;
                        } else {
                            newPos->z = block->pos.z - radius;
                        }
                    }
                    result = -1;
                }
            }
        }
    }
    return result;
}

typedef struct { u32 flags; f32 radius; char pad_08[0x5A]; u16 coinF; char pad_64[0x14]; omObjData *obj; char pad_7C[0x34]; } PlayerCoinWork;
typedef struct { char pad_00[9]; u8 kind; s8 getF; char pad_0B[0xD]; f32 radius; f32 x; f32 y; f32 z; char pad_28[0x1C]; } CoinHitWork;

typedef struct { char pad_00[0xA]; s8 getF; char pad_0B[0x11]; Vec pos; char pad_28[0x1C]; } CoinFindWork;
extern CoinFindWork *coinBlockBash_CoinData;
// Also with the hammer. A player who touches the hammer on the floor takes it.
void coinBlockBash_CoinGetCheck(void) {
    CoinHitWork *coin = (CoinHitWork *) coinBlockBash_CoinData;
    PlayerCoinWork *player;
    omObjData *obj;
    s32 i;
    s32 j;
    s32 hit;
    f32 dx;
    f32 dy;
    f32 dz;

    for (i = 0; i < 9; i++, coin++) {
        if (coin->getF != 0) {
            player = (PlayerCoinWork *) coinBlockBash_PlayerData;
            hit = 0;
            for (j = 0; j < coinBlockBash_PlayerNum; j++, player++) {
                if ((player->flags & 0x14000000) == 0x04000000) {
                    obj = player->obj;
                    dx = coin->x - obj->trans.x;
                    dy = 50.0 - (obj->trans.y + player->radius);
                    dz = coin->z - obj->trans.z;
                    if (sqrtf(dx * dx + dy * dy + dz * dz) <= coin->radius + player->radius) {
                        hit = 1;
                        coinBlockBash_CoinTake(coin, obj);
                        GwPlayer[obj->work[0]].coins_mg = coinBlockBash_CoinValueTbl[coin->kind].coinNum + GwPlayer[obj->work[0]].coins_mg;
                        player->coinF |= 1;
                        if (coin->kind == 1) {
                            omVibrate(obj->work[0], 2, 3, 0xA);
                        }
                        break;
                    }
                }
            }
            if (hit == 0 && coinBlockBash_HammerHold.hitF != 0) {
                if (coinBlockBash_HammerReachCheck(coin->x, coin->y + coin->radius, coin->z, coin->radius) != 0) {
                    hit = 1;
                    player = (PlayerCoinWork *) &coinBlockBash_PlayerData[coinBlockBash_HammerHold.playerNo];
                    obj = player->obj;
                    coinBlockBash_CoinTake(coin, obj);
                    GwPlayer[obj->work[0]].coins_mg = coinBlockBash_CoinValueTbl[coin->kind].coinNum + GwPlayer[obj->work[0]].coins_mg;
                    player->coinF |= 1;
                    if (coin->kind == 1) {
                        omVibrate(obj->work[0], 2, 3, 0xA);
                    }
                }
            }
        }
    }
    if (coinBlockBash_HammerHold.playerNo < 0 && coinBlockBash_GameData.state == 1) {
        player = (PlayerCoinWork *) coinBlockBash_PlayerData;
        for (i = 0; i < coinBlockBash_PlayerNum; i++, player++) {
            if ((player->flags & 0x14000000) == 0x04000000) {
                obj = player->obj;
                dx = coinBlockBash_HammerHold.pos.x - obj->trans.x;
                dy = coinBlockBash_HammerHold.pos.y - (obj->trans.y + 50.0);
                dz = coinBlockBash_HammerHold.pos.z - obj->trans.z;
                if (dx * dx + dy * dy + dz * dz <= 2879.9999999999995) {
                    coinBlockBash_HammerTake(obj);
                    break;
                }
            }
        }
    }
}

// Hits the other players near the fist. Returns 1 when somebody was hit.
s32 coinBlockBash_PunchHitCheck(PlayerWork *player, Vec *basePos, Vec *baseRot, Vec *ofs, f32 radius) {
    Vec hit;
    Vec pos;
    Vec rot;
    f32 mtx[4][4];
    s32 result = 0;
    PlayerWork *other;
    omObjData *obj;
    f32 angle;
    s32 i;

    if (player->safeTime != 0) {
        return 0;
    }
    HuMtxIdentF(mtx);
    MtxTranslate(mtx, basePos->x, basePos->y, basePos->z);
    MtxRotate(mtx, baseRot->x, baseRot->y, baseRot->z);
    coinBlockBash_MtxVecMul(mtx, ofs->x, ofs->y, ofs->z, &hit);
    other = coinBlockBash_PlayerData;
    for (i = 0; i < coinBlockBash_PlayerNum; i++, other++) {
        if (other != player && other->safeTime == 0) {
            obj = other->obj;
            if (sqrtf((obj->trans.x - hit.x) * (obj->trans.x - hit.x) + (obj->trans.y + other->radius - hit.y) * (obj->trans.y + other->radius - hit.y) + (obj->trans.z - hit.z) * (obj->trans.z - hit.z)) <= radius + other->radius) {
                other->state = 9;
                angle = coinBlockBash_AngleGet(basePos->z - obj->trans.z, basePos->x - obj->trans.x);
                if (angle >= 360.0) {
                    angle -= 360.0;
                }
                other->moveAngle = other->padAngle = obj->rot.y = angle;
                pos.x = obj->trans.x;
                pos.y = obj->trans.y + other->radius;
                pos.z = obj->trans.z;
                rot.x = rot.z = 0.0f;
                rot.y = obj->rot.y;
                MgPlayerEffectPlay(obj, 5, hit.x, hit.y, hit.z, 0.0f, baseRot->y + 180.0f);
                other->stateTime = 0;
                result = 1;
            }
        }
    }
    return result;
}

typedef struct { char pad_00[0x10]; s16 hitRest; char pad_12[0xE]; Vec pos; } BlockFindWork;

// The distances are changed by up to 30 percent at random.
s16 coinBlockBash_BlockNearGet(f32 x, f32 z, f32 *minDist) {
    BlockFindWork *block;
    f32 dx;
    f32 dz;
    f32 dist;
    s32 i;
    s16 result = -1;

    *minDist = 10000.0f;
    block = coinBlockBash_BlockData;
    for (i = 0; i < 9; i++, block++) {
        if (block->hitRest != 0) {
            dx = block->pos.x - x;
            dz = block->pos.z - z;
            dist = sqrtf(dx * dx + dz * dz);
            if (*minDist > dist * ((((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 60 / 65536 - 30) * 0.01 + 1.0) && coinBlockBash_BlockTargetF[i] == 0) {
                *minDist = dist;
                result = i;
            }
        }
    }
    return result;
}

// Number of the nearest coin, or -1. The distances are changed by up to 30 percent at random.
s16 coinBlockBash_CoinNearGet(f32 x, f32 z, f32 *minDist) {
    CoinFindWork *coin;
    f32 dx;
    f32 dz;
    f32 dist;
    s32 i;
    s16 result = -1;

    *minDist = 10000.0f;
    coin = coinBlockBash_CoinData;
    for (i = 0; i < 9; i++, coin++) {
        if (coin->getF != 0) {
            dx = coin->pos.x - x;
            dz = coin->pos.z - z;
            dist = sqrtf(dx * dx + dz * dz);
            if (*minDist > dist * ((((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 60 / 65536 - 30) * 0.01 + 1.0)) {
                *minDist = dist;
                result = i;
            }
        }
    }
    return result;
}

typedef struct { u8 flags; char pad_01[0x43]; s16 safeTime; char pad_46[0x32]; omObjData *obj; char pad_7C[0x34]; } PlayerFindWork;

// Number of the nearest other player who can be hit, or -1.
s16 coinBlockBash_PlayerNearGet(PlayerFindWork *player, f32 *minDist) {
    f32 x = player->obj->trans.x;
    f32 z = player->obj->trans.z;
    s16 nearest = -1;
    PlayerFindWork *other;
    f32 dx;
    f32 dz;
    f32 dist;
    s32 i;

    *minDist = 10000.0f;
    other = (PlayerFindWork *) coinBlockBash_PlayerData;
    for (i = 0; i < coinBlockBash_PlayerNum; i++, other++) {
        if (other != player && !(other->flags & 0x10) && other->safeTime == 0) {
            dx = other->obj->trans.x - x;
            dz = other->obj->trans.z - z;
            dist = sqrtf(dx * dx + dz * dz);
            if (dist < *minDist) {
                *minDist = dist;
                nearest = i;
            }
        }
    }
    return nearest;
}

extern s16 coinBlockBash_PlayerModel[];
// Set, but never read.
extern s16 coinBlockBash_UnusedValue3;
void coinBlockBash_PlayerInit(omObjData *arg0);
extern s16 coinBlockBash_StartPosNo[];

// Creates the objects of the players.
void coinBlockBash_PlayerCreate(void) {
    PlayerWork2 *player;
    s32 temp;
    s32 i;
    s32 j;

    player = coinBlockBash_PlayerData;
    for (i = 0; i < 4; i++, player++) {
        memset(player, 0, 0xB0);
        player->unk_58 = -1;
        player->unk_66 = -1;
        coinBlockBash_StartPosNo[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i != j && ((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 100 / 65536 > 40) {
                temp = coinBlockBash_StartPosNo[i];
                coinBlockBash_StartPosNo[i] = coinBlockBash_StartPosNo[j];
                coinBlockBash_StartPosNo[j] = temp;
            }
        }
    }
    coinBlockBash_UnusedValue3 = -1;
    for (i = 0; i < 9; i++) {
        coinBlockBash_PlayerModel[i] = -1;
    }
    coinBlockBash_PlayerNum = 0;
    MgPlayerObjs[MgPlayerNum++] = omAddObj(4, 9, 0x15, -1, coinBlockBash_PlayerInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(5, 9, 0x15, -1, coinBlockBash_PlayerInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(6, 9, 0x15, -1, coinBlockBash_PlayerInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(7, 9, 0x15, -1, coinBlockBash_PlayerInit);
}

typedef struct { char pad_00[0x56]; u8 padNo; char pad_57[0x69]; u16 unk_C0; char pad_C2[0x16]; void *motData; } PlayerInitWork;
extern f32 MgSpeedMax;
// Set, but never read.
extern s32 coinBlockBash_UnusedValue2;
// PlayerModel from its second entry on. The other players link to these models.
extern s16 coinBlockBash_SharedModel[];
void coinBlockBash_PlayerMain(omObjData *arg0);

// Loads the character with the motions and sets the start values.
void coinBlockBash_PlayerInit(omObjData *obj) {
    f32 startPos[4][2] = { { 4.0f, 4.0f }, { -4.0f, 4.0f }, { -4.0f, -4.0f }, { 4.0f, -4.0f } };
    AngleTbl angles = { { 29.0f, 0.0f, 90.0f, 29.0f } };
    s32 winMotion[5] = { 15, 56, 57, 58, 59 };
    s32 loseMotion[5] = { 16, 60, 61, 62, 63 };
    s16 playerNo;
    s32 dir;
    s32 i;
    s32 motNo;
    PlayerInitWork *work;
    PlayerWork *player;

    playerNo = coinBlockBash_PlayerNum++;
    coinBlockBash_UnusedValue2 = coinBlockBash_PlayerNum;
    dir = CharFileNoTbl[GwPlayer[playerNo].character].motionDir;
    if (GwPlayer[playerNo].group == 0 && coinBlockBash_HammerStartNo < 0) {
        coinBlockBash_HammerStartNo = playerNo;
    }
    obj->data = HuMemAllocTag(0x828, 0x7918);
    memset(obj->data, 0, 0x828);
    work = obj->data;
    work->motData = HuMemAllocTag(obj->mtncnt * 0xE8, 0x7918);
    memset(work->motData, 0, obj->mtncnt * 0xE8);
    work->padNo = GwPlayer[playerNo].port;
    work->unk_C0 = 0xFFFF;
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    if (coinBlockBash_HammerStartNo == playerNo) {
        obj->model[0] = LoadFormFile(dir | CharFileNoTbl[GwPlayer[coinBlockBash_HammerStartNo].character].model[1], 0x2B9);
    } else {
        obj->model[0] = LoadFormFile(dir | CharFileNoTbl[GwPlayer[playerNo].character].model[0], 0x2B9);
    }
    obj->func_ptr = coinBlockBash_PlayerMain;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    if (coinBlockBash_SharedModel[0] < 0) {
        obj->model[1] = coinBlockBash_SharedModel[0] = ModelRead2(6, 0x699);
        obj->model[3] = coinBlockBash_SharedModel[2] = LoadFormFile(0x19, 0x68D);
        obj->model[4] = coinBlockBash_SharedModel[3] = LoadFormFile(0x1A, 0x68D);
        obj->model[5] = coinBlockBash_SharedModel[4] = LoadFormFile(0x1C, 0x68D);
    } else {
        obj->model[1] = Hu3DModelLink(coinBlockBash_SharedModel[0]);
        obj->model[3] = Hu3DModelLink(coinBlockBash_SharedModel[2]);
        obj->model[4] = Hu3DModelLink(coinBlockBash_SharedModel[3]);
        obj->model[5] = Hu3DModelLink(coinBlockBash_SharedModel[4]);
    }
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 3, dir | 3, 1, 0);
    MgPlayerMotionRegister(obj, 4, dir | 4, 1, 0x1E);
    MgPlayerMotionRegister(obj, 5, dir | 5, 1, 0x14);
    MgPlayerMotionRegister(obj, 8, dir | 0xA, 1, 0x28);
    MgPlayerMotionRegister(obj, 9, dir | 0x2F, 1, 0);
    MgPlayerMotionRegister(obj, 0xC, dir | 0x18, 1, 0xF);
    MgPlayerMotionRegister(obj, 0xD, dir | 0x67, 1, 0xE);
    MgPlayerMotionRegister(obj, 0x10, dir | 0x1C, 1, 0x2D);
    MgPlayerMotionRegister(obj, 0x11, dir | 0x62, 1, 0xA);
    MgPlayerMotionRegister(obj, 0x12, dir | 0x41, 1, 0x50);
    MgPlayerMotionRegister(obj, 0x13, dir | 0x44, 1, 0x3C);
    MgPlayerMotionRegister(obj, 0x14, dir | 0x45, 1, 0x2D);
    motNo = ((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) / 32768;
    if (motNo >= 2) {
        motNo = 0;
    }
    MgPlayerMotionRegister(obj, 0xA, dir | winMotion[motNo], 1, 0x78);
    MgPlayerMotionRegister(obj, 0xB, dir | loseMotion[motNo], 1, 0x78);
    obj->work[0] = playerNo;
    player = &coinBlockBash_PlayerData[playerNo];
    player->obj = obj;
    player->flags = 13;
    player->state = 0;
    obj->trans.x = player->pos.x = startPos[coinBlockBash_StartPosNo[playerNo]][0] * 100.0;
    obj->trans.y = player->pos.y = 0.0f;
    obj->trans.z = player->pos.z = startPos[coinBlockBash_StartPosNo[playerNo]][1] * 100.0;
    i = obj->trans.x > 0.0;
    if (obj->trans.z > 0.0) {
        i |= 2;
    }
    player->moveAngle = player->padAngle = obj->rot.y = angles.values[i];
    player->unk_56 = 8;
    player->radius = 50.0f;
    player->gravity = -4.628099f;
    MgSpeedMax = 12.5f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    coinBlockBash_HammerPathRead(obj, 0x13, "item_hook");
    coinBlockBash_HammerPathRead(obj, 0x14, "item_hook");
}

typedef struct { char pad_00[0x70]; void *path0; void *path1; char pad_78[0x38]; } PlayerPathPtr;

// Frees the paths of the hammer.
void coinBlockBash_PlayerPathKill(void) {
    PlayerPathPtr *player = coinBlockBash_PlayerData;
    s32 i;

    for (i = 0; i < 4; i++, player++) {
        if (player->path0 != NULL) {
            HuMemFree(player->path0);
        }
        if (player->path1 != NULL) {
            HuMemFree(player->path1);
        }
    }
}

typedef struct { char pad_00[0x7C]; f32 padAngle; f32 padSpeed; s16 btnA; s16 btnZ; s16 btnB; } PlayerPadInput;

extern s8 ContStkY[4];
// Direction and buttons of a player.
void coinBlockBash_PadRead(omObjData *obj) {
    PlayerPadInput *player = coinBlockBash_PlayerWorkGet(obj);
    s16 padNo = coinBlockBash_PadNoGet(obj);
    f32 x = ContStkX[padNo];
    f32 y = ContStkY[padNo];

    if (abs((s32) x) >= 5 || abs((s32) y) >= 5) {
        player->padAngle = coinBlockBash_AngleGet(x, y) + 90.0 + 29.0;
        if (player->padAngle >= 360.0) {
            player->padAngle -= 360.0;
        }
    }
    player->padSpeed = sqrtf(x * x + y * y) / 64.0;
    if (player->padSpeed < 0.2) {
        player->padSpeed = 0.0f;
    } else if (player->padSpeed > 1.0) {
        player->padSpeed = 1.0f;
    }
    if (ContBtnTrg[padNo] & 0x8000) {
        player->btnA = 1;
    }
    if (ContBtnTrg[padNo] & 0x2010) {
        player->btnZ = 1;
    }
    if (ContBtnTrg[padNo] & 0x4000) {
        player->btnB = 1;
    }
}

typedef struct { char pad_00[0x8C]; Vec goalPos; s16 comState; s16 comTime; s16 comTargetNo; s16 comCount; } ComGoalWork;

// Chooses the next goal: the hammer, a coin or a block.
void coinBlockBash_ComGoalSet(omObjData *obj, ComGoalWork *player) {
    f32 coinDist;
    f32 blockDist;
    s32 coinNo;
    s32 blockNo;

    if (coinBlockBash_HammerHold.playerNo < 0 && ((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 100 / 65536 < 30) {
        player->comTime = 0;
        player->comState = 3;
        return;
    }
    coinNo = coinBlockBash_CoinNearGet(obj->trans.x, obj->trans.z, &coinDist);
    blockNo = coinBlockBash_BlockNearGet(obj->trans.x, obj->trans.z, &blockDist);
    if (coinDist < 400.0 || coinDist * 0.7 <= blockDist) {
        if (coinNo >= 0) {
            player->comTargetNo = coinNo;
            player->comTime = 0;
            player->comState = 2;
            player->goalPos.x = coinBlockBash_CoinData[coinNo].pos.x;
            player->goalPos.y = coinBlockBash_CoinData[coinNo].pos.y;
            player->goalPos.z = coinBlockBash_CoinData[coinNo].pos.z;
        }
    } else if (blockNo >= 0) {
        player->comTargetNo = blockNo;
        player->comTime = 0;
        player->comState = 1;
        player->goalPos.x = coinBlockBash_BlockData[blockNo].pos.x;
        player->goalPos.y = coinBlockBash_BlockData[blockNo].pos.y;
        player->goalPos.z = coinBlockBash_BlockData[blockNo].pos.z;
        player->comCount = ((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 3 / 65536;
    }
}

// comState: 0 = chooses, 1 = goes to a block, 2 = to a coin, 3 = to the hammer.
typedef struct {
    u8 flags;
    char pad_01[0x63];
    s16 hammerF;
    char pad_66[0x16];
    f32 padAngle;
    f32 padSpeed;
    s16 btnA;
    char pad_86[2];
    s16 btnB;
    char pad_8A[2];
    f32 goalX;
    f32 goalY;
    f32 goalZ;
    s16 comState;
    s16 comTime;
    s16 comTargetNo;
    s16 comCount;
} ComWork;
// Field time of GameData.
extern s16 coinBlockBash_GameTime;

// Chooses the direction and the buttons of a computer player.
void coinBlockBash_ComMain(omObjData *obj) {
    f32 dist;
    ComWork *player;
    HammerWork *hammer;
    f32 maxSpeed;
    f32 dx;
    f32 dz;
    s16 level;
    s32 chance;
    s32 index;

    player = (ComWork *) coinBlockBash_PlayerWorkGet(obj);
    if (coinBlockBash_GameTime >= 4) {
        level = GwPlayer[obj->work[0]].cpu_difficulty & 3;
        maxSpeed = 1.0 - (f32) (3 - level) * 0.03;
        if (player->comState != 0) {
            player->padSpeed = 0.0f;
        }
        switch (player->comState) {
            case 0:
                coinBlockBash_ComGoalSet(obj, (ComGoalWork *) player);
                break;
            case 1:
                dx = player->goalX - obj->trans.x;
                dz = player->goalZ - obj->trans.z;
                dist = sqrtf(dx * dx + dz * dz);
                player->comCount++;
                if (dist <= 100.0 && (player->comCount & 3) == 0) {
                    if (((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 100 / 65536 < level * 10 + 15) {
                        player->btnA = 1;
                    }
                }
                player->padSpeed = dist / (f32) ((2.0 - (f32) level / 2.0) * 100.0);
                if (player->padSpeed > 0.2) {
                    if (player->padSpeed >= maxSpeed) {
                        player->padSpeed = maxSpeed;
                    }
                    player->padAngle = coinBlockBash_AngleGet(dz, dx);
                }
                coinBlockBash_BlockTargetF[player->comTargetNo] = 1;
                if (player->comTime > 150 || coinBlockBash_BlockData[player->comTargetNo].hitRest == 0) {
                    if (player->flags & 4) {
                        player->comState = 0;
                        coinBlockBash_BlockTargetF[player->comTargetNo] = 0;
                    }
                }
                break;
            case 2:
                index = player->comTargetNo;
                dx = player->goalX - obj->trans.x;
                dz = player->goalZ - obj->trans.z;
                dist = sqrtf(dx * dx + dz * dz);
                player->padSpeed = dist / 50.0;
                if (player->hammerF != 0 && dist < 140.0 && coinBlockBash_PlayerNearGet((PlayerFindWork *) player, &dist) >= 0 && dist < 200.0) {
                    player->btnB = 1;
                }
                if (player->padSpeed >= 0.2) {
                    if (player->padSpeed >= maxSpeed) {
                        player->padSpeed = maxSpeed;
                    }
                    player->padAngle = coinBlockBash_AngleGet(dz, dx);
                } else {
                    player->padSpeed = 0.0f;
                }
                if (coinBlockBash_CoinData[index].getF == 0) {
                    player->comState = 0;
                } else {
                    player->goalX = coinBlockBash_CoinData[index].pos.x;
                    player->goalY = coinBlockBash_CoinData[index].pos.y;
                    player->goalZ = coinBlockBash_CoinData[index].pos.z;
                }
                break;
            case 3:
                hammer = &coinBlockBash_HammerData;
                dx = hammer->pos.x - obj->trans.x;
                dz = hammer->pos.z - obj->trans.z;
                dist = sqrtf(dx * dx + dz * dz);
                player->padSpeed = maxSpeed;
                player->padAngle = coinBlockBash_AngleGet(dz, dx);
                if (hammer->playerNo >= 0) {
                    player->comState = 0;
                }
                break;
        }
        index = coinBlockBash_PlayerNearGet((PlayerFindWork *) player, &dist);
        if (index >= 0 && dist < 150.0) {
            if (player->hammerF != 0) {
                chance = level * 15;
            } else {
                chance = level * 6;
            }
            if (((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 100 / 65536 < chance) {
                f32 x = ((omObjData *) coinBlockBash_PlayerObjTbl[index].obj)->trans.x - obj->trans.x;
                f32 z = ((omObjData *) coinBlockBash_PlayerObjTbl[index].obj)->trans.z - obj->trans.z;

                player->padAngle = coinBlockBash_AngleGet(z, x);
                player->btnB = 1;
                player->btnA = 0;
            }
        }
        if (++player->comTime >= 0x7800) {
            player->comTime -= 0x800;
        }
        chance = player->comState == 3 ? 30 : 12;
        if (chance < player->comTime && (player->comTime & 0xF) == 0 && (player->flags & 4)) {
            if (player->comState == 1) {
                coinBlockBash_BlockTargetF[player->comTargetNo] = 0;
            }
            coinBlockBash_ComGoalSet(obj, (ComGoalWork *) player);
        }
    }
}

typedef struct { char pad_00[0x44]; s16 safeTime; char pad_46[0x12]; s16 holdMot; char pad_5A[0xA]; s16 hammerF; } HammerTakeWork;

// The player takes the hammer.
void coinBlockBash_HammerTake(omObjData *obj) {
    HammerTakeWork *player = (HammerTakeWork *) coinBlockBash_PlayerWorkGet(obj);

    Hu3DMotionOverlaySet(obj->model[0], HmfModelData[obj->motion[18]].motionNo, 1);
    player->holdMot = 1;
    player->hammerF = 1;
    coinBlockBash_HammerData.playerNo = obj->work[0];
    coinBlockBash_HammerData.hitStart = coinBlockBash_HammerData.hitEnd = coinBlockBash_HammerData.hitF = coinBlockBash_HammerData.blockHitF = 0;
    Hu3DModelAttrChange(coinBlockBash_HammerData.model, 0x4000, 0x4000);
    Hu3DModelHookSet(coinBlockBash_HammerData.model, obj->model[0], "item_hook");
    coinBlockBash_PlayerMotSet(obj, 0);
    if (coinBlockBash_GameData.state == 1) {
        player->safeTime = 60;
    }
}

typedef struct { char pad_00[0x58]; s16 holdMot; char pad_5A[0xA]; s16 hammerF; } HammerDropWork;
extern s16 coinBlockBash_HammerHitEnd;
extern s8 coinBlockBash_HammerHitF;
extern s8 coinBlockBash_HammerBlockHitF;
extern s16 coinBlockBash_HammerLandF;
extern f32 coinBlockBash_HammerSpeedX;
extern f32 coinBlockBash_HammerSpeedY;
extern f32 coinBlockBash_HammerSpeedZ;

// The player loses the hammer, and it flies away.
void coinBlockBash_HammerDrop(omObjData *obj) {
    HammerWork *hammer = &coinBlockBash_HammerData;
    HammerDropWork *player = (HammerDropWork *) coinBlockBash_PlayerWorkGet(obj);

    Hu3DMotionOverlayClear(obj->model[0]);
    player->holdMot = -1;
    player->hammerF = 0;
    Hu3DModelAttrChange(hammer->model, 4, 0);
    coinBlockBash_HammerHold.playerNo = -1;
    coinBlockBash_HammerHit.start = coinBlockBash_HammerHitEnd = coinBlockBash_HammerHitF = coinBlockBash_HammerBlockHitF = 0;
    coinBlockBash_HammerLandF = 0;
    coinBlockBash_HammerPosX = obj->trans.x;
    coinBlockBash_HammerPosY = obj->trans.y + 100.0;
    coinBlockBash_HammerPosZ = obj->trans.z;
    coinBlockBash_HammerSpeedX = sindf(obj->rot.y) * 0.3 * 100.0;
    coinBlockBash_HammerSpeedY = 50.0f;
    coinBlockBash_HammerSpeedZ = cosdf(obj->rot.y) * 0.3 * 100.0;
    hammer->rot.x = ((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 360 / 65536;
    hammer->rot.y = ((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 360 / 65536;
    hammer->rot.z = ((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 360 / 65536;
    Hu3DModelAttrChange(coinBlockBash_HammerData.model, 0x4000, 0);
}

// state: 0 = moves, 2 = brakes, 3 = turns round, 4 = jumps, 5 = punches, 7 = lands on the back, 8 = is flat, 9 = was
// punched, 10 = was hit by the hammer, 15 = end.
typedef struct {
    u8 flags;
    char pad_01[2];
    u8 state;
    char pad_04[0x10];
    Vec move;
    f32 speedX;
    f32 speedY;
    f32 speedZ;
    f32 moveAngle;
    f32 moveRate;
    char pad_34[4];
    f32 gravity;
    f32 brake;
    char pad_40[2];
    s16 motTime;
    s16 safeTime;
    s16 floatTime;
    char pad_48[6];
    s16 time;
    s16 stateTime;
    char pad_52[6];
    s16 holdMot;
    s16 nextMot;
    s16 nextMotTime;
    s16 motNo;
    u16 runTime;
    s16 coinF;
    s16 hammerF;
    s16 swingNo;
    s16 swingTime;
    s16 pathNum[2];
    f32 (*path[2])[4][4];
    char pad_78[4];
    f32 padAngle;
    f32 padSpeed;
    s16 btnA;
    s16 btnZ;
    s16 btnB;
} PlayerMainWork;
typedef struct {
    s16 swingNo;
    s16 start;
    s16 end;
} HammerSwingWork;
extern HammerSwingWork coinBlockBash_HammerSwing;
typedef struct { char pad_00[0x4E]; s16 time; } PlayerFlatWork;
s32 coinBlockBash_PlayerFlatMain(omObjData *arg0, PlayerFlatWork *arg1, s16 arg2);
s32 coinBlockBash_MoveCheck(Vec *arg0, Vec *arg1, Vec *arg2, Vec *arg3, s32 arg4);
void MgPlayerEffectRewind(omObjData *obj);

// Runs one player in every frame.
void coinBlockBash_PlayerMain(omObjData *obj) {
    Vec delta;
    Vec rot;
    Vec pos;
    Vec move;
    PlayerMainWork *work = (PlayerMainWork *) coinBlockBash_PlayerWorkGet(obj);
    s32 playerNo;
    s16 charNo;
    s16 anim;
    s32 slot;
    s32 result;
    s32 index;
    f32 turn;
    f32 speed;

    coinBlockBash_ObjDataGet(obj);
    playerNo = obj->work[0];
    charNo = GwPlayer[playerNo].character;
    if (coinBlockBash_GameData.state == 1) {
        if (!(GwPlayer[playerNo].flags & 1)) {
            coinBlockBash_PadRead(obj);
        } else {
            coinBlockBash_ComMain(obj);
        }
    } else if (coinBlockBash_GameData.state == 0 && work->hammerF != 0 && coinBlockBash_GameData.time >= 16 && coinBlockBash_GameData.time < 60) {
        work->btnB = 1;
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    move.x = move.y = move.z = 0.0f;
    if (work->swingNo >= 0) {
        if (++work->swingTime >= work->pathNum[work->swingNo]) {
            work->swingTime = work->pathNum[work->swingNo] - 1;
        }
    }
    switch (work->state) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (work->motTime != 0) {
                work->padSpeed = 0.5f;
            }
            if (work->flags & 4) {
                work->brake = 0.4 - work->padSpeed * 0.2;
            } else {
                work->brake = 0.2f;
            }
            work->speedX *= 1.0 - work->brake;
            work->speedZ *= 1.0 - work->brake;
            if (work->motTime != 0) {
                if (work->motTime < 0) {
                    break;
                }
                if ((work->flags & 4) && work->motTime == 8 && work->swingNo < 0 && work->nextMot == 0) {
                    coinBlockBash_PlayerMotSet(obj, 0);
                }
                slot = 0;
                if (work->state == 5 && work->motTime == 12) {
                    delta.x = 0.0f;
                    delta.y = 50.0f;
                    delta.z = 80.0f;
                    rot.x = rot.z = delta.x;
                    rot.y = obj->rot.y;
                    slot = coinBlockBash_PunchHitCheck((PlayerWork *) work, &pos, &rot, &delta, 40.0f);
                } else if (work->state == 6 && work->motTime == 8) {
                    delta.x = 0.0f;
                    delta.y = 30.0f;
                    delta.z = 80.0f;
                    rot.x = rot.z = delta.x;
                    rot.y = obj->rot.y;
                    slot = coinBlockBash_PunchHitCheck((PlayerWork *) work, &pos, &rot, &delta, 50.0f);
                }
                if (slot != 0) {
                    omVibrate(playerNo, 2, 3, 10);
                }
                if (work->floatTime != 0) {
                    work->floatTime--;
                }
                if (--work->motTime != 0) {
                    break;
                }
                work->padSpeed = 0.0f;
                if (work->nextMot != 0) {
                    coinBlockBash_PlayerMotSet(obj, work->nextMot);
                    work->motTime = work->nextMotTime;
                    work->nextMotTime = 0;
                    work->nextMot = 0;
                    break;
                }
                obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
                if (work->hammerF != 0) {
                    Hu3DMotionOverlaySet(obj->model[0], HmfModelData[obj->motion[18]].motionNo, 1);
                    work->holdMot = 1;
                    work->swingNo = -1;
                    coinBlockBash_PlayerMotSet(obj, 0);
                }
            }
            work->flags &= ~0x10;
            work->gravity = -4.628099f;
            if (work->flags & 4) {
                if (work->hammerF == 0) {
                    if (work->btnA != 0) {
                        work->flags = (work->flags & ~0xC) | 0x40;
                        work->state = 4;
                        move.y = 50.909092f;
                        work->speedY = 0.0f;
                        CharFXPlayPlayer(296, playerNo);
                        coinBlockBash_PlayerMotSet(obj, 5);
                    } else if (work->btnB != 0) {
                        work->moveAngle = work->padAngle;
                        work->state = 5;
                        work->time = 0;
                        work->motTime = 20;
                        CharFXPlayPlayer(310, playerNo);
                        coinBlockBash_PlayerMotSet(obj, 4);
                        break;
                    }
                } else {
                    slot = -1;
                    if (work->btnA != 0) {
                        slot = 0;
                    } else if (work->btnB != 0) {
                        slot = 1;
                    }
                    if (slot >= 0) {
                        work->moveAngle = work->padAngle;
                        work->swingNo = slot;
                        work->motTime = coinBlockBash_SwingMotTbl[slot].time;
                        HuAudFXPlayPlayerChecked(626, playerNo);
                        coinBlockBash_PlayerMotSet(obj, coinBlockBash_SwingMotTbl[slot].motNo);
                        Hu3DMotionOverlayClear(obj->model[0]);
                        index = GwPlayer[obj->work[0]].character * 2 + slot;
                        coinBlockBash_HammerSwing.swingNo = slot;
                        coinBlockBash_HammerSwing.start = coinBlockBash_HammerTimes[index].start;
                        coinBlockBash_HammerSwing.end = coinBlockBash_HammerTimes[index].end;
                        work->swingTime = work->holdMot = -1;
                        break;
                    }
                }
            } else if (work->state == 4) {
                if (work->speedY < 0.0 && obj->trans.y < 100.0) {
                    coinBlockBash_PlayerMotSet(obj, 17);
                }
            } else if (work->state == 6) {
                if (obj->trans.y < 100.0 && work->time >= 16) {
                    coinBlockBash_PlayerMotSet(obj, 17);
                }
            }
            if (work->hammerF != 0) {
                work->padSpeed *= 0.7;
            }
            work->moveRate += (work->padSpeed - work->moveRate) * 0.25;
            if (work->padSpeed == 0.0 && work->moveRate < 0.05) {
                work->moveRate = 0.0f;
            }
            if (((work->flags & 4) || work->state == 4) && work->state != 2 && work->state != 3) {
                work->moveAngle = work->padAngle;
                speed = work->moveRate * MgSpeedMax * work->brake;
                move.x = -cosdf(work->moveAngle + 90.0) * speed;
                move.z = sindf(work->moveAngle + 90.0) * speed;
            }
            turn = work->padAngle - obj->rot.y;
            if (turn >= 0.0f) {
                if (turn > 180.0) {
                    turn -= 360.0;
                }
            } else if (turn < -180.0) {
                turn += 360.0;
            }
            turn = abs((s32) turn);
            if (work->flags & 4) {
                if (work->state != 2 && work->state != 3) {
                    work->state = 0;
                    work->flags |= 8;
                    anim = 0;
                    if (work->padSpeed > 0.1) {
                        anim = 3;
                        if (work->padSpeed < 0.5) {
                            anim = 1;
                        }
                    }
                    if (sqrtf(work->speedX * work->speedX + work->speedZ * work->speedZ) >= MgSpeedMax * 0.4 && work->hammerF == 0 && (anim == 0 || turn > 90.0)) {
                        work->state = 2;
                        work->flags &= ~8;
                        work->stateTime = 7;
                        anim = 12;
                        MgPlayerEffectPlay(obj, 4, obj->trans.x + sindf(obj->rot.y) * 0.8 * 100.0, obj->trans.y, obj->trans.z + cosdf(obj->rot.y) * 0.8 * 100.0, 0.0f, obj->rot.y + 180.0f);
                    }
                    if (anim == 3) {
                        if (work->runTime < 60) {
                            MgPlayerEffectPlay(obj, 3, obj->trans.x - sindf(obj->rot.y) * 0.2 * 100.0, obj->trans.y, obj->trans.z - cosdf(obj->rot.y) * 0.2 * 100.0, 0.0f, obj->rot.y);
                        }
                        work->runTime++;
                    } else {
                        work->runTime = 0;
                    }
                } else {
                    anim = work->motNo;
                    if (--work->stateTime == 0) {
                        work->state = 0;
                        work->moveAngle = work->padAngle = obj->rot.y;
                    } else if (work->state == 2) {
                        if (work->stateTime == 3 && turn > 90.0) {
                            work->state = 3;
                            anim = 13;
                            work->stateTime = 8;
                        }
                    } else {
                        obj->rot.y += 22.5;
                        if (obj->rot.y >= 360.0f) {
                            obj->rot.y -= 360.0f;
                        }
                    }
                }
                if (coinBlockBash_GameData.state == 2) {
                    work->state = 15;
                    work->time = 0;
                    work->stateTime = 0;
                    if (work->hammerF != 0) {
                        coinBlockBash_HammerDrop(obj);
                    }
                    anim = 0;
                }
                coinBlockBash_PlayerMotSet(obj, anim);
            }
            break;
        case 7:
            if (work->floatTime != 0) {
                work->floatTime--;
            }
            if (work->flags & 4) {
                MgPlayerEffectPlay(obj, 7, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
                MgPlayerEffectPlay(obj, 8, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
                CharFXPlay(335, charNo);
                omVibrate(playerNo, 10, 0, 10);
                move.y = 17.818182f;
                work->speedY = 0.0f;
                work->flags &= ~4;
                work->stateTime++;
                work->state = 0;
                work->motTime = 24;
                coinBlockBash_PlayerMotSet(obj, 16);
            }
            break;
        case 8:
            if (work->stateTime == 0) {
                work->flags |= 0x10;
                work->floatTime = 0;
                work->motTime = work->motTime >= 31;
                work->stateTime++;
                work->time = 0;
                work->speedX = work->speedY = work->speedZ = 0.0f;
                coinBlockBash_PlayerMotSet(obj, 0);
                HuAudFXPlayPlayerChecked(326, playerNo);
                omVibrate(playerNo, 2, 2, 20);
                if (work->hammerF != 0) {
                    coinBlockBash_HammerDrop(obj);
                }
            }
            work->safeTime = 30;
            if (coinBlockBash_PlayerFlatMain(obj, (PlayerFlatWork *) work, work->motTime) != 0) {
                work->flags &= ~0x10;
                work->state = 0;
                work->motTime = 0;
            }
            break;
        case 9:
            work->flags |= 0x10;
            work->safeTime = 74;
            work->motTime = 20;
            work->floatTime = 0;
            move.x = -(-cosdf(work->moveAngle + 90.0) * 0.5 * 100.0);
            move.z = -(sindf(work->moveAngle + 90.0) * 0.5 * 100.0);
            coinBlockBash_PlayerMotSet(obj, 8);
            HuAudFXPlayPlayerChecked(325, playerNo);
            omVibrate(playerNo, 2, 2, 20);
            work->flags &= ~8;
            work->state = 0;
            if (work->hammerF != 0) {
                coinBlockBash_HammerDrop(obj);
            }
            work->nextMot = 16;
            work->nextMotTime = 24;
            break;
        case 10:
            if (work->stateTime == 0) {
                work->flags |= 0x30;
                work->safeTime = 90;
                work->motTime = 60;
                coinBlockBash_PlayerMotSet(obj, 8);
                CharFXPlayPlayer(1119, playerNo);
                work->flags &= ~8;
                work->stateTime++;
                work->speedX = move.x = -(-cosdf(work->moveAngle + 90.0) * 0.5 * 100.0);
                work->speedZ = move.z = -(sindf(work->moveAngle + 90.0) * 0.5 * 100.0);
                if (work->hammerF != 0) {
                    coinBlockBash_HammerDrop(obj);
                }
                work->time = 0;
                work->floatTime = 0;
                omVibrate(playerNo, 30, 0, 30);
            }
            obj->rot.y -= 60.0;
            if (obj->rot.y < 0.0) {
                obj->rot.y += 360.0;
            }
            if (!(work->time & 1)) {
                delta.x = -90.0f;
                delta.y = delta.z = 0.0f;
                slot = 152 - work->time * 8;
                if (slot < 64) {
                    slot = 64;
                }
                coinBlockBash_EffectCreate(obj, 1, &pos, &delta, slot);
            }
            if (!(work->flags & 0x20)) {
                delta.x = delta.y = delta.z = 0.0f;
                coinBlockBash_EffectCreate(obj, 6, &pos, &delta, 0);
                coinBlockBash_PlayerMotSet(obj, 9);
                work->state = 0;
                work->motTime = 60;
                work->safeTime = 144;
                work->nextMot = 16;
                work->nextMotTime = 24;
            }
            break;
        case 15:
            if (work->stateTime == 0) {
                work->flags |= 8;
                work->moveAngle = 29.0f;
                work->speedX = work->speedY = work->speedZ = 0.0f;
                if (coinBlockBash_GameData.state == 3 && coinBlockBash_IslandF == 0) {
                    if (work->coinF != 0) {
                        coinBlockBash_PlayerMotSet(obj, 10);
                    } else {
                        coinBlockBash_PlayerMotSet(obj, 11);
                    }
                    work->stateTime++;
                    work->time = 0;
                }
            } else if (work->time >= 30) {
                coinBlockBash_Dummy(obj, 10, 11);
            }
            break;
        case 17:
            break;
    }
    if (work->flags & 8) {
        speed = work->moveAngle - obj->rot.y;
        if (speed >= 0.0f) {
            if (speed > 180.0) {
                speed -= 360.0;
            }
        } else if (speed < -180.0) {
            speed += 360.0;
        }
        speed = obj->rot.y + speed * 0.33;
        if (speed >= 360.0) {
            speed -= 360.0;
        } else if (speed < 0.0) {
            speed += 360.0;
        }
        obj->rot.y = speed;
    }
    if (work->floatTime == 0) {
        move.y += work->gravity;
    }
    delta.x = work->speedX + move.x;
    delta.y = work->speedY + move.y;
    delta.z = work->speedZ + move.z;
    result = coinBlockBash_MoveCheck(&pos, &delta, &pos, &delta, 1);
    slot = result;
    if (result & 1) {
        work->flags |= 4;
    }
    delta.x = pos.x - obj->trans.x;
    delta.y = pos.y - obj->trans.y;
    delta.z = pos.z - obj->trans.z;
    result = coinBlockBash_BlockHitCheck((PlayerHitWork *) work, &pos, &delta, &pos);
    if (work->state != 10) {
        work->speedX = pos.x - obj->trans.x;
        work->speedY = pos.y - obj->trans.y;
        work->speedZ = pos.z - obj->trans.z;
    } else {
        if (slot & 2) {
            work->speedX = -work->speedX;
        }
        work->speedY = pos.y - obj->trans.y;
        if (slot & 4) {
            work->speedZ = -work->speedZ;
        }
        if ((work->flags & 0x20) && work->time >= 9 && (slot & 6)) {
            work->flags &= ~0x20;
            work->speedX = work->speedZ = 0.0f;
        }
    }
    if (result > 0) {
        work->speedY = 0.0f;
    }
    if (!(work->flags & 0x20)) {
        if (delta.x == 0.0) {
            delta.x = pos.x - obj->trans.x;
        }
        if (delta.z == 0.0) {
            delta.z = pos.z - obj->trans.z;
        }
        if (coinBlockBash_PlayerPush(obj->work[0], &pos, delta.x, delta.y, delta.z) < 0) {
            work->speedY = 50.909092f;
            omVibrate(obj->work[0], 2, 3, 10);
        }
    }
    delta.x = delta.y = delta.z = 0.0f;
    coinBlockBash_MoveCheck(&pos, &delta, &pos, &delta, 1);
    work->move.x = move.x;
    work->move.y = move.y;
    work->move.z = move.z;
    obj->trans.x = pos.x;
    obj->trans.y = pos.y;
    obj->trans.z = pos.z;
    pos.y = coinBlockBash_FloorHeightGet(&pos);
    Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
    speed = 1.1 - (obj->trans.y - pos.y) / 1000.0;
    Hu3DModelScaleSet(obj->model[1], speed, 1.0f, speed);
    if (work->safeTime != 0) {
        work->safeTime--;
    }
    MgPlayerMotionUpdate(obj);
    MgPlayerEffectRewind(obj);
    work->btnA = work->btnZ = work->btnB = 0;
    if (++work->time >= 0x7800) {
        work->time -= 0x800;
    }
    if (coinBlockBash_HammerHold.playerNo == obj->work[0] && work->hammerF != 0 && work->swingNo >= 0 && work->swingTime >= 0) {
        coinBlockBash_HammerMtxGet(obj, work->path[work->swingNo][work->swingTime]);
    }
}

typedef struct { f32 unk_00[6]; } FlatScaleTbl;

// Returns 1 when the player has his normal size again.
s32 coinBlockBash_PlayerFlatMain(omObjData *obj, PlayerFlatWork *work, s16 longF) {
    FlatScaleTbl scales = { { 1.0f, 1.0f, 1.0f, 0.8f, 0.9f, 0.7f } };
    s32 done = 0;
    u16 time = work->time * 2;
    u16 start;
    u16 end;
    f32 base;
    f32 scale;
    f32 t;

    if (longF == 0) {
        start = 60;
        end = 106;
        base = 0.6f;
        scale = scales.unk_00[(u8) GwPlayer[obj->work[0]].character] * 1.4f;
    } else {
        start = 120;
        end = 166;
        base = 0.1f;
        scale = scales.unk_00[(u8) GwPlayer[obj->work[0]].character] * 1.6f;
    }
    if (time < end) {
        if (time <= start) {
            obj->scale.x = obj->scale.z = scale;
            obj->scale.y = base;
        } else if (time <= start + 10) {
            t = time - start;
            obj->scale.y = t * 0.05f + 0.2;
            obj->scale.x = obj->scale.z = 1.8 - t * 0.08f;
        } else if (time <= start + 20) {
            t = time - (start + 10);
            obj->scale.y = 0.9 - t * 0.05f;
            obj->scale.x = obj->scale.z = t * 0.05f + 1.0;
        } else if (time <= start + 30) {
            t = time - (start + 20);
            obj->scale.y = t * 0.05f + 0.7;
            obj->scale.x = obj->scale.z = 1.4 - t * 0.04f;
        } else if (time <= start + 38) {
            t = time - (start + 30);
            obj->scale.y = 1.3 - t * 0.1f;
            obj->scale.x = obj->scale.z = t * 0.02f + 1.0;
        } else {
            t = time - (start + 38);
            obj->scale.y = t * 0.1f + 0.3;
            obj->scale.x = obj->scale.z = 1.1 - t * 0.01f;
        }
    } else {
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        done = 1;
    }
    return done;
}

void coinBlockBash_StageInit(omObjData *arg0);

void coinBlockBash_StageCreate(void) {
    omObjData *obj = omAddObj(1, 2, 0, -1, coinBlockBash_StageInit);

    MgFloorObjs[MgFloorObjNum++] = obj;
}

// Shows the front wall when the camera is far enough away.
void coinBlockBash_StageMain(omObjData *obj) {
    if (coinBlockBash_GameData.state == 0 && coinBlockBash_GameData.time == 0x42) {
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    }
}

typedef struct {
    /* 0x00 */ s16 field;
    /* 0x02 */ u16 front;
} StageModel;

// Loads the models of the stage.
void coinBlockBash_StageInit(omObjData *obj) {
    obj->func_ptr = coinBlockBash_StageMain;
    ((StageModel *) obj->model)->field = ModelRead(0x270000, 0x99);
    ((StageModel *) obj->model)->front = ModelRead(0x270003, 0xBD);
}

void coinBlockBash_MtxVecMul(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

void coinBlockBash_VecNormalize(f32 *vec) {
    f32 length = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];

    length = sqrtf(length);
    if (length != 0.0f) {
        length = 1.0 / length;
        vec[0] = length * vec[0];
        vec[1] = length * vec[1];
        vec[2] = length * vec[2];
    }
}

f32 coinBlockBash_AngleGet(f32 x, f32 y) {
    f32 angle = atan2df(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

double fmod(double x, double y);

// Rotation in degrees from a matrix.
void coinBlockBash_MtxRotGet(Matrix4f mtx, Vec *rot) {
    f32 sinY;
    f32 cosY;

    rot->x = coinBlockBash_AngleGet(mtx[2][2], mtx[1][2]);
    rot->z = coinBlockBash_AngleGet(mtx[0][0], mtx[0][1]);
    sinY = -mtx[0][2];
    cosY = sqrtf(((1.0 - sinY * sinY) < 0 ? -(1.0 - sinY * sinY) : (1.0 - sinY * sinY)));
    if (rot->x > 90.0 && rot->x < 270.0 && rot->z > 90.0 && rot->z < 270.0) {
        rot->x = fmod(rot->x + 180.0, 360.0);
        rot->z = fmod(rot->z + 180.0, 360.0);
        cosY = -cosY;
    }
    rot->y = coinBlockBash_AngleGet(cosY, sinY);
}

void HuMtxRotAxisF(Matrix4f m, f32 angle, f32 x, f32 y, f32 z);

// Rotation in degrees from three axes.
void coinBlockBash_AxisRotGet(Vec *axisX, Vec *axisY, Vec *axisZ, Vec *rot) {
    f32 mtx[4][4];
    Vec vecs[3];

    vecs[0].x = axisX->x;
    vecs[0].y = axisX->y;
    vecs[0].z = axisX->z;
    coinBlockBash_VecNormalize(&vecs[0]);
    vecs[1].x = axisY->x;
    vecs[1].y = axisY->y;
    vecs[1].z = axisY->z;
    coinBlockBash_VecNormalize(&vecs[1]);
    vecs[2].x = axisZ->x;
    vecs[2].y = axisZ->y;
    vecs[2].z = axisZ->z;
    coinBlockBash_VecNormalize(&vecs[2]);
    rot->z = coinBlockBash_AngleGet(vecs[0].x, vecs[0].y);
    if (rot->z == 180.0 && vecs[1].y >= 0.0) {
        rot->z = 0.0f;
    }
    HuMtxRotAxisF(mtx, -rot->z, 0.0f, 0.0f, 1.0f);
    coinBlockBash_MtxVecMul(mtx, vecs[0].x, vecs[0].y, vecs[0].z, &vecs[0]);
    coinBlockBash_MtxVecMul(mtx, vecs[1].x, vecs[1].y, vecs[1].z, &vecs[1]);
    coinBlockBash_MtxVecMul(mtx, vecs[2].x, vecs[2].y, vecs[2].z, &vecs[2]);
    rot->y = coinBlockBash_AngleGet(vecs[0].x, -vecs[0].z);
    HuMtxRotAxisF(mtx, -rot->y, 0.0f, 1.0f, 0.0f);
    coinBlockBash_MtxVecMul(mtx, vecs[1].x, vecs[1].y, vecs[1].z, &vecs[1]);
    coinBlockBash_VecNormalize(&vecs[1]);
    rot->x = coinBlockBash_AngleGet(vecs[1].y, vecs[1].z);
}

// The floor is flat.
f32 coinBlockBash_FloorHeightGet(Vec *pos) {
    return -5.0f;
}

// 1 = on the floor, 2 = wall in x, 4 = wall in z.
s32 coinBlockBash_MoveCheck(Vec *pos, Vec *move, Vec *newPos, Vec *wallDir, s32 unused) {
    s32 result = 0;
    f32 height;

    newPos->x = pos->x + move->x;
    newPos->y = pos->y + move->y;
    newPos->z = pos->z + move->z;
    if (move->y <= 0.0) {
        height = coinBlockBash_FloorHeightGet(newPos);
        if (newPos->y <= height) {
            newPos->y = height;
            result = 1;
        }
    }
    wallDir->x = 0.0f;
    if (newPos->x <= -480.0) {
        newPos->x = -480.0f;
        wallDir->x = 1.0f;
        result |= 2;
    } else if (newPos->x >= 430.0) {
        newPos->x = 430.0f;
        wallDir->x = -1.0f;
        result |= 2;
    }
    wallDir->z = 0.0f;
    if (newPos->z <= -470.0) {
        newPos->z = -470.0f;
        wallDir->z = 1.0f;
        result |= 4;
    } else if (newPos->z >= 400.0 * 1.1) {
        newPos->z = 400.0 * 1.1;
        wallDir->z = -1.0f;
        result |= 4;
    }
    return result;
}

typedef struct ScreenCamera {
    Vec pos;
    Vec at;
    Vec up;
    char unk_24[0x1C];
    f32 fov;
    char unk_44[0x14];
    struct {
        s16 vscale[4];
        s16 vtrans[4];
    } viewports[4];
    char unk_98[0x460];
} ScreenCamera;
typedef struct {
               u8 vtxNum;
               s8 normal[3];
               s16 vtxNo[4];
               f32 texS[4];
               f32 texT[4];
               u8 vtxMatNo[4];
               s16 matNo;
               s16 texNo;
} HmfObjFace;
typedef struct {
               s16 matNo;
               s16 tpLvl;
               s16 faceNum;
               s16 unk06;
               s16 nameHash;
               s16 vtxStart;
               s16 vtxNum;
               u16 polyStart;
               u16 polyNum;
               char name[0x1C];
               u8 texNo;
               u8 sortNo;
               char unk30[0x12];
               s16 minX;
               s16 minY;
               s16 minZ;
               s16 maxX;
               s16 maxY;
               s16 maxZ;
               char unk4E[2];
               s32 attr;
               HmfObjFace* faces;
               void *linkHmf;
               s32 firstTex;
               s32 lastTex;
               Gfx *dl;
} LocalHmfObjData;
typedef struct HmfMotionCurve {
               u8 type;
               u8 axis;
               u8 interp;
               u8 attr;
               s16 flags;
               s16 unk06;
               u16 target;
               s16 timeIdx;
               s16 valueIdx;
               s16 count;
} HmfMotionCurve;
typedef struct {
               u8 trackNum;
               char unk01[1];
               s16 length;
               char unk04[4];
               HmfMotionCurve **tracks;
               u8 *trackTypes;
               s16 *times;
               f32 *values;
               s32 hookData;
} Hu3DMotionInfo;
typedef struct {
               s16 materialNo;
               s16 keyNum;
               s16 unk04;
               s16 length;
               u16 *times;
               u8 (*colors)[4];
} LocalHmfColorAnim;
typedef struct {
               s16 count;
               s16 attr;
               s16 length;
               f32 time;
               LocalHmfColorAnim entries[16];
} LocalHmfColorMotion;
typedef struct {
               u8 vtxNum;
               s16 vtxNo[4];
               f32 x;
               f32 y;
               f32 z;
} LocalHmfExplodeGroup;
typedef struct {
               char name[0x1C];
               u8 refCount;
               s16 numColors;
               s16 nameHash;
               struct LocalHmfData *file;
               u16 *img;
} LocalHmfPalette;
typedef struct {
               char name[0x1C];
               u8 fmt;
               u8 siz;
               u8 width;
               u8 height;
               s16 unk20;
               s16 paletteNo;
               u16 nameHash;
               s16 unk26;
               void *img;
               struct LocalHmfData *file;
               LocalHmfPalette *palette;
} LocalHmfTexEntry;
typedef struct {
               s16 childNum;
               Vec basePos;
               Vec baseRot;
               Vec baseScale;
               Vec pos;
               Vec rot;
               Vec scale;
               u8 posDirty;
               u8 rotDirty;
               u8 scaleDirty;
               s16 *children;
               struct LocalHmfData *hmf;
               f32 mtx[4][4];
} LocalHmfNodeData;
typedef struct {
               s16 objNo;
               s16 next;
               s16 child;
               Vec basePos;
               Vec baseRot;
               Vec baseScale;
               Vec pos;
               Vec rot;
               u8 posDirty;
               u8 rotDirty;
               struct LocalHmfData *hmf;
               f32 mtx[4][4];
} LocalHmfHierNode;
typedef struct {
    u8 type;
    u8 wrapS;
    u8 wrapT;
    s8 imgSeg;
    s8 palSeg;
    u8 color[4];
    u8 animNo;
    u8 unkA[2];
    LocalHmfTexEntry *tex;
} LocalHmfTexAttr;
typedef struct {
               u8 no;
               u8 lightR;
               u8 lightG;
               u8 lightB;
               u8 lightA;
               u8 ambR;
               u8 ambG;
               u8 ambB;
               u8 ambA;
               u8 hiliteCol[3];
               u8 attr;
               u8 tpLvl;
} LocalHmfMaterial;
typedef struct {
               s8 r;
               s8 g;
               s8 b;
               s8 stat;
               s8 dirX;
               s8 dirY;
               s8 dirZ;
               char unk07[1];
               Light light[1];
} HmfLightData;
typedef union HmfFloatBits {
    s32 word;
    f32 single;
} HmfFloatBits;
typedef struct {
    char name[0x1C];
    s16 vtxNum;
    s16 nameHash;
    s16 unk20;
    char unk22[2];
    f32 scale;
    s16 *vtxNo;
    s16 *pos;
    u8 *normal;
} HmfDispData;
typedef struct {
    char name[0x1C];
    s16 nameHash;
    char unk1E[2];
    HmfFloatBits x;
    HmfFloatBits y;
    HmfFloatBits z;
} HmfMapData;
typedef struct {
    s16 unk00;
    s16 frameNum;
    s16 *shapeNo;
} HmfMtnData;
typedef struct {
    s16 posNo;
    s16 atNo;
    s16 upNo;
    char unk06[2];
    Vec pos;
    Vec at;
    Vec up;
    s32 fov;
} HmfCameraData;
typedef struct {
               s16 count;
               s16 frame;
               s16 *pos;
               u8 *normal;
               u8 *flags;
} HmfVtxAnimWork;
typedef struct LocalHmfData {
               u8 sortNo;
               s8 layer;
               char primEnvCol[8];
               u8 drawnF;
               u8 linkNum;
               s8 drawNum;
               s16 memTag;
               s16 objNum;
               s16 texAttrNum;
               s16 srcVtxNum;
               s16 nodeNum;
               s16 vtxNum;
               s16 polyNum;
               s16 faceVtxNum;
               s16 matNum;
               s16 shapeNum;
               s16 shapeMtnNum;
               s16 pointNum;
               s16 unk26;
               s16 texAnimNum;
               u8 *file;
               u8 *fileEnd;
               u8 *chunks;
               u8 *gridData;
               Gfx **dispList;
               void* vtx;
               Vtx* vtxBuf[4];
               void* srcVtx;
               void *srcNrm;
               HmfVtxAnimWork *vtxAnmWork;
               s16 *vtxMap;
               LocalHmfObjData* objs;
               s16 hierNum;
               char unk6A[2];
               LocalHmfHierNode* hier;
               char unk70[0x14];
               LocalHmfNodeData* nodes;
               LocalHmfTexAttr* texAttrs;
               LocalHmfMaterial* materials;
               Hu3DMotionInfo* motion;
               Hu3DMotionInfo* nextMotion;
               Hu3DMotionInfo* layerMotion;
               LocalHmfColorMotion* colorMotion;
               void *reflectTex;
               f32 motionTime;
               f32 nextMotionTime;
               f32 blendRate;
               f32 layerMotionTime;
               LocalHmfExplodeGroup *explodeGroups;
               HmfDispData *shapes;
               HmfMtnData *shapeMotions;
               HmfCameraData *camera;
               HmfMapData *points;
               u8 *texAnimNo;
               Gfx ***objDl;
               HmfLightData *light;
               void (*rotApply)(f32 (*)[4], f32, f32, f32);
               void (*rotMake)(f32 (*)[4], f32, f32, f32);
               s32 hookData;
} LocalHmfData;
typedef struct {
               char unk00[4];
               f32 speed;
               f32 scale;
               f32 x;
               f32 y;
               f32 z;
               f32 dirX;
               f32 dirY;
               f32 dirZ;
               f32 velX;
               f32 velY;
               f32 velZ;
} HmfParticleData;
typedef struct {
               s16 objNo;
               s16 unk02;
               u16 flags;
               f32 dist;
               f32 distSpeed;
               f32 spread;
               f32 timer;
               void (*updateFunc)(s16);
               Vec origin;
               Vec verts[4];
               HmfParticleData *parts;
} HmfParticle;
typedef struct LocalHmfModel {
               s8 layer;
               u8 cameraMask;
               u8 motionNo;
               u8 motionAttr;
               u8 nextMotionNo;
               u8 nextMotionAttr;
               u8 layerMotionNo;
               s8 layerMotionAttr;
               u8 vtxAnmNo;
               u8 lodModelNo;
               u8 hookObjNo;
               s16 blendLength;
               s16 blendTime;
               s16 gridNo;
               char unk12[2];
               f32 lodDistance;
               s32 attr;
               Vec pos;
               Vec rot;
               Vec scale;
               f32 motionTime;
               f32 motionSpeed;
               f32 motionStart;
               f32 nextMotionTime;
               f32 nextMotionSpeed;
               f32 nextMotionStart;
               f32 layerMotionTime;
               f32 layerMotionSpeed;
               f32 layerMotionStart;
               LocalHmfData* hmf;
               LocalHmfData* hookHmf;
               LocalHmfData* lodHmf;
               void (*drawHook)(Gfx**, s32, s32);
               f32 mtx[4][4];
               HmfLightData *light;
               void *hookData;
               HmfParticle* particle;
} LocalHmfModel;
typedef void (*Hu3DCamModelHook)(void *view, struct LocalHmfModel *model);
// Position on the screen, and in [2] the size for this distance.
void coinBlockBash_ScreenPosGet(s16 camNo, Vec *pos, f32 *screenPos) {
    ScreenCamera *camera = &((ScreenCamera *)gCameraList)[camNo];
    f32 view[3];
    f32 mtx[4][4];
    f32 rate;
    f32 depth;

    HuGuLookAtF(mtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x,
                  camera->up.y, camera->up.z);
    coinBlockBash_MtxVecMul(mtx, pos->x, pos->y, pos->z, view);
    rate = sindf(camera->fov * 0.5);
    rate /= cosdf(camera->fov * 0.5);
    depth = rate * view[2];
    if (depth < 0.0f) {
        depth = -depth;
    }
    screenPos[0] = camera->viewports[Hu3DCamBufNo].vscale[0] / 4.0 * view[0] / depth * 0.75;
    screenPos[1] = camera->viewports[Hu3DCamBufNo].vscale[1] / 4.0 * -view[1] / depth;
    screenPos[2] = 400.0 / depth;
}
