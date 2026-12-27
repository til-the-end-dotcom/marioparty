// Setup functions for the minigame physics of 1130.c: player models, speeds, sizes, shapes of floors and walls. Mario Party 2: C8E0.c.

// The prototype in functions.us.h does not fit the definition, but other files only match with it.
#define MgPlayerSePlay2 func_80009624_header
#include "common.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/hmfman.h"
#include "game/mgitem.h"
#include "game/mgplayer_defs.h"
#include "99E0.h"
#undef MgPlayerSePlay2

void MgPlayerSubModelCreate(omObjData *obj, u16 index, s32 dataNum, s32 attr, f32 distance);
void Hu3DModelLodSet(s16 modelId, s16 nearId, f32 distance);

void MgPlayerAngleSet(omObjData *obj, f32 value);
f32 HuAngleWrap(f32 angle);

void MgPlayerModelDispSet(omObjData *obj, u8 index, u8 show);

void MgObjSpriteModelSet(omObjData *obj, s32 dataNum, s32 sprArg, s32 sprAttr);

void MgObjAnimModelSet(omObjData *obj, u8 index, s32 dataNum, s32 animFile, char *animName, s32 attr);
s16 HmfAnimRead(HmfData *hmf, s32 dataNum, const char *name);
void HmfAnimFlagSet(s16 player, u8 clearBits, u8 setBits);

void MgDummy(void);

s32 MgStickSmooth(omObjData *obj, s16 x, s16 z);

s16 MgStickRotateGet(s16 index, s16 limit, s8 x, s8 y);
extern u8 MgStickRotatePrevDir[];
extern s8 MgStickRotateIdleCnt[];
extern s8 MgStickRotateOut[];
extern u8 mgStickRotateStartDir[];
extern s16 MgStickRotateTimer[];
extern s16 MgStickRotateLastTime[];

void MgMtxRotVec(f32 mtx[4][4], Vec *vec);

void MgMtxMultVec(f32 mtx[4][4], Vec *v);

void MgMtxMultVecY(f32 mtx[4][4], Vec *vec);

void MgPlayerGrabEnd(omObjData *obj);
void Hu3DMotionOverlayClear(s16 modelId);

s32 HuVecNormalizeCheck(Vec *v);
f32 HuVecDot3F(Vec *a, Vec *b);

s32 MgAreaCheck(HmfObjData *area, Vec *pos);

s32 MgAreaCheckMargin(HmfObjData *area, Vec *pos, f32 margin);

void MgPlayerKnockbackPair(omObjData *a, omObjData *b);
void MgPlayerKnockback(MgPlayerData *, f32, f32);

void MgObjSpriteModelAdd(omObjData *obj, u8 index, s32 dataNum, s32 sprArg, s32 sprAttr);
void HmfSprAttrChange(s16 index, u8 arg1, u8 arg2);

void MgStickClamp(s16 *stickX, s16 *stickY);

void MgPlayerStumble(omObjData *obj, f32 x, f32 z);
int abs(int);
extern s8 ContStkY[];

extern s16 MgPlayerSeNo[];

void MgPlayerSePlay(MgPlayerData *work, s32 se);

s32 MgWallBumpCheck(s8 no);
extern omObjData *MgFloorObjs[];

void MgObjMtxInvGet(f32 (*mtx)[4], f32 (*inv)[4], Vec *pos, omObjData *obj);
void HuMtxInverseAffineF(f32 m[4][4], f32 out[4][4]);

void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name);

s32 MgPlayerIndexGet(s32 value);

void MgPlayerFallSpeedSet(omObjData *obj, f32 velY);
void MgPlayerHeightSet(omObjData *obj, f32 height);
void MgPlayerPunchReachSet(omObjData *obj, f32 reach);
void MgPlayerHitReachSet(omObjData *obj, f32 reach);

