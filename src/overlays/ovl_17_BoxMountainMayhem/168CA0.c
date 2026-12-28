// Box Mountain Mayhem: the stacks of boxes, the players, the computer players and the camera.
#include "common.h"
#include "BoxMountainMayhem.h"

extern s32 boxMountainMayhem_RandomSeed;

u8 boxMountainMayhem_BoxMoveChance[] = { 0, 32, 96, 128, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }; // by the height of the stack

StartPlace boxMountainMayhem_StartPos[] = {
    { -168.0f, -504.0f },
    { -28.0f, -205.0f },
    { 205.0f, 28.0f },
    { 504.0f, 168.0f },
};

// how often a computer player does something wrong, by its strength
u8 boxMountainMayhem_ComMissTbl[] = { 128, 85, 42, 0, 0, 42, 85, 128, 0, 0, 0, 0, 0, 0, 0, 0 };
f32 boxMountainMayhem_CameraDistTbl = 2163200.0f; // distance for each 5 degrees of the camera; the code reads on into the next table

f32 boxMountainMayhem_CameraDistTbl2[] = {
    1695955.0f, 1328621.0f, 1203729.0f, 1086969.0f, 968416.0f, 917979.0f, 899666.0f, 881352.0f, 870903.0f,
    860455.0f, 823769.0f, 787083.0f, 741524.0f, 648124.0f, 616781.0f, 579526.0f,
};

CameraNeighbor boxMountainMayhem_CameraNeighbors[] = { // stacks between the camera and a player
    { 0, 1 },
    { 1, 0 },
    { 1, 1 },
    { 1, 2 },
    { 2, 1 },
    { 2, 2 },
};

f32 boxMountainMayhem_CameraNeighborDist[] = { 100.0f, 100.0f, 141.4f, 250.0f, 250.0f, 353.6f };
s32 boxMountainMayhem_RandomSeed = 0;

// Unused in the game: has no code in it.
void boxMountainMayhem_DoNothing(void) {
}

// Adds the objects of the floor and the stacks.
void boxMountainMayhem_StageCreate(void) {
    boxMountainMayhem_Stage.obj = omAddObj(4, 4, 0, -1, boxMountainMayhem_StageInit);
    boxMountainMayhem_StackCreate();
}

// Loads the floor.
void boxMountainMayhem_StageInit(omObjData *obj) {
    StackWork *work;
    u16 no;

    obj->model[0] = ModelRead(0xB, 0x299);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    MgStageObjSet(MgFloorObjNum);
    work->unk_00[5] = MgFloorObjNum;
    no = MgFloorObjNum;
    MgFloorObjNum = no + 1;
    MgFloorObjs[no] = obj;
    work->unk_00[4] = 1;
    MgObjBoxSet(obj, 0.0f, -350.0f, -750.0f, 750.0f, 350.0f);
    obj->func_ptr = NULL;
}

