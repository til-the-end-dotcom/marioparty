// Box Mountain Mayhem: the Whomp Blocks, and loading the coins that they drop.
#include "common.h"
#include "BoxMountainMayhem.h"

s32 boxMountainMayhem_LastHit = 0;

// Adds the objects of the four Whomp Blocks.
void boxMountainMayhem_WhompCreate(void) {
    s32 i;

    boxMountainMayhem_WhompModel = -1;
    for (i = 0; i < 4; i++) {
        boxMountainMayhem_WhompObjs[i] = omAddObj(8, 3, 0, -1, boxMountainMayhem_WhompInit);
        omSetStatBit(boxMountainMayhem_WhompObjs[i], 0xA0);
    }
}

// Loads a Whomp Block.
void boxMountainMayhem_WhompInit(omObjData *obj) {
    WhompWork *work;
    WhompData *whomp;
    s16 modelId;

    obj->data = HuMemAllocTag(0x6C, 0x7918);
    memset(obj->data, 0, 0x6C);
    work = obj->data;
    work->whomp = HuMemAllocTag(0x30, 0x7918);
    memset(work->whomp, 0, 0x30);
    whomp = work->whomp;
    modelId = LoadFormFile(0x290001, 0x689);
    boxMountainMayhem_WhompModel = modelId;
    obj->model[0] = modelId;
    HmfModelObjAttrSet(modelId, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(modelId);
    Hu3DModelVtxBufferCopy(modelId);
    if (boxMountainMayhem_ShadowModel < 0) {
        boxMountainMayhem_ShadowModel = ModelRead2(6, 0x689);
        modelId = boxMountainMayhem_ShadowModel;
    } else {
        modelId = Hu3DModelLink(boxMountainMayhem_ShadowModel);
    }
    obj->model[1] = modelId;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->trans.z = rand8() & 0x3F;
    obj->trans.x = obj->trans.z;
    obj->work[0] = 0;
    obj->work[1] = 0;
    work->state = 0;
    work->speed = 10.0f;
    work->radius = 35.0f;
    work->height = 50.0f;
    whomp->velY = 200.0f;
    whomp->gravity = -24.0f;
    whomp->explodeProgress = 0.0f;
    whomp->explodeScale = 1.0f;
    work->unk_44 = 0.1f;
    work->timer = 0;
    work->resetTimer = 0;
    work->stateFlags = 0;
    MgPlayerModelDispSet((s32) obj, 0, 0);
    MgPlayerModelDispSet((s32) obj, 1, 0);
    obj->func_ptr = boxMountainMayhem_WhompMain;
}

// Moves a Whomp Block and the player that it pushes; both stay inside the stage.
void boxMountainMayhem_WhompMove(omObjData *obj, WhompWork *work, WhompData *whomp) {
    omObjData *player;
    f32 radius;
    f32 x;
    f32 y;
    f32 z;
    f32 playerX;
    f32 playerY;
    f32 playerZ;
    f32 floor;
    s16 no;

    floor = 0.0f;
    x = obj->trans.x;
    y = obj->trans.y;
    z = obj->trans.z;
    player = whomp->player;
    radius = ((f32 *) player->data)[0x12];
    y += whomp->velY;
    if (y < floor) {
        y = floor;
        whomp->velY = 0.0f - whomp->velY;
        whomp->velX = 0.0f - whomp->velX;
        whomp->velZ = 0.0f - whomp->velZ;
        work->timer = 0;
    }
    whomp->velY += whomp->gravity;
    x += whomp->velX;
    z += whomp->velZ;
    playerX = x - whomp->offsetX;
    playerY = y - whomp->offsetY;
    playerZ = z - whomp->offsetZ;
    if (playerY < 0.0f) {
        playerY = 0.0f;
        whomp->offsetY = playerY - y;
    }
    if (playerX < (radius + -350.0f)) {
        playerX = radius + -350.0f;
        whomp->velX = 0.0f - whomp->velX;
    }
    if (playerZ > (350.0f - radius)) {
        playerZ = 350.0f - radius;
        whomp->velZ = 0.0f - whomp->velZ;
    }
    if (playerX > (750.0f - radius)) {
        playerX = 750.0f - radius;
        whomp->velX = 0.0f - whomp->velX;
    }
    if (playerZ < (radius + -750.0f)) {
        playerZ = radius + -750.0f;
        whomp->velZ = 0.0f - whomp->velZ;
    }
    x = playerX + whomp->offsetX;
    y = playerY + whomp->offsetY;
    z = playerZ + whomp->offsetZ;
    if (x > 600.0f) {
        x = 600.0f;
        whomp->velX = 0.0f - whomp->velX;
    }
    if (z < -600.0f) {
        z = -600.0f;
        whomp->velZ = 0.0f - whomp->velZ;
    }
    no = obj->model[1];
    if ((no != 0) & (floor != -10000.0f)) {
        Hu3DModelPosSet(no, x, floor, z);
        if (fabs(y - floor) < 50.0) {
            Hu3DModelScaleSet(no, 1.0f, 1.0f, 1.0f);
        } else {
            Hu3DModelScaleSet(no, 0.9f, 0.9f, 0.9f);
        }
    }
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    player->trans.x = playerX;
    player->trans.y = playerY;
    player->trans.z = playerZ;
}

// Throws a number of coins into all directions.
void boxMountainMayhem_CoinDrop(f32 x, f32 y, f32 z, s32 num) {
    Vec pos;
    f32 angle;
    s32 n;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    while (num != 0) {
        n = boxMountainMayhem_Random() % 360;
        angle = n;
        if (boxMountainMayhem_CoinUsedNum < 0xC) {
            boxMountainMayhem_CoinStart(boxMountainMayhem_CoinObjs[boxMountainMayhem_CoinUsedNum++], &pos, angle);
        }
        num--;
    }
}

// Chooses where a Whomp Block lands: by chance, but not where another one lands.
void boxMountainMayhem_WhompJumpSet(omObjData *obj) {
    WhompWork *work;
    WhompData *whomp;
    WhompWork *otherWork;
    WhompData *otherWhomp;
    omObjData *other;
    f32 size;
    f32 angle;
    f32 x;
    f32 z;
    f32 diff;
    f32 dx;
    f32 dz;
    s32 i;
    s32 tries;
    s32 isNearX;
    s32 isNearZ;
    s32 no;

    work = obj->data;
    whomp = work->whomp;
    size = ((f32 *) whomp->player->data)[0x12];
    size *= 2.0f;
    tries = 0x80;
    do {
        no = boxMountainMayhem_Random() % 240;
        no += 0x3C;
        angle = no / 4.0f;
        dx = cosdf(angle);
        dx *= 950.0f;
        dz = sindf(angle);
        dz *= 950.0f;
        x = 750.0f - dx;
        z = dz + -750.0f;
        for (i = 0; i < 4; i++) {
            other = boxMountainMayhem_WhompObjs[i];
            if (other != NULL) {
                otherWork = other->data;
                if (otherWork->state != 0) {
                    otherWhomp = otherWork->whomp;
                    diff = otherWhomp->targetX - x;
                    dx = fabsf(diff);
                    diff = otherWhomp->targetZ - z;
                    dz = fabsf(diff);
                    isNearX = dx < size;
                    isNearZ = dz < size;
                    if (isNearX & isNearZ) {
                        break;
                    }
                }
            }
        }
        tries--;
    } while ((isNearX = (i < 4)) & (isNearZ = (tries != 0)));
    whomp->targetX = x;
    whomp->targetZ = z;
    x += whomp->offsetX;
    z += whomp->offsetZ;
    whomp->velY = 165.0f;
    whomp->gravity = -33.0f;
    work->timer = 0xE;
    dx = x - obj->trans.x;
    dz = z - obj->trans.z;
    whomp->velX = dx / 10.0f;
    whomp->velZ = dz / 10.0f;
}

// Runs a Whomp Block: it jumps with the player, breaks and drops its coins.
void boxMountainMayhem_WhompMain(omObjData *obj) {
    WhompWork *work;
    WhompData *whomp;
    omObjData *player;
    s32 resetTimer;
    u8 coinNum;

    work = obj->data;
    whomp = work->whomp;
    if (((omPauseChk()) + omAllPauseF) != 0) {
        if (work->state == 2) {
            Hu3DModelExplodeSet(obj->model[0], whomp->explodeProgress, whomp->explodeScale, 1);
        }
    } else {
        if (work->state == 1) {
            boxMountainMayhem_WhompJumpSet(obj);
            work->resetTimer = 3;
            obj->rot.y = work->angle;
            Hu3DModelExplodeSet(obj->model[0], 0.0f, 1.0f, 1);
            MgPlayerModelDispSet((s32) obj, 0, 1);
            MgPlayerModelDispSet((s32) obj, 1, 1);
            work->state = 3;
        } else if (work->state == 2) {
            if (obj->work[1] != 0) {
                obj->work[1]--;
                Hu3DModelExplodeSet(obj->model[0], whomp->explodeProgress, whomp->explodeScale, 1);
                whomp->explodeProgress += 0.125f;
                whomp->explodeScale += 0.6f;
            } else {
                MgPlayerModelDispSet((s32) obj, 0, 0);
                Hu3DModelExplodeSet(obj->model[0], 0.0f, 1.0f, 1);
                work->state = 0;
            }
        }
        if (work->state >= 3) {
            resetTimer = work->resetTimer;
            if (resetTimer != 0) {
                work->resetTimer = resetTimer - 1;
                Hu3DModelExplodeSet(obj->model[0], 0.0f, 1.0f, 1);
            }
            if (work->timer != 0) {
                work->timer--;
            } else {
                MgPlayerModelDispSet((s32) obj, 1, 0);
                player = whomp->player;
                player->work[2] = 0;
                coinNum = obj->work[0];
                if (coinNum != 0) {
                    boxMountainMayhem_CoinDrop(obj->trans.x, obj->trans.y, obj->trans.z, coinNum);
                }
                work->state = 2;
                obj->work[1] = 7;
                HuAudFXPlayPlayerChecked(0x284, ((s8 *) player->data)[0x58]);
                return;
            }
            boxMountainMayhem_WhompMove(obj, work, whomp);
        }
    }
}

typedef struct WhompStartWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x14];
    /* 0x54 */ s8 state;
} WhompStartWork;