s32 mgPlayStatNext = 0;
u8 MgStageObjNo = 0;
u8 MgKnockbackF = 1;
s16 MgWallHitNum = 0;
u8 MgFloorNoCur = 255;
// 1: the shadow model of data file 0x20, 2 units above the floor
u8 MgShadowType = 0;
// 1: MgPlayerCreate uses MgPlayerModelCreate
u8 MgPlayerModelType = 0;
u8 MgDebugToggleF = 0;
f32 MgAccelDiv = 15.0f;
f32 MgFriction = 0.5f;
f32 MgJumpSpeed = 1.47f;
f32 MgGravity = 0.15f;
f32 MgAirStickDiv = 7.0f;
f32 MgTurnDiv = 30.0f;
f32 MgDebugRadius = 60.0f;
f32 MgDebugHeight = 20.0f;
f32 MgStickSpeedDiv = 3.3333333f;
f32 MgSpeedMax = 18.0f;
f32 MgSpeedRun = 13.5f;
f32 MgSpeedWalk = 9.0f;
f32 MgSpeedSlow = 4.5f;
f32 MgSpeedStop = 0.0f;
f32 MgFallTimeMax = 1.7f;
f32 mgAirSpeedScaleDef = 0.5f;
f32 MgFallSpeedStart = 0.147f;
s8 MgDebugMenuNo = 0;

s16 MgPlayerSeTbl[][14] = {
    { 275, 282, 289, 296, 303, 310, 317, 324, 325, 326, 328, 335, 352, 354 },
    { 276, 283, 290, 297, 304, 311, 318, 324, 325, 326, 329, 336, 352, 354 },
    { 277, 284, 291, 298, 305, 312, 319, 324, 325, 326, 330, 337, 352, 354 },
    { 278, 285, 292, 299, 306, 313, 320, 324, 325, 326, 331, 338, 352, 354 }
};

s32 D_800B8A14[3] = { 0, 0, 0 }; // Unused in the game.
// model of each character
s32 MgPlayerCharDataIdTbl[] = { 0x1009E, 0x2009E, 0x6009E, 0x3009E, 0x4009E, 0x5009E };
// texture animation of the face of each character
s32 MgPlayerCharAnimIdTbl[] = { 0x100A0, 0x200A0, 0x600A0, 0x300A0, 0x400A0, 0x500A0 };

// name of the texture that the animation replaces
char *MgPlayerCharTexNameTbl[] = {
    "ma_l_3_DEF",
    "luigi_lod_DEF",
    "pe_lod1a_DEF",
    "c003_400b_DEF",
    "wario_kao2_DEF",
    "donky_kao_3_DEF"
};

// Loads a character model and its first texture animation. A model other than the first one replaces it from this distance on.
void MgPlayerModelCreate(omObjData *obj, s32 index, s32 character, s32 attr, f32 distance) {
    u16 model;
    s32 no;
    void *anim;

    model = LoadFormFile(MgPlayerCharDataIdTbl[character], attr & ~0x11);
    no = index & 0xFFFF;
    obj->model[no] = model;
    anim = DataRead(MgPlayerCharAnimIdTbl[character]);
    HmfAnimCreate(HmfModelData[model & 0xFFFF].hmf, anim, 0, MgPlayerCharTexNameTbl[character]);
    DataClose(anim);
    Hu3DModelAttrChange(model, 1, 1);
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
    if (no != 0) {
        Hu3DModelLodSet(*obj->model, model, distance);
    }
}

// Loads a simpler model that replaces the first one from this distance on.
void MgPlayerSubModelCreate(omObjData *obj, u16 index, s32 dataNum, s32 attr, f32 distance) {
    s16 model = LoadFormFile(dataNum, attr);

    obj->model[index] = model;
    Hu3DModelLodSet(obj->model[0], model, distance);
}

// Sets the direction the player faces.
void MgPlayerAngleSet(omObjData *obj, f32 value) {
    MgPlayerData *work = obj->data;

    work->angle = HuAngleWrap(value);
}

// Sets the player's speed.
void MgPlayerSpeedSet(omObjData *obj, f32 speed) {
    ((MgPlayerData *) obj->data)->speed = speed;
}

// Sets the player's vertical speed. VEL_Y_GROUNDED: stands on the floor.
void MgPlayerFallSpeedSet(omObjData *obj, f32 velY) {
    ((MgPlayerData *) obj->data)->velY = velY;
}