// Lets the boxes above a broken one fall down.
void boxMountainMayhem_StackMain(omObjData *obj) {
    BoxHalf *box;
    f32 offset;
    f32 newOffset;
    f32 y;
    f32 bottom;
    s16 sprite;
    s32 isLeft;
    s32 i;
    u8 num;

    box = ((StackWork *) obj->data)->box;
    num = obj->work[0];
    isLeft = num;
    if (isLeft != 0) {
        bottom = 0.0f;
        if (isLeft != 0) {
            for (i = 0; i < num; i++) {
                offset = *(f32 *) (&box[i]);
                if (!(offset <= 0.0f)) {
                    newOffset = offset - 37.5f;
                    *(f32 *) (&box[i]) = newOffset;
                    if (newOffset < 0.0f) {
                        *(f32 *) (&box[i]) = 0.0f;
                    }
                    y = bottom + *(f32 *) &box[i];
                    Hu3DModelPosSet(obj->model[i + 1], obj->trans.x, y, obj->trans.z);
                    if (i == (num - 1)) {
                        MgObjBoxWallSet(obj, y + 150.0f, 600.0f, -75.0f, -75.0f, 75.0f, 75.0f);
                    }
                }
                bottom += 150.0f;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        sprite = ((s16 *) ((s32 *) ((s32) box + (i * 2))))[8];
        if (sprite >= 0) {
            if (((s16 *) ((s32 *) ((s32) box + (i * 2))))[0xC] <= 0) {
                SprKill(sprite);
                ((s16 *) ((s32 *) ((s32) box + (i * 2))))[8] = -1;
            }
            ((u16 *) ((s32 *) ((s32) box + (i * 2))))[0xC] = (((u16 *) ((s32 *) ((s32) box + (i * 2))))[0xC] - 1);
        }
    }
}

// Loads a stack of boxes.
void boxMountainMayhem_StackInit(omObjData *obj) {
    Vec3f pos;
    StackWork *work;
    BoxWork *box;
    Pile *pile;
    s32 x;
    s32 z;
    s32 num;
    u16 no;
    s32 i;
    s32 boxNo;

    work = obj->data = HuMemAllocTag(0x2C, 0x7918);
    memset(work, 0, 0x2C);
    box = (BoxWork *) (work->box = HuMemAllocTag(0x28, 0x7918));
    memset(box, 0, 0x28);
    for (x = 0; x < 4; x++) {
        box->spr[x] = -1;
        box->ofs[x] = 0.0f;
    }
    z = boxMountainMayhem_StackPlaces[boxMountainMayhem_StackCreateNo].z;
    x = boxMountainMayhem_StackPlaces[boxMountainMayhem_StackCreateNo].x;
    pos.x = 675.0f - (x * 150.0f);
    pos.z = (z * 150.0f) + -675.0f;
    obj->model[0] = -1;
    obj->trans.x = pos.x;
    obj->trans.y = pos.y = 0.0f;
    obj->trans.z = pos.z;
    pile = &boxMountainMayhem_Piles[z][x];
    boxNo = 0;
    num = pile->cnt;
    obj->work[0] = num;
    for (i = 0; i < num; i++, boxNo++) {
        if (boxMountainMayhem_BoxModel < 0) {
            boxMountainMayhem_BoxModel = no = ModelRead(0x290000, 0x299);
        } else {
            no = Hu3DModelLink(boxMountainMayhem_BoxModel);
        }
        obj->model[boxNo + 1] = no;
        pos.y = i * 150.0f;
        Hu3DModelPosSet(no, pos.x, pos.y, pos.z);
        box->item[boxNo] = pile->item[boxNo];
        box->life[boxNo] = 1;
        if (box->item[boxNo] == 2) {
            box->life[boxNo] = 1;
        }
    }
    work->unk_00[4] = 1;
    work->unk_00[5] = MgFloorObjNum;
    MgFloorObjs[MgFloorObjNum++] = obj;
    MgFloorSlowdownSet(obj, 0.5f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 20.0f);
    MgObjBoxWallSet(obj, num * 150.0f, 600.0f, -75.0f, -75.0f, 75.0f, 75.0f);
    obj->func_ptr = boxMountainMayhem_StackMain;
    boxMountainMayhem_StackCreateNo++;
}

// Puts a box on a stack. The higher the stack is, the more often the box goes on to a stack next to it.
void boxMountainMayhem_BoxPlace(u8 x, u8 z, u8 count) {
    s32 random;
    u8 height;

    height = boxMountainMayhem_Piles[z][x].cnt;
    if (count != 0) {
        count--;
    } else if (height < 3) {
        height++;
        boxMountainMayhem_Piles[z][x].cnt = height;
    }
    random = boxMountainMayhem_Random();
    if ((random & 0x7F) < boxMountainMayhem_BoxMoveChance[height]) {
        random = (random >> 7) & 0xFF;
        if (random < 0x60) {
            x++;
        } else {
            if (random >= 0xC0) {
                x++;
            }
            z++;
        }
        x = (x < 4) ? x : 0;
        z = (z < 4) ? z : 0;
        if ((x == 3) & (z == 3)) {
            x = 0;
            z = 0;
        }
        boxMountainMayhem_BoxPlace(x, z, count);
    } else {
        height++;
        boxMountainMayhem_Piles[z][x].cnt = height;
    }
}

// Fills 30 boxes, builds the stacks and adds their objects.
void boxMountainMayhem_StackCreate(void) {
    u16 items[32];
    omObjData **row;
    omObjData *obj;
    s32 i;
    s32 j;
    s32 k;
    s32 temp;
    s32 num;
    s32 seed;
    s32 isIsland;
    void *data;

    isIsland = _CheckFlag(FLAG_ISLAND);
    num = 2;
    if (isIsland != 0) {
        num = 4;
    }
    for (k = 0; k < num; k++) {
        items[k] = 3;
    }
    seed = boxMountainMayhem_Random();
    num = (seed & 1) + ((seed >> 20) & 1);
    if (isIsland != 0) {
        num += 3;
    } else {
        num += 5;
    }
    for (; num != 0; num--, k++) {
        items[k] = 2;
    }
    for (; k < 30; k++) {
        items[k] = 1;
    }
    k = 32;
    do {
        k--;
        j = rand8() % 30;
        i = rand8() % 30;
        temp = items[j];
        items[j] = items[i];
        items[i] = temp;
    } while (k != 0);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            boxMountainMayhem_Piles[i][j].cnt = 0;
        }
    }
    for (k = 0; k < 30; k++) {
        boxMountainMayhem_BoxPlace(0, 0, 0x80);
    }
    k = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            for (temp = 0; temp < boxMountainMayhem_Piles[i][j].cnt; temp++) {
                boxMountainMayhem_Piles[i][j].item[temp] = items[k++];
            }
        }
    }
    data = DataRead(0x35000F);
    boxMountainMayhem_Stage.breakAnim = SprAnimRead(data);
    HuMemDirectFree(data);
    boxMountainMayhem_StackNum = 0;
    boxMountainMayhem_StackCreateNo = 0;
    boxMountainMayhem_BoxModel = -1;
    boxMountainMayhem_Unused = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (boxMountainMayhem_Piles[i][j].cnt != 0) {
                obj = omAddObj(4, 4, 0, -1, boxMountainMayhem_StackInit);
                row = ((omObjData *(*)[4]) boxMountainMayhem_StackObjs)[i];
                row[j] = obj;
                boxMountainMayhem_StackPlaces[boxMountainMayhem_StackNum].x = j;
                boxMountainMayhem_StackPlaces[boxMountainMayhem_StackNum].z = i;
                boxMountainMayhem_StackNum++;
            } else {
                omObjData **row2 = ((omObjData *(*)[4]) boxMountainMayhem_StackObjs)[i];

                row2[j] = NULL;
            }
        }
    }
}