typedef struct WhompStartData {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ f32 offsetX;
    /* 0x20 */ f32 offsetY;
    /* 0x24 */ f32 offsetZ;
    /* 0x28 */ s32 explodeProgress;
    /* 0x2C */ f32 explodeScale;
} WhompStartData;

typedef struct WhompStartObj {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ s8 coinNum;
    /* 0x4D */ s8 timer;
} WhompStartObj;

// Lets a Whomp Block come out of a box and push the player.
void boxMountainMayhem_WhompStart(Vec3f *pos, omObjData *obj, s32 coinNum) {
    f32 angle;
    f32 dz;
    f32 dx;
    f32 dy;
    f32 turned;
    f32 newAngle;
    s32 i;
    WhompStartObj *whompObj;
    WhompStartData *whomp;
    WhompStartWork *work;

    for (i = 0; i < 4; i++) {
        whompObj = boxMountainMayhem_WhompObjs[i];
        if (whompObj != NULL) {
            work = ((void **) whompObj)[0x14];
            if (((u8 *) work)[0x54] == 0) {
                break;
            }
        }
    }
    if (i < 4) {
        MgObjTransSet((s32) whompObj, pos->x, pos->y, pos->z);
        dx = pos->x - obj->trans.x;
        dy = pos->y - obj->trans.y;
        dz = pos->z - obj->trans.z;
        angle = atan2df(dx, dz);
        if (angle > 0.0f) {
            turned = angle + 45.5f;
        } else {
            turned = angle - 45.5f;
        }
        i = turned;
        i /= 90;
        i *= 90;
        newAngle = i;
        if (newAngle > 180.0f) {
            newAngle -= 360.0f;
        } else if (newAngle < -180.0f) {
            newAngle += 360.0f;
        }
        work->angle = newAngle;
        obj->work[2] = 1;
        whomp = ((void **) work)[0x1A];
        ((struct omObjData **) whomp)[6] = obj;
        whomp->offsetX = dx;
        whomp->offsetY = dy;
        whomp->offsetZ = dz;
        whompObj->timer = 0;
        whomp->explodeProgress = 0;
        whomp->explodeScale = 1.0f;
        whompObj->coinNum = coinNum;
        work->state = 1;
        CharFXPlayPlayer(0x27E, ((GameWork *) obj->data)->unk_04[0x54]);
        omVibrate(((GameWork *) obj->data)->unk_04[0x54], 0x14, 0, 0x14);
    }
}