// Sets a value of the player that nothing in this file or in 1130.c reads.
void MgPlayerUnk44Set(omObjData *obj, f32 value) {
    ((MgPlayerData *) obj->data)->unk44 = value;
}

// Sets how much this floor slows a player down.
void MgFloorSlowdownSet(omObjData *obj, f32 slowdown) {
    ((MgObjWork *) obj->data)->slowdown = slowdown;
}

// Sets how strongly this object tilts what stands on it.
void MgFloorTiltScaleSet(omObjData *obj, f32 scale) {
    ((MgObjWork *) obj->data)->tiltScale = scale;
}

// Sets the player's collision radius.
void MgPlayerRadiusSet(omObjData *obj, f32 radius) {
    ((MgPlayerData *) obj->data)->radius = radius;
}

// Sets the player's collision height.
void MgPlayerHeightSet(omObjData *obj, f32 height) {
    ((MgPlayerData *) obj->data)->height = height;
}

// Sets how far in front of the player a punch reaches.
void MgPlayerPunchReachSet(omObjData *obj, f32 reach) {
    ((MgPlayerData *) obj->data)->punchReach = reach;
}

// Sets the radius of the punch. MgPlayerPunchHitCheck does not read it, it always uses 30.
void MgPlayerHitReachSet(omObjData *obj, f32 reach) {
    ((MgPlayerData *) obj->data)->hitReach = reach;
}

// Sets collision flags on a floor or wall object. With MG_OBJ_NO_WALL the object is a flat floor at the height topY.
void MgObjFlagSet(omObjData *obj, s32 flags, f32 topY) {
    MgObjWork *work;

    work = obj->data;
    work->flags = flags | work->flags;
    if (flags & MG_OBJ_NO_WALL) {
        work->topY = topY;
    }
}

// Gives an object the shape of a room: players stay inside of the box (MgBoxCollide).
void MgObjBoxSet(omObjData *obj, f32 topY, f32 minX, f32 minZ, f32 maxX, f32 maxZ) {
    MgObjWork *work;

    work = obj->data;
    work->flags = work->flags | MG_OBJ_BOX;
    work->topY = topY;
    work->minX = minX;
    work->minZ = minZ;
    work->maxX = maxX;
    work->maxZ = maxZ;
}

// Gives an object the shape of a solid box: players stay outside (MgBoxWallCollide).
void MgObjBoxWallSet(omObjData *obj, f32 topY, f32 height, f32 minX, f32 minZ, f32 maxX, f32 maxZ) {
    MgObjWork *work;

    work = obj->data;
    work->flags = work->flags | MG_OBJ_BOX_WALL;
    work->topY = topY;
    work->height = height;
    work->minX = minX;
    work->minZ = minZ;
    work->maxX = maxX;
    work->maxZ = maxZ;
}

// Players hitting this object are not bounced back.
void MgObjNoBounceSet(omObjData *obj) {
    MgObjWork *work;

    work = obj->data;
    work->flags = work->flags | MG_OBJ_NO_BOUNCE;
}

// Players and items on this object tilt to match its slope.
void MgObjTiltStandSet(omObjData *obj) {
    MgObjWork *work;

    work = obj->data;
    work->flags = work->flags | MG_OBJ_TILT;
}

// Sets which object is the stage. It is tested first for floors and walls.
void MgStageObjSet(u16 no) {
    MgStageObjNo = no;
}

// Sets the player's collision flags for one object. Bit 0 turns collision off.
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value) {
    s8 *work = obj->data;

    work[index] = value;
}