// Breaks a box: a coin, or a Whomp Block with or without coins.
void boxMountainMayhem_BoxBreak(omObjData *obj, s32 x, s32 y, s32 z, Vec *hitPos, omObjData *player) {
    Vec pos;
    BoxWork *box;
    f32 height;
    s32 i;
    s32 num;
    u8 kind;
    s16 sprite;

    box = (BoxWork *) ((StackHitWork *) obj->data)->box;
    num = obj->work[0];
    if ((num != 0) & (y < num)) {
        box->life[y]--;
        if (box->life[y] == 0) {
            kind = box->item[y];
            for (i = y; i < 3; i++) {
                box->item[i] = box->item[i + 1];
                box->life[i] = box->life[i + 1];
            }
            box->item[i] = 0;
            pos.x = 675.0f - x * 150.0f;
            pos.y = y * 150.0f + 37.5f;
            pos.z = z * 150.0f + -675.0f;
            switch (kind) {
            case 3:
                boxMountainMayhem_WhompStart(&pos, player, 3);
                break;
            case 2:
                boxMountainMayhem_WhompStart(&pos, player, 0);
                break;
            case 1:
                boxMountainMayhem_CoinGetStart(player);
                break;
            }
            num--;
            obj->work[0] = num;
            Hu3DModelAttrChange(obj->model[num + 1], 4, 4);
            box->ofs[num] = 0.0f;
            if (y < num) {
                height = 150.0f;
                for (i = y; i < num; i++) {
                    box->ofs[i] += 150.0f;
                    Hu3DModelPosSet(obj->model[i + 1], obj->trans.x, height, obj->trans.z);
                    height += 150.0f;
                }
            } else {
                if (num != 0) {
                    MgObjBoxWallSet(obj, num * 150.0f, 600.0f, -75.0f, -75.0f, 75.0f, 75.0f);
                } else {
                    MgObjBoxWallSet(obj, -150.0f, 600.0f, -75.0f, -75.0f, 75.0f, 75.0f);
                }
            }
            for (i = 0; i < 4; i++) {
                if (box->spr[i] < 0) {
                    break;
                }
            }
            if (i < 4) {
                sprite = SprCreate(1, 0);
                SprAnimSet(sprite, 0, boxMountainMayhem_Stage.breakAnim, 0);
                HuSprAnmSpeedSet(sprite, 0, 1.0f);
                HuSprAnmModeSet(sprite, 0, 2);
                SprAttrSet(sprite, 0, 0x100C);
                HuSprColorAlphaSet(sprite, 0, 0xFF, 0xFF, 0xFF, 0xFF);
                SprPos3DSet(sprite, 0, 0, obj->trans.x, y * 150.0f, obj->trans.z);
                SprScaleSet(sprite, 0, 2.0f, 2.0f);
                box->spr[i] = sprite;
                box->time[i] = 14;
            }
        }
    } else if (num == 0) {
        MgObjBoxWallSet(obj, -150.0f, 600.0f, -75.0f, -75.0f, 75.0f, 75.0f);
    }
}

// Looks if the attack or the ground pound of a player hits a box.
s32 boxMountainMayhem_PlayerBoxHit(omObjData *obj) {
    typedef struct { omObjData *box[4]; } BoxRow;
    Vec pos;
    GameWork *work;
    omObjData *box;
    f32 reach;
    f32 angle;
    f32 time;
    s32 x;
    s32 y;
    s32 z;
    s32 result;

    work = obj->data;
    result = 0;
    if (((s32 *) work)[0x17] & 0x340) {
        pos.x = obj->trans.x;
        pos.y = obj->trans.y;
        pos.z = obj->trans.z;
        if (((s32 *) work)[0x17] & 0x140) {
            time = Hu3DMotionShiftTimeGet(obj->model[0]);
            if (time == -1.0f) {
                time = Hu3DMotionTimeGet(obj->model[0]);
            }
            if ((time < 16.0f) | (time > 20.0f)) {
                return result;
            }
            reach = ((f32 *) work)[0x19] + ((f32 *) work)[0x12] + 40.0f;
            angle = ((f32 *) work)[0xF];
            pos.x += sindf(angle) * reach;
            pos.z += cosdf(angle) * reach;
            pos.y += 50.0f;
        } else {
            pos.y -= 15.0f;
        }
        x = (750.0f - pos.x) / 150.0f;
        z = (pos.z + 750.0f) / 150.0f;
        if ((x < 4) & (z < 4)) {
            y = pos.y / 150.0f;
            box = ((BoxRow *) boxMountainMayhem_StackObjs + z)->box[x];
            if (box != NULL && y < box->work[0] && obj->work[0] == 0) {
                boxMountainMayhem_BoxBreak(box, x, y, z, &pos, obj);
                obj->work[0] = 18;
            }
        }
    }
    return result;
}