// Shuffles the types of the coins and adds their objects.
void boxMountainMayhem_CoinCreate(void) {
    s32 num;
    s32 typeNum;
    s32 i;
    s32 no1;
    s32 no2;
    u16 temp;
    u16 no;

    num = (_CheckFlag(FLAG_ISLAND) != 0) ? 12 : 6;
    for (i = 0; i < 4; i++) {
        ((u16 *) boxMountainMayhem_CoinTypes)[i] = 6;
    }
    for (; i < 12; i++) {
        ((u16 *) boxMountainMayhem_CoinTypes)[i] = 3;
    }
    i = 32;
    typeNum = num;
    do {
        i--;
        no1 = rand8() % typeNum;
        no2 = rand8() % typeNum;
        temp = ((u16 *) boxMountainMayhem_CoinTypes)[no1];
        ((u16 *) boxMountainMayhem_CoinTypes)[no1] = ((u16 *) boxMountainMayhem_CoinTypes)[no2];
        ((u16 *) boxMountainMayhem_CoinTypes)[no2] = temp;
    } while (i != 0);
    boxMountainMayhem_CoinUsedNum = 0;
    boxMountainMayhem_CoinCreateNo = 0;
    boxMountainMayhem_ShadowModel = -1;
    for (i = 0; i < 3; i++) {
        boxMountainMayhem_CoinSprite[i] = -1;
    }
    for (i = 0; i < 12; i++) {
        boxMountainMayhem_CoinObjs[i] = NULL;
    }
    for (i = 0; i < 12; i++) {
        boxMountainMayhem_CoinObjs[i] = omAddObj(4, 4, 0, -1, boxMountainMayhem_CoinInit);
        no = MgObjNum;
        MgObjNum = no + 1;
        MgObjs[no] = boxMountainMayhem_CoinObjs[i];
    }
}