// Shows or hides a model of the player.
void MgPlayerModelDispSet(omObjData *obj, u8 index, u8 show) {
    if (show == FALSE) {
        Hu3DModelAttrChange(obj->model[index], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrChange(obj->model[index], HU3D_ATTR_DISPOFF, 0);
    }
}

// FALSE if the object with this number has MG_OBJ_NO_BOUNCE, so that running into it does not bounce a player.
s32 MgWallBumpCheck(s8 no) {
    MgObjWork *work;
    s32 i;

    if (no < 0) {
        return FALSE;
    }
    for (i = 0; i < MgFloorObjNum; i++) {
        work = MgFloorObjs[i]->data;
        if (work->no == no) {
            if (work->flags & MG_OBJ_NO_BOUNCE) {
                return FALSE;
            }
            break;
        }
    }
    return TRUE;
}

// Makes the item's model from a sprite file.
void MgObjSpriteModelSet(omObjData *obj, s32 dataNum, s32 sprArg, s32 sprAttr) {
    MgItemWork *work = obj->data;

    work->sprModel = ReadImgPackand(dataNum, sprArg, sprAttr);
    obj->model[0] = HmfSprData[work->sprModel].model;
    HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
}

// Loads a model and replaces one of its textures with an animation.
void MgObjAnimModelSet(omObjData *obj, u8 index, s32 dataNum, s32 animFile, char *animName, s32 attr) {
    MgPlayerData *work = obj->data;
    HmfModel *model;
    u8 anim;

    obj->model[index] = ModelRead2(dataNum, attr);
    model = &HmfModelData[obj->model[index]];
    anim = HmfAnimRead(model->hmf, animFile, animName);
    work->spriteNos[index] = anim;
    Hu3DModelRemakeStatic(obj->model[index]);
    HmfAnimFlagSet(anim, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    HmfAnimFlagSet(anim, HMFANIM_ATTR_ONCE, HMFANIM_ATTR_ONCE);
    Hu3DModelScaleSet(obj->model[index], 2.0f, 2.0f, 2.0f);
}

// Adds a sprite model in one model slot.
void MgObjSpriteModelAdd(omObjData *obj, u8 index, s32 dataNum, s32 sprArg, s32 sprAttr) {
    MgPlayerData *work = obj->data;
    u8 spr = ReadImgPackand(dataNum, sprArg, sprAttr);

    obj->model[index] = HmfSprData[spr].model;
    work->spriteNos[index] = spr;
    HmfModelObjAttrSet(HmfSprData[spr].model, 0x70000000, 0x70000000);
    HmfSprAttrChange(spr, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
}

// Sets an object's position.
void MgObjTransSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

// Sets an object's rotation.
void MgObjRotSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->rot.x = x;
    obj->rot.y = y;
    obj->rot.z = z;
}

// Sets an object's scale.
void MgObjScaleSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
}

// The next state is 0: before the start.
void MgPlayStatInitSet(void) {
    mgPlayStatNext = 0;
}

// The next state is 2: the game is over.
void MgPlayStatFinishSet(void) {
    mgPlayStatNext = 2;
}

// The next state is 3: the overlay ends.
void MgPlayStatExitSet(void) {
    mgPlayStatNext = 3;
}

// The next state is 1: the play starts.
void MgPlayStatGameSet(void) {
    mgPlayStatNext = 1;
}

// Puts the next state into effect.
void MgPlayStatUpdate(void) {
    mgPlayStat = mgPlayStatNext;
}

// Number of the floor object whose second byte equals value, else the stage object. The comparison looks like a mistake in the game: it reads the object, not its work.
s32 MgPlayerIndexGet(s32 value) {
    s32 i;

    for (i = 0; i < MgFloorObjNum; i++) {
        // the byte behind the object
        if (*(u8 *)(MgFloorObjs[i] + 1) == value) {
            return i;
        }
    }
    return MgStageObjNo;
}

// Does nothing. Unused in the game.
void MgDummy(void) {
    u8 dummy;

    memset(&dummy, 0, sizeof(dummy));
}

// Sets the default gravity, speeds and limits.
void MgPhysicsInit(void) {
    MgAccelDiv = 15.0f;
    MgFriction = 0.5f;
    MgJumpSpeed = 1.47f;
    MgGravity = 0.15f;
    MgAirStickDiv = 7.0f;
    MgTurnDiv = 30.0f;
    mgAirSpeedScaleDef = 0.5f;
    MgStickSpeedDiv = 3.3333333f;
    MgSpeedMax = 18.0f;
    MgSpeedRun = 13.5f;
    MgSpeedWalk = 9.0f;
    MgSpeedSlow = 4.5f;
    MgSpeedStop = 0;
    MgFallTimeMax = 1.7f;
    MgFallSpeedStart = 0.147f;
    MgKnockbackF = 1;
    MgPlayerModelType = 0;
}

// Chooses how MgPlayerCreate loads the model. 1 uses MgPlayerModelCreate.
void MgPlayerModelTypeSet(s32 type) {
    MgPlayerModelType = type;
}

// Chooses the shadow type used by new players.
void MgShadowTypeSet(s32 type) {
    MgShadowType = type;
}

// Plays a sound of the player, unless it was also the last one.
void MgPlayerSePlay2(MgPlayerData *work, s32 se) {
    u16 id = MgPlayerSeTbl[work->playerNo][se];

    if (work->soundState != se) {
        work->soundNo = HuAudFXPlayPlayerChecked(id, work->playerNo);
        work->soundState = se;
        MgPlayerSeNo[work->playerNo] = id;
    }
}

// Plays a sound of the player, also if it was the last one.
void MgPlayerSePlay(MgPlayerData *work, s32 se) {
    s8 player = work->playerNo;
    s16 id = MgPlayerSeTbl[player][se];

    work->soundNo = HuAudFXPlayPlayerChecked(id, player);
    work->soundState = se;
    MgPlayerSeNo[work->playerNo] = id;
}

// Stops the last sound of every player.
void MgSeStopAll(void) {
    s32 i;

    for (i = 0; i < MgPlayerNum; i++) {
        MgPlayerData *work = MgPlayerObjs[i]->data;

        HuAudFXStop(work->soundNo);
    }
}

void MgModelVtxBufCopy(s16 model);

// Allocates and sets up a player object.
void MgPlayerCreate(omObjData *obj, s32 dataNum, s32 dataAttr, u16 playerNo, s32 attr, s32 shadowAttr) {
    MgPlayerData *player;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    player = obj->data;
    player->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), 0x7918);
    if (MgPlayerModelType == 1) {
        MgPlayerModelCreate(obj, 0, GwPlayer[playerNo].character, attr, 1000.0f);
    } else {
        obj->model[0] = LoadFormFile(dataNum | dataAttr, attr);
    }
    obj->model[1] = ModelRead2((MgShadowType == 0) ? 6 : 0x20, shadowAttr);
    MgModelVtxBufCopy(obj->model[1]);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        player->motions[i].attr = 0;
        player->motions[i].loopStart = 0;
    }
    player->padNo = GwPlayer[playerNo].port;
    obj->func_ptr = MgPlayerMain;
    player->motionLockF = 0;
    player->speedScale = 1.0f;
    player->loopCount = 0xFFFF;
    player->airSpeedScale = 0.5f;
    player->throwScale = 1.0f;
    player->cameraYaw = 0.0f;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerHitReachSet(obj, 30.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    player->tiltX = player->tiltY = player->tiltZ = 0.0f;
    player->playerNo = playerNo;
    player->hitPlayerNo = -1;
    player->soundState = -1;
    switch ((u32) dataNum >> 16) {
        case 5:
            player->squashScale = 0.7f;
            break;
        case 3:
            player->squashScale = 0.9f;
            break;
        case 4:
            player->squashScale = 0.8f;
            break;
        default:
            player->squashScale = 1.0f;
            break;
    }
    i = GwPlayer[playerNo].character + 1;
    MgPlayerSeTbl[player->playerNo][0] = i + 0x112;
    MgPlayerSeTbl[player->playerNo][1] = i + 0x119;
    MgPlayerSeTbl[player->playerNo][2] = i + 0x120;
    MgPlayerSeTbl[player->playerNo][3] = i + 0x127;
    MgPlayerSeTbl[player->playerNo][4] = i + 0x12E;
    MgPlayerSeTbl[player->playerNo][5] = i + 0x135;
    MgPlayerSeTbl[player->playerNo][6] = i + 0x13C;
    MgPlayerSeTbl[player->playerNo][7] = 0x144;
    MgPlayerSeTbl[player->playerNo][8] = 0x145;
    MgPlayerSeTbl[player->playerNo][9] = 0x146;
    MgPlayerSeTbl[player->playerNo][10] = i + 0x147;
    MgPlayerSeTbl[player->playerNo][11] = i + 0x14E;
    MgPlayerSeTbl[player->playerNo][12] = 0x160;
    MgPlayerSeTbl[player->playerNo][13] = 0x162;
}