// Number of boxes that are left.
s32 boxMountainMayhem_BoxNumGet(void) {
    s32 i;
    s32 j;
    s32 num;
    omObjData **row;

    num = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            row = &boxMountainMayhem_StackObjs[i];
            if (row[j] != NULL) {
                num += row[j]->work[0];
            }
        }
    }
    return num;
}

// Finds the nearest stack and returns the number of boxes.
s32 boxMountainMayhem_NearestStackGet(PlacePos *pos, Vec3f *stackPos, f32 *minDist) {
    omObjData **row;
    omObjData *obj;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 x;
    f32 z;
    s32 i;
    s32 j;
    s32 num;

    num = 0;
    *minDist = 6.4e7f;
    z = -675.0f;
    for (i = 0; i < 4; i++) {
        x = 675.0f;
        for (j = 0; j < 4; j++) {
            row = (omObjData **) ((i * 0x10) + (s32) boxMountainMayhem_StackObjs);
            obj = row[j];
            if (obj != NULL && obj->work[0] != 0) {
                num += obj->work[0];
                dx = pos->x - x;
                dz = pos->z - z;
                dist = (dx * dx) + (dz * dz);
                if (dist < *minDist) {
                    *minDist = dist;
                    stackPos->x = x;
                    stackPos->y = obj->work[0] * 150.0f;
                    stackPos->z = z;
                }
            }
            x -= 150.0f;
        }
        z += 150.0f;
    }
    return num;
}