// Loads a coin or a coin bag.
void boxMountainMayhem_CoinInit(omObjData *obj) {
    GameWork *work;
    CoinInitData *coin;
    s32 no;
    u8 sprite;

    obj->data = HuMemAllocTag(0x6C, 0x7918);
    memset(obj->data, 0, 0x6C);
    work = obj->data;
    coin = work->coin = HuMemAllocTag(8, 0x7918);
    if (*(s16 *) &boxMountainMayhem_CoinTypes[boxMountainMayhem_CoinCreateNo] == 3) {
        boxMountainMayhem_SpriteModelAdd(obj, 0x21, 0x289, 8, 0, boxMountainMayhem_CoinSprite);
    } else {
        boxMountainMayhem_SpriteModelAdd(obj, 0x37, 0x289, 8, 0, boxMountainMayhem_BagSprite);
    }
    if (boxMountainMayhem_ShadowModel < 0) {
        boxMountainMayhem_ShadowModel = ModelRead2(6, 0x689);
        no = boxMountainMayhem_ShadowModel;
    } else {
        no = Hu3DModelLink(boxMountainMayhem_ShadowModel);
    }
    obj->model[1] = no;
    boxMountainMayhem_SpriteModelAdd(obj, 0x2A, 0x68D, 8, 3, boxMountainMayhem_StarSprite);
    sprite = work->unk_04[0x20];
    HmfSprAttrChange(sprite, 4, 4);
    HmfSprAlphaSet(sprite, 0xC0);
    HmfSprColorSet(sprite, 0xFF, 0xFF, 0xBE);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    MgObjScaleSet(obj, 2.0f, 2.0f, 2.0f);
    work->unk_04[0x50] = 0;
    ((f32 *) work)[0x10] = 9.0f;
    ((f32 *) work)[0x12] = 20.0f;
    work->unk_04[0x4E] = boxMountainMayhem_CoinTypes[boxMountainMayhem_CoinCreateNo].type;
    ((f32 *) work)[0x11] = 0.1f;
    ((f32 *) work)[0xD] = 50.0f;
    ((f32 *) work)[0xF] = rand8();
    ((s32 *) work)[0x17] = 0;
    ((s32 *) work)[0x18] = 0;
    ((u16 *) work)[0x28] = boxMountainMayhem_CoinCreateNo;
    coin->velY = 0.0f;
    coin->gravity = -0.5f;
    for (no = 0; no < 0x20; no++) {
        MgPlayerHitFlagSet(obj, no, 2);
    }
    MgPlayerModelDispSet(obj, 0, 0);
    MgPlayerModelDispSet((s32) obj, 1, 0);
    MgPlayerModelDispSet((s32) obj, 3, 0);
    obj->func_ptr = boxMountainMayhem_CoinMain;
    boxMountainMayhem_CoinCreateNo++;
}