// Averages the stick over the last 6 frames.
s32 MgStickSmooth(omObjData *obj, s16 x, s16 z) {
    MgPlayerData *work = obj->data;
    s32 sumX;
    s16 sumZ;
    u8 i;

    sumX = (x << 16) | (z & 0xFFFF);
    work->stickHistory[work->stickHistoryNo++] = sumX;
    if (work->stickHistoryNo >= 6) {
        work->stickHistoryNo = 0;
    }
    sumZ = 0;
    sumX = 0;
    for (i = 0; i < 6; i++) {
        sumX += work->stickHistory[i] >> 16;
        sumZ += work->stickHistory[i];
    }
    sumX <<= 16;
    x = (sumX >> 16) / 6;
    sumZ /= 6;
    return (x << 16) | (sumZ & 0xFFFF);
}

// Limits the stick to a radius of 60.
void MgStickClamp(s16 *stickX, s16 *stickY) {
    f32 x = *stickX;
    f32 y = *stickY;
    Vec dir;

    if (kmc_sqrtf(x * x + y * y) > 60.0f) {
        dir.x = x;
        dir.y = 0.0f;
        dir.z = y;
        HuVecNormalizeCheck(&dir);
        *stickX = dir.x * 60.0f;
        *stickY = dir.z * 60.0f;
    }
}