// Adds the objects of the players.
void boxMountainMayhem_PlayerCreate(void) {
    s32 i;

    boxMountainMayhem_PlayerCreateNo = 0;
    for (i = 0; i < 6; i++) {
        ((s16 *) &boxMountainMayhem_EffectModels)[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        boxMountainMayhem_PlayerObjs[i] = omAddObj(8, 0xB, 0x2A, -1, boxMountainMayhem_PlayerInit);
    }
}

// Loads a player, the effects and the motions.
void boxMountainMayhem_PlayerInit(omObjData *obj) {
    GameWork *work;
    StartPlace *place;
    s32 random;
    s32 dir;
    s32 i;
    u16 playerNum;
    u8 sprite;
    s32 charNo;
    s32 file;
    s32 no;
    PlayerData *player;
    void *mem;

    no = boxMountainMayhem_PlayerCreateNo;
    charNo = GwPlayer[no].character;
    dir = CharFileNoTbl[charNo].motionDir;
    file = CharFileNoTbl[charNo].model[0];
    MgPlayerCreate(obj, dir, file, no, 0x699, 0x689);
    work = obj->data;
    if (boxMountainMayhem_EffectModels.unk_00 < 0) {
        boxMountainMayhem_EffectModels.unk_00 = LoadFormFile(0x19, 0x68D);
        boxMountainMayhem_EffectModels.unk_02 = LoadFormFile(0x1A, 0x68D);
        boxMountainMayhem_EffectModels.unk_04 = LoadFormFile(0x1B, 0x68D);
        boxMountainMayhem_EffectModels.unk_06 = LoadFormFile(0x1C, 0x68D);
        boxMountainMayhem_EffectModels.unk_08 = LoadFormFile(0x1E, 0x68D);
        boxMountainMayhem_EffectModels.unk_0A = LoadFormFile(0x1D, 0x68D);
        obj->model[3] = boxMountainMayhem_EffectModels.unk_00;
        obj->model[4] = boxMountainMayhem_EffectModels.unk_02;
        obj->model[6] = boxMountainMayhem_EffectModels.unk_04;
        obj->model[5] = boxMountainMayhem_EffectModels.unk_06;
        obj->model[7] = boxMountainMayhem_EffectModels.unk_08;
        obj->model[8] = boxMountainMayhem_EffectModels.unk_0A;
    } else {
        obj->model[3] = Hu3DModelLink(boxMountainMayhem_EffectModels.unk_00);
        obj->model[4] = Hu3DModelLink(boxMountainMayhem_EffectModels.unk_02);
        obj->model[6] = Hu3DModelLink(boxMountainMayhem_EffectModels.unk_04);
        obj->model[5] = Hu3DModelLink(boxMountainMayhem_EffectModels.unk_06);
        obj->model[7] = Hu3DModelLink(boxMountainMayhem_EffectModels.unk_08);
        obj->model[8] = Hu3DModelLink(boxMountainMayhem_EffectModels.unk_0A);
    }
    boxMountainMayhem_SpriteModelAdd(obj, 0x21, 0x289, 8, 9, boxMountainMayhem_CoinSprite);
    Hu3DModelScaleSet(obj->model[9], 2.0f, 2.0f, 2.0f);
    Hu3DModelPosSet(obj->model[9], obj->trans.x, 100.0f, obj->trans.z);
    Hu3DModelAttrChange(obj->model[9], 4, 4);
    boxMountainMayhem_SpriteModelAdd(obj, 0x2A, 0x68D, 8, 0xA, &boxMountainMayhem_CoinSprite[1]);
    sprite = work->unk_04[0x27];
    HmfSprAlphaSet(sprite, 0xC0);
    HmfSprColorSet(sprite, 0xFF, 0xFF, 0xBE);
    Hu3DModelAttrChange(obj->model[10], 4, 4);
    mem = HuMemAllocTag(0x14, 0x7918);
    ((void **) work)[0x39] = mem;
    memset(mem, 0, 0x14);
    player = ((void **) work)[0x39];
    if (work->unk_04[0x52] < 0) {
        work->unk_04[0x52] = work->unk_04[0x54];
    }
    ((f32 *) work)[0xF] = -45.0f;
    MgAccelDiv = 10.0f;
    player->coinStep = 0;
    player->coinTimer = 0;
    place = &boxMountainMayhem_StartPos[no];
    omSetTra(obj, place->x, 0.0f, place->z);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 5, dir | 4, 0, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 7, dir | 6, 1, 0x22);
    MgPlayerMotionRegisterData(obj, 8, dir | 9, 1, 0x1B);
    MgPlayerMotionRegisterData(obj, 9, dir | 0xA, 1, 0x27);
    MgPlayerMotionRegisterData(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, dir | 0x1C, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x13, dir | 0x1D, 2, 0);
    MgPlayerMotionRegisterData(obj, 0xA, dir | 0x1E, 1, 0x27);
    MgPlayerMotionRegisterData(obj, 0x16, dir | 0x24, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x14, dir | 0x5F, 0, 0);
    MgPlayerMotionRegisterData(obj, 3, dir | 0x60, 1, 0);
    MgPlayerMotionRegisterData(obj, 4, dir | 0x61, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x1E, dir | 0x63, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x1F, dir | 0x64, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x20, dir | 0x67, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x21, dir | 0x68, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x22, dir | 0x69, 2, 0);
    random = boxMountainMayhem_Random();
    file = (random & 1) ? 15 : 56;
    MgPlayerMotionRegisterData(obj, 0xD, dir | file, 1, 0x77);
    file = (random & 8) ? 16 : 60;
    MgPlayerMotionRegisterData(obj, 0xE, dir | file, 1, 0x78);
    for (i = 0; i < 0x20; i++) {
        MgPlayerHitFlagSet(obj, i, 2);
    }
    playerNum = MgPlayerNum;
    MgPlayerNum = playerNum + 1;
    MgPlayerObjs[playerNum] = obj;
    MgPlayerMotionSet(obj, 1);
    if (GwPlayer[no].flags & 1) {
        player->padNo = work->unk_04[0x52];
        player->prevButton = 0;
        player->aim = 0;
        player->level = GwPlayer[work->unk_04[0x54]].cpu_difficulty;
        player->unk_0E = 0;
    }
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    ((s32 *) work)[0x37] = 0;
    obj->func_ptr = boxMountainMayhem_PlayerMain;
    boxMountainMayhem_PlayerCreateNo++;
}

// Returns some of the attribute bits of a model.
s32 boxMountainMayhem_ModelAttrGet(s16 modelId, s32 mask) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    if (model->hmf == NULL) {
        return 0;
    }
    return (s16) (mask & ((u16 *) model)[0x11]);
}

// Shows the coin above a player who has got one from a box.
void boxMountainMayhem_CoinGetMain(omObjData *obj, GameWork *work, PlayerData *player) {
    s16 no;

    if (*(u16 *) &player->coinStep != 0) {
        switch (*(u16 *) &player->coinStep) {
        case 1:
            GwPlayer[work->unk_04[0x54]].coins_mg++;
            Hu3DModelAttrChange(obj->model[9], 4, 0);
            player->coinHeight = 120.0f;
            *(u16 *) &player->coinTimer = 6;
            (*(u16 *) &player->coinStep)++;
            HuAudFXPlayPlayerChecked(0x195, work->unk_04[0x54]);
            PlaySound(0xFC);
            break;
        case 2:
            if (*(u16 *) &player->coinTimer != 0) {
                player->coinHeight += 8.0f;
                (*(u16 *) &player->coinTimer)--;
            } else {
                player->coinHeight -= 16.0f;
                Hu3DModelAttrChange(obj->model[9], 4, 4);
                no = obj->model[10];
                Hu3DModelAttrChange(no, 4, 0);
                Hu3DModelScaleSet(no, 5.0f, 5.0f, 5.0f);
                no = (u8) work->unk_04[0x27];
                HmfSprFrameSet(no, 0);
                HmfSprAttrChange(no, 4, 4);
                (*(u16 *) &player->coinStep)++;
            }
            break;
        case 3:
            if ((s16) boxMountainMayhem_ModelAttrGet(obj->model[10], 4) == 4) {
                *(u16 *) &player->coinStep = 0;
            }
            break;
        }
        Hu3DModelPosSet(obj->model[9], obj->trans.x, obj->trans.y + player->coinHeight, obj->trans.z);
        Hu3DModelPosSet(obj->model[10], obj->trans.x, obj->trans.y + player->coinHeight, obj->trans.z);
    }
}

// Runs a player every frame.
void boxMountainMayhem_PlayerMain(omObjData *obj) {
    GameWork *work;
    PlayerData *player;
    s32 stick;

    work = obj->data;
    player = ((struct PlayerData **) work)[0x39];
    if ((GwPlayer[work->unk_04[0x54]].flags & 1) && (mgPlayStat == 1)) {
        boxMountainMayhem_ComMain(obj);
    } else {
        boxMountainMayhem_StickRotate(work->unk_04[0x52]);
    }
    if (obj->work[2] != 0) {
        *(&ContBtnTrg[work->unk_04[0x52]]) &= 0x1030;
        *(&ContBtn[work->unk_04[0x52]]) = *(&ContBtn[work->unk_04[0x52]]) & 0x1030;
        ContStkX[work->unk_04[0x52]] = 0;
        ContStkY[work->unk_04[0x52]] = 0;
        work->unk_6C[0x46] = 0xD;
    } else if (obj->work[3] != 0) {
        *(&ContBtnTrg[work->unk_04[0x52]]) &= 0x1030;
        stick = 0;
        *(&ContBtn[work->unk_04[0x52]]) = *(&ContBtn[work->unk_04[0x52]]) & 0x1030;
        if (((f32 *) work)[0xE] != 1000.0f) {
            stick = 0x80;
        }
        ContStkX[work->unk_04[0x52]] = stick;
        ContStkY[work->unk_04[0x52]] = stick;
    }
    if (mgPlayStat == 2) {
        ((f32 *) work)[0x10] = 0.0f;
    }
    MgPlayerMain(obj);
    boxMountainMayhem_PlayerBoxHit(obj);
    if (obj->work[0] != 0) {
        if (((f32 *) work)[0x10] < 0.0f) {
            ((f32 *) work)[0x10] = 0.0f;
        }
        obj->work[0]--;
    }
    boxMountainMayhem_CoinGetMain(obj, work, player);
}

// Gives a player the coin of a box.
void boxMountainMayhem_CoinGetStart(omObjData *obj) {
    ((s16 *) ((void **) obj->data)[0x39])[8] = 1;
}

// Direction from one place to another.
f32 boxMountainMayhem_AngleGet(FromPos *from, ToPos *to) {
    f32 x;

    x = to->x - from->x;
    return atan2df((to->z - from->z), x);
}

typedef struct ComAttackData {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ u16 level;
} ComAttackData;

// Computer: runs to a stack and attacks when near. Returns the direction.
f32 boxMountainMayhem_ComBoxAttack(GameWork *work, FromPos *pos, ToPos *stackPos, f32 dist, u16 *button) {
    f32 angle;
    f32 turned;
    s32 reach;
    s32 n;
    s32 attack;
    ComAttackData *player;

    player = ((void **) work)[0x39];
    attack = 0;
    angle = boxMountainMayhem_AngleGet(pos, stackPos);
    reach = ((f32 *) work)[0x19] + ((f32 *) work)[0x12] + 75.0f + 40.0f;
    if (n = reach * reach, dist <= n) {
        reach = boxMountainMayhem_Random() & 0xFF;
        attack = (reach >= boxMountainMayhem_ComMissTbl[player->level]) << 0xE;
    } else if (dist < 65025.0f) {
        reach = boxMountainMayhem_Random() & 0x3FF;
        if (reach < boxMountainMayhem_ComMissTbl[player->level]) {
            attack = 0x4000;
        }
        turned = angle + 22.5f;
        if (turned < 0.0f) {
            turned += 360.0f;
        } else if (turned > 360.0f) {
            turned -= 360.0f;
        }
        turned /= 45.0f;
        n = turned;
        if (n & 1) {
            angle += 45.0f;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
        }
    }
    if (attack != 0) {
        *button = *button | attack;
    }
    return angle;
}

typedef struct ComData {
    /* 0x00 */ char unk_00[0x6];
    /* 0x06 */ u16 prevButton;
    /* 0x08 */ u16 aim;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ u16 level;
} ComData;