// Clears the stick history.
void MgStickSmoothReset(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 i;

    for (i = 0; i < 6; i++) {
        work->stickHistory[i] = 0;
    }
}

// Detects the stick being turned around. Returns the direction of the turn, 1 or -1, doubled at times, or 0 if the stick is not turning.
s16 MgStickRotateGet(s16 index, s16 limit, s8 x, s8 y) {
    s16 scale = 1;
    s16 dir;
    s16 diff;
    s8 sign;

    if (x == 0 && y == 0) {
        return 0;
    }
    dir = atan2df(y, x);
    if (dir < 0) {
        dir += 360;
    }
    dir /= 90;
    if (dir == MgStickRotatePrevDir[index]) {
        if (++MgStickRotateIdleCnt[index] > limit) {
            MgStickRotateIdleCnt[index] = limit;
            MgStickRotateOut[index] = 0;
            mgStickRotateStartDir[index] = dir;
            MgStickRotateTimer[index] = 0;
            return 0;
        }
        MgStickRotateTimer[index]++;
        return MgStickRotateOut[index];
    }
    MgStickRotateTimer[index]++;
    MgStickRotateIdleCnt[index] = 0;
    if (mgStickRotateStartDir[index] == dir) {
        scale = 2;
        MgStickRotateLastTime[index] = MgStickRotateTimer[index];
        MgStickRotateTimer[index] = 0;
    }
    diff = dir - MgStickRotatePrevDir[index];
    if ((diff < 0 ? -diff : diff) == 3) {
        diff = -diff;
    }
    sign = diff < 0 ? -1 : 1;
    if (sign != 0 && sign != MgStickRotateOut[index]) {
        MgStickRotateOut[index] = sign;
        MgStickRotatePrevDir[index] = dir;
        MgStickRotateIdleCnt[index] = 0;
        mgStickRotateStartDir[index] = dir;
        MgStickRotateTimer[index] = 0;
        return 0;
    }
    MgStickRotateTimer[index]++;
    if (((MgStickRotatePrevDir[index] + MgStickRotateOut[index]) & 3) == dir) {
        MgStickRotatePrevDir[index] = dir;
        return MgStickRotateOut[index] * scale;
    }
    MgStickRotateOut[index] = sign;
    MgStickRotatePrevDir[index] = dir;
    MgStickRotateIdleCnt[index] = 0;
    MgStickRotateTimer[index] = 0;
    return 0;
}