// Computer: goes for the nearest coin or stack.
void boxMountainMayhem_ComMain(omObjData *obj) {
    Vec pos;
    Vec3f coinPos;
    Vec3f stackPos;
    f32 coinDist;
    f32 stackDist;
    u16 button;
    GameWork *work;
    f32 angle;
    s32 coinNum;
    s32 isMoving;
    s32 no;
    s8 padNo;
    s32 aim;
    ComData *player;

    work = obj->data;
    player = ((void **) work)[0x39];
    aim = 0;
    button = 0;
    isMoving = 0;
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    coinNum = boxMountainMayhem_NearestCoinGet(&pos, &coinPos, &coinDist);
    if (coinNum != 0) {
        if (coinDist < 22500.0f) {
            aim = 1;
        } else if (coinNum >= 4) {
            aim = 1;
        }
    }
    if (aim == 0) {
        if (boxMountainMayhem_NearestStackGet((PlacePos *) &pos, &stackPos, &stackDist) != 0) {
            aim = 3;
            if ((coinNum != 0) && (coinDist < stackDist)) {
                aim = 1;
            }
        } else if (coinNum != 0) {
            aim = 1;
        }
    }
    if (player->aim != aim) {
        no = boxMountainMayhem_Random() & 0x1FF;
        if (no < boxMountainMayhem_ComMissTbl[player->level]) {
            aim = 0;
        }
    }
    player->aim = aim;
    switch (aim) {
    case 0:
        break;
    case 1:
        angle = boxMountainMayhem_AngleGet((FromPos *) &pos, (ToPos *) &coinPos);
        isMoving = 1;
        break;
    case 3:
        angle = boxMountainMayhem_ComBoxAttack(work, (FromPos *) &pos, (ToPos *) &stackPos, stackDist, &button);
        isMoving = 1;
        break;
    }
    no = (ContBtn)[work->unk_04[0x52]];
    no &= 0x1FFF;
    button |= no;
    button ^= player->prevButton & button & 0x4000;
    padNo = work->unk_04[0x52];
    ContBtn[padNo] = button;
    ContBtnTrg[padNo] = button;
    ContBtnTrg[work->unk_04[0x52]] = button & (button ^ player->prevButton);
    player->prevButton = button;
    if (isMoving != 0) {
        ContStkX[work->unk_04[0x52]] = cosdf(angle) * 80.0f;
        ContStkY[work->unk_04[0x52]] = -sindf(angle) * 80.0f;
    }
}

// Sets the camera.
void boxMountainMayhem_CameraInit(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    boxMountainMayhem_CameraZoom = zoom;
}

// Angle of the camera for the player that is farthest from the corner.
f32 boxMountainMayhem_CameraDistAngleGet(f32 dist) {
    f32 limit;
    f32 nextLimit;
    s32 angle;
    s32 i;
    s32 j;

    limit = boxMountainMayhem_CameraDistTbl;
    angle = 0xA;
    if (!(limit <= dist)) {
        for (i = 1; i < 0x10; i++, angle += 5) {
            nextLimit = (&boxMountainMayhem_CameraDistTbl)[i + 1];
            if (nextLimit < dist) {
                limit = (limit - nextLimit) / 5.0f;
                for (j = 4; j != 0; j--) {
                    nextLimit += limit;
                    if (dist < nextLimit) {
                        break;
                    }
                }
                break;
            }
            limit = nextLimit;
        }
        angle += j;
        angle = -angle;
    }
    return angle;
}

// Angle of the camera that lets it look over the stacks near the players.
f32 boxMountainMayhem_CameraStackAngleGet(void) {
    typedef struct { omObjData *box[4]; } BoxMountainMayhem_Row;
    omObjData *obj;
    omObjData *box;
    f32 maxAngle;
    f32 angle;
    f32 dy;
    s32 i;
    s32 j;
    s32 x;
    s32 z;
    s32 boxX;
    s32 boxZ;

    maxAngle = 0.0f;
    for (i = 0; i < 4; i++) {
        obj = boxMountainMayhem_PlayerObjs[i];
        if ((obj != NULL) && (obj->work[1] == 0)) {
            x = (750.0f - obj->trans.x) / 150.0f;
            z = (obj->trans.z + 750.0f) / 150.0f;
            if ((x >= 4) | (z >= 4)) {
                continue;
            }
            {
                for (j = 0; j < 6; j++) {
                    boxX = x + boxMountainMayhem_CameraNeighbors[j].x;
                    if (boxX < 4) {
                        boxZ = z + boxMountainMayhem_CameraNeighbors[j].z;
                        if (boxZ < 4) {
                            box = ((BoxMountainMayhem_Row *) boxMountainMayhem_StackObjs + boxZ)->box[boxX];
                            if ((box != NULL) && (box->work[0] >= 2)) {
                                dy = box->work[0] * 150.0f;
                                dy -= obj->trans.y;
                                if (dy > 0.0f) {
                                    angle = atan2df(dy, boxMountainMayhem_CameraNeighborDist[j]);
                                    if (maxAngle < angle) {
                                        maxAngle = angle;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0.0f - maxAngle;
}

// Center and zoom of the camera for its angle.
void boxMountainMayhem_CameraPosSet(void) {
    f32 angle;
    f32 offset;
    f32 zoom;

    angle = 0.0f - CRot.x;
    offset = sindf(angle) * 1105.5f;
    Center.y = offset + 308.0f;
    offset = cosdf(angle) * 781.7066f;
    Center.x = 525.0f - offset;
    Center.z = offset + -525.0f;
    if (angle > 85.0f) {
        zoom = ((90.0f - angle) * 51.0f) + 700.0f;
    } else if (angle > 80.0f) {
        zoom = ((85.0f - angle) * 38.4f) + 955.0f;
    } else if (angle > 72.0f) {
        zoom = ((80.0f - angle) * 50.375f) + 1147.0f;
    } else if (angle > 62.0f) {
        zoom = ((72.0f - angle) * 30.9f) + 1550.0f;
    } else {
        return;
    }
    if (zoom < CZoom) {
        CZoom = zoom;
    }
}

typedef struct CameraPlayer {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ f32 x;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ f32 z;
    /* 0x24 */ char unk_24[0x29];
    /* 0x4D */ u8 isIgnored;
} CameraPlayer;

// Keeps all players in view.
void boxMountainMayhem_CameraMain(void) {
    f32 max;
    f32 diff;
    f32 dx;
    f32 dz;
    f32 distAngle;
    s32 i;
    CameraPlayer *player;

    max = 0.0f;
    for (i = 0; i < 4; i++) {
        player = boxMountainMayhem_PlayerObjs[i];
        if ((player != NULL) && (player->isIgnored == 0)) {
            dx = 750.0f - player->x;
            dz = -750.0f - player->z;
            diff = (dx * dx) + (dz * dz);
            if (max < diff) {
                max = diff;
            }
        }
    }
    diff = kmc_sqrtf(max) * 3.216f;
    diff -= 1197.4f;
    diff -= boxMountainMayhem_CameraZoom;
    if (diff < -24.0f) {
        boxMountainMayhem_CameraZoom -= 24.0f;
    } else if (diff < 0.0f) {
        boxMountainMayhem_CameraZoom += diff;
    } else if (diff > 24.0f) {
        boxMountainMayhem_CameraZoom += 24.0f;
    } else {
        boxMountainMayhem_CameraZoom += diff;
    }
    if (boxMountainMayhem_CameraZoom < 700.0f) {
        boxMountainMayhem_CameraZoom = 700.0f;
    } else if (boxMountainMayhem_CameraZoom > 1859.0f) {
        boxMountainMayhem_CameraZoom = 1859.0f;
    }
    CZoom = boxMountainMayhem_CameraZoom;
    diff = boxMountainMayhem_CameraStackAngleGet();
    distAngle = boxMountainMayhem_CameraDistAngleGet(max);
    if (diff < distAngle) {
        diff = distAngle;
    }
    dx = diff - CRot.x;
    if (dx < -2.0f) {
        dx = -2.0f;
    } else if (dx > 2.0f) {
        dx = 2.0f;
    }
    CRot.x += dx;
    if (CRot.x >= -10.0f) {
        CRot.x = -10.0f;
    } else if (CRot.x < -90.0f) {
        CRot.x = -90.0f;
    }
    boxMountainMayhem_CameraPosSet();
}

// Next number of a series of random numbers.
u32 boxMountainMayhem_RandomNext(u32 param) {
    s32 rand2, rand3;

    if (param == 0) {
        param = rand8();
        param ^= osGetCount();
        param ^= 0xD826BC89;
    }

    rand2 = param / 0x1F31D;
    rand3 = param - (rand2 * 0x1F31D);
    param = rand2 * 0xB14;
    param =  param - rand3 * 0x41A7;
    return param;
}

// Returns a random number.
u32 boxMountainMayhem_Random(void) {
    boxMountainMayhem_RandomSeed = boxMountainMayhem_RandomNext(boxMountainMayhem_RandomSeed);
}

// Turns the stick by the angle of the camera.
void boxMountainMayhem_StickRotate(s8 padNo) {
    f32 x;
    f32 y;
    f32 len;
    f32 angle;

    if (padNo >= 0) {
        x = ContStkX[padNo];
        y = ContStkY[padNo];
        angle = (x * x) + (y * y);
        if (angle != 0.0f) {
            len = kmc_sqrtf(angle);
            angle = atan2df(x, y) - 45.0f;
            if (angle < -180.0f) {
                angle += 360.0f;
            }
            ContStkX[padNo] = cosdf(angle) * len;
            ContStkY[padNo] = -sindf(angle) * len;
        }
    }
}

// Loads a sprite model for an object, or uses the loaded one again.
void boxMountainMayhem_SpriteModelAdd(omObjData *obj, s32 file, u16 attr1, u8 attr2, s16 modelNo, s16 *loaded) {
    GameWork *work;
    u16 model;
    u16 sprite;
    void *data;

    work = obj->data;
    if (*loaded < 0) {
        data = DataRead(file);
        sprite = HmfSprModelCreate(data, attr1, attr2);
        HuMemDirectFree(data);
        *loaded = sprite;
    } else {
        sprite = HmfSprModelLink(*loaded, attr2);
    }
    model = HmfSprData[(s16) sprite].model;
    obj->model[modelNo] = model;
    HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
    if (modelNo == 0) {
        work->unk_04[0x51] = sprite;
        return;
    }
    work->unk_04[modelNo + 0x1D] = sprite;
}