// Gets the object's matrix and inverse, and moves pos into the object's own space.
void MgObjMtxInvGet(f32 (*mtx)[4], f32 (*inv)[4], Vec *pos, omObjData *obj) {
    f32 rotX = obj->rot.x;
    f32 rotY = obj->rot.y;
    f32 rotZ = obj->rot.z;
    f32 transX = obj->trans.x;
    f32 transY = obj->trans.y;
    f32 transZ = obj->trans.z;
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    if (transX != 0.0f || transY != 0.0f || transZ != 0.0f) {
        HuMtxTransF(mtx, transX, transY, transZ);
    } else {
        HuMtxIdentF(mtx);
    }
    if (rotX != 0.0f || rotY != 0.0f || rotZ != 0.0f) {
        MtxRotate(mtx, rotX, rotY, rotZ);
    }
    HuMtxInverseAffineF(mtx, inv);
    pos->x = x * inv[0][0] + y * inv[1][0] + z * inv[2][0] + inv[3][0];
    pos->y = x * inv[0][1] + y * inv[1][1] + z * inv[2][1] + inv[3][1];
    pos->z = x * inv[0][2] + y * inv[1][2] + z * inv[2][2] + inv[3][2];
}

// Rotates a vector by a matrix.
void MgMtxRotVec(f32 mtx[4][4], Vec *vec) {
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;

    vec->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    vec->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    vec->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

// Transforms a point by a matrix.
void MgMtxMultVec(f32 mtx[4][4], Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    v->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    v->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    v->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

// Computes only the Y of the transformed point.
void MgMtxMultVecY(f32 mtx[4][4], Vec *vec) {
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;

    vec->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
}

// Throws what the player is holding.
void MgPlayerThrow(omObjData *obj, f32 speed) {
    u16 flags;
    MgItemWork *itemWork;
    omObjData *item;
    MgPlayerData *player;

    player = obj->data;
    flags = player->stateFlags;
    if (flags & MG_PLAYER_HOLD) {
        item = player->holdObj;
        itemWork = item->data;
        player->stateFlags = flags & 0xFEDF; // no longer MG_PLAYER_HOLD
        itemWork->flags = itemWork->flags & 0xFFDF; // no longer MG_ITEM_HELD
        Hu3DModelAttrChange(*item->model, 0x4000, 0);
        Hu3DMotionOverlayClear(*obj->model);
        itemWork->velY = -MgJumpSpeed * 0.8f;
        itemWork->rotY = player->angle;
        itemWork->speed = speed;
        itemWork->holder = 0;
        item->trans.x = obj->trans.x;
        item->trans.y = player->height + itemWork->radius + obj->trans.y;
        item->trans.z = obj->trans.z;
        player->holdObj = NULL;
        player->speedScale = 1.0f;
    }
}

// Picks up an object that can be carried, if the player's hands are free.
s32 MgPlayerGrab(omObjData *obj, omObjData *other) {
    MgPlayerData *work = obj->data;
    MgItemWork *item = other->data;

    if (!(item->flags & MG_ITEM_CARRY)) {
        return FALSE;
    }
    if (item->flags & MG_ITEM_HELD) {
        return FALSE;
    }
    if (work->stateFlags & MG_PLAYER_HOLD) {
        return FALSE;
    }
    work->stateFlags |= MG_PLAYER_HOLD | MG_PLAYER_HOLD_MOTION;
    item->flags |= MG_ITEM_HELD;
    work->holdObj = other;
    item->holder = obj;
    Hu3DModelHookSet(other->model[0], obj->model[0], "item_hook");
    Hu3DModelAttrChange(other->model[0], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    work->speedScale = item->slip;
    return TRUE;
}

// Ends the motion of carrying something, which plays on top of the others.
void MgPlayerGrabEnd(omObjData *obj) {
    MgPlayerData *data = obj->data;

    Hu3DMotionOverlayClear(obj->model[0]);
    data->stateFlags &= ~MG_PLAYER_HOLD_MOTION;
}

// Dot product of two flat directions.
f32 MgDirDot(f32 ax, f32 az, f32 bx, f32 bz) {
    Vec a;
    Vec b;

    a.x = ax;
    a.y = 0.0f;
    a.z = az;
    HuVecNormalizeCheck(&a);
    b.x = bx;
    b.y = 0.0f;
    b.z = bz;
    HuVecNormalizeCheck(&b);
    return HuVecDot3F(&b, &a);
}

// Tests whether a point is inside a rectangle.
s32 MgAreaCheck(HmfObjData *area, Vec *pos) {
    f32 minX = area->minX;
    f32 minZ = area->minZ;
    f32 maxX = area->maxX;
    f32 maxZ = area->maxZ;

    if (minX <= pos->x && minZ <= pos->z && pos->x <= maxX && pos->z <= maxZ) {
        return 1;
    }
    return 0;
}

// Tests whether a point is inside a rectangle that is wider by a margin.
s32 MgAreaCheckMargin(HmfObjData *area, Vec *pos, f32 margin) {
    f32 maxX, minX;
    f32 maxZ, minZ;
    f32 x = pos->x;
    f32 z = pos->z;

    minX = area->minX - margin;
    minZ = area->minZ - margin;
    maxX = area->maxX + margin;
    maxZ = area->maxZ + margin;

    if ((minX <= x) & (minZ <= z)) {
        if ((x <= maxX) & (z <= maxZ)) {
            return 1;
        }
    }
    return 0;
}

// Tests whether a point is above a box wall. 1 for every other shape.
s32 MgPlayerAreaCheck(Vec *pos, MgObjWork *work) {
    s32 result;
    f32 x;
    f32 z;

    if (!(work->flags & MG_OBJ_BOX_WALL) || ((x = pos->x, z = pos->z, result = 0, (work->minX <= x)) && (x <= work->maxX) && (work->minZ <= z) && (z <= work->maxZ))) {
        result = 1;
    }
    return result;
}

// Makes a player stumble: a small jump, moving the way the stick points, or else away from the hit at (x, z).
void MgPlayerStumble(omObjData *obj, f32 x, f32 z) {
    MgPlayerData *work = obj->data;
    s16 stickX;
    s16 stickY;
    s32 stick;
    f32 dirX;

    if (work->actionFlags & MG_STATE_HIPDROP) {
        work->airSpeedScale = 0.7f;
    } else {
        work->airSpeedScale = 0.6f;
    }
    MgPlayerMotionSet(obj, MG_MOTION_JUMP);
    if (abs(ContStkX[work->padNo]) > 8 || abs(ContStkY[work->padNo]) > 8) {
        stickX = ContStkX[work->padNo];
        stickY = ContStkY[work->padNo];
        if (stickX > 60) {
            stickX = 60;
        }
        if (stickY > 60) {
            stickY = 60;
        }
        if (stickX < -60) {
            stickX = -60;
        }
        if (stickY < -60) {
            stickY = -60;
        }
        MgStickClamp(&stickX, &stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        stick = MgStickSmooth(obj, stickX, stickY);
        stickX = stick >> 16;
        stickY = stick;
        work->angle = atan2df(stickX, -stickY) + work->cameraYaw;
        work->speed = MgSpeedMax;
    } else {
        dirX = sindf(work->angle);
        if (MgDirDot(dirX, cosdf(work->angle), x, z) < 0.0f) {
            work->speed = MgSpeedMax;
        } else {
            work->speed = -MgSpeedMax;
        }
    }
    work->velY = -MgJumpSpeed * 0.9f;
    work->stateFlags |= MG_PLAYER_STUMBLE;
}

// Knocks a player forward or back from the hit side.
void MgPlayerKnockback(MgPlayerData *work, f32 x, f32 z) {
    if (MgDirDot(sindf(work->angle), cosdf(work->angle), x, z) >= 0.0f) {
        work->speed = MgSpeedRun;
    } else {
        work->speed = -MgSpeedRun;
    }
    work->stateFlags |= MG_PLAYER_STUMBLE;
    MgPlayerSePlay2(work, MG_SE_BUMP);
}

// Knocks two players away from each other.
void MgPlayerKnockbackPair(omObjData *a, omObjData *b) {
    void *bData = b->data;

    MgPlayerKnockback(a->data, a->trans.x - b->trans.x, a->trans.z - b->trans.z);
    MgPlayerKnockback(bData, b->trans.x - a->trans.x, b->trans.z - a->trans.z);
}
