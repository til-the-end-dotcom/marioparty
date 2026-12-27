// Ground Pound: the field with the posts and the butterflies.

#include "common.h"

// startX, startZ = first post, stepX, stepZ = distance of the posts, playerX, playerZ = start place of the player.
typedef struct { f32 startX; f32 startZ; f32 stepX; f32 stepZ; f32 playerX; f32 playerZ; u8 columns; u8 rows; u8 pointedNum; u8 pad; } FieldData;
typedef struct { f32 x; f32 y; f32 z; f32 scale; } TreePlace;
f32 groundPound_ButterflySit(omObjData *arg0, f32 arg1);
f32 groundPound_ButterflyFly(omObjData *arg0, f32 arg1);
f32 groundPound_ButterflyAway(omObjData *arg0, f32 arg1);
f32 groundPound_ButterflyLand(omObjData *arg0, f32 arg1);

// Only the first field is used.
FieldData groundPound_FieldTbl[] = {
    { -710.0f, -150.0f, 260.0f, 260.0f, -315.0f, 85.0f, 4, 3, 7, 0 },
    { -580.0f, -150.0f, 260.0f, 260.0f, -450.0f, 110.0f, 3, 3, 5, 0 },
    { -710.0f, -350.0f, 260.0f, 260.0f, -305.0f, 10.0f, 4, 4, 9, 0 }
};

// Three pairs of textures. The second of a pair is used while the player is above the post. The sixth one is the first
// value of the next table.
s32 groundPound_ButterflyAnimFile[] = { 0x240005, 0x240006, 0x240007, 0x240008, 0x240009 };

// The first value is the last file of ButterflyAnimFile, then the functions of the states 1 to 4 follow.
s32 groundPound_ButterflyFuncTbl[] = {
    0x24000A, (s32) groundPound_ButterflySit, (s32) groundPound_ButterflyFly,
    (s32) groundPound_ButterflyAway, (s32) groundPound_ButterflyLand
};

TreePlace groundPound_TreePlaceTbl[] = {
    { -875.0f, 10.0f, 865.0f, 0.6f },
    { -720.0f, 10.0f, -615.0f, 0.55f },
    { -950.0f, 10.0f, -575.0f, 0.75f },
    { -1075.0f, 10.0f, -305.0f, 0.8f },
    { 375.0f, 10.0f, -305.0f, 0.6f },
    { 125.0f, 10.0f, -580.0f, 0.55f },
    { -725.0f, 10.0f, 775.0f, 0.35f },
    { -365.0f, 10.0f, 1075.0f, 0.7f },
    { -185.0f, 10.0f, 795.0f, 0.4f },
    { 240.0f, 10.0f, 820.0f, 0.55f },
    { 380.0f, 10.0f, 410.0f, 0.75f },
    { -1015.0f, 10.0f, 115.0f, 0.45f },
    { -530.0f, 10.0f, -715.0f, 0.95f },
    { -105.0f, 10.0f, -660.0f, 0.9f },
    { -25.0f, 10.0f, 1245.0f, 0.9f },
    { -375.0f, 10.0f, -795.0f, 0.75f },
    { -850.0f, 10.0f, -725.0f, 1.1f }
};

void groundPound_PostPlaceInit(void);

s16 HmfAnimLink(HmfData *model, u16 player, s16 bankNo, u8 *name);
extern u16 groundPound_PostNum;
extern omObjData *groundPound_ButterflyObj[];
typedef struct { char pad_00[0x29]; s8 nextState; u8 state; } ButterflyState;

// Frames that the butterflies still have to land.
extern s16 groundPound_LandTime;
void groundPound_ButterflyLandStart(void) {
    omObjData *obj;
    s32 i;

    groundPound_LandTime = 0x69;
    for (i = 0; i < groundPound_PostNum; i++) {
        obj = groundPound_ButterflyObj[i];
        ((ButterflyState *) obj->data)->nextState = 4;
        Hu3DModelAttrChange(obj->model[0], 4, 0);
    }
}

// 1 = all butterflies sit.
s32 groundPound_ButterflyLandCheck(void) {
    s32 result = 0;
    s32 i;

    for (i = 0; i < groundPound_PostNum; i++) {
        if (((ButterflyState *) groundPound_ButterflyObj[i]->data)->state != 1) {
            break;
        }
    }
    result += i == groundPound_PostNum;
    return result;
}

void groundPound_ButterflyAwayStart(s16 no) {
    ButterflyState *work = groundPound_ButterflyObj[no]->data;

    if (work->state == 1) {
        work->nextState = 3;
    }
}

// Gives the butterfly its bright texture for this frame.
void groundPound_ButterflyLightSet(s16 no) {
    omObjData *obj = groundPound_ButterflyObj[no];

    if (((ButterflyState *) obj->data)->state == 1) {
        obj->work[0] = 1;
    }
}

// Place at the nearest edge of the field.
void groundPound_ButterflyAwayPosGet(Vec *pos, Vec *awayPos) {
    f32 dx;
    f32 dz;
    f32 temp;

    temp = -1120.0f - pos->x;
    dx = 450.0f - pos->x;
    if (fabs(temp) < fabs(dx)) {
        dx = temp;
    }
    temp = -820.0f - pos->z;
    dz = 830.0f - pos->z;
    if (fabs(temp) < fabs(dz)) {
        dz = temp;
    }
    if (fabs(dx) < fabs(dz)) {
        dx += pos->x;
        dz = pos->z;
    } else {
        dx = pos->x;
        dz += pos->z;
    }
    awayPos->x = dx;
    awayPos->z = dz;
}

f32 Hu3DMotionTimeGet(s16 modelId);

// Moves forward and flutters up and down.
void groundPound_ButterflyMove(omObjData *obj, f32 angle, f32 speed, f32 minY, f32 goalY) {
    s32 random;
    f32 dist;
    f32 step;
    f32 time;

    random = (rand8() & 3) - 1;
    dist = speed + random;
    step = dist * sindf(angle);
    obj->trans.z -= dist * cosdf(angle);
    obj->trans.x -= step;
    time = Hu3DMotionTimeGet(obj->model[0]);
    random = rand8() & 0xFF;
    step = (random & 7) + 1;
    random >>= 3;
    step += random & 7;
    if (time < 8.0f) {
        obj->trans.y = step + obj->trans.y;
        if (goalY + 30.0f < obj->trans.y) {
            obj->trans.y = obj->trans.y - step - step;
        }
    } else {
        obj->trans.y -= step;
        if (obj->trans.y < goalY - 15.0f) {
            obj->trans.y = step + (step + obj->trans.y);
        }
        if (obj->trans.y < minY) {
            obj->trans.y = minY;
        }
    }
}

// Turns angle to the direction dx, dz.
f32 groundPound_AngleTurn(s32 fastF, f32 angle, f32 dx, f32 dz) {
    f32 diff = atan2df(dx, dz) - angle;
    s32 negative = 0;
    f32 size;

    if (diff < 0.0f) {
        negative = 1;
    }
    size = fabsf(diff);
    if (size > 180.0f) {
        size = 360.0f - size;
        negative--;
    }
    diff = 6.0f;
    if (fastF != 0) {
        diff = 24.0f;
    }
    if (size > diff) {
        size = diff;
    }
    if (negative != 0) {
        angle -= size;
    } else {
        angle += size;
    }
    return angle;
}

typedef struct { char pad_00[0x24]; u16 timer; s16 swayDir; } SwayWork;

// Turns left or right for a random time.
f32 groundPound_ButterflySway(SwayWork *work, f32 angle) {
    s32 random;

    if (work->timer-- == 0) {
        if (work->swayDir != 0) {
            work->timer = 6;
            work->swayDir = 0;
        } else {
            random = rand8() & 0xFF;
            work->timer = (random & 3) + 2 + ((random >> 2) & 3);
            if (work->timer & 1) {
                work->swayDir = 1;
            } else {
                work->swayDir = -1;
            }
        }
    }
    if (work->swayDir < 0) {
        angle -= 6.0f;
    } else if (work->swayDir != 0) {
        angle += 6.0f;
    }
    if (angle < -180.0f) {
        angle += 360.0f;
    } else if (angle > 180.0f) {
        angle -= 360.0f;
    }
    return angle;
}

typedef struct { char pad_00[0x24]; u16 timer; } RestWork;
void Hu3DMotionCopy(s16 modelId, s16 srcId);

// Moves its wings every 120 frames.
f32 groundPound_ButterflySit(omObjData *obj, f32 angle) {
    RestWork *work = obj->data;

    if (work->timer-- == 0) {
        work->timer = 120;
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    }
    return angle;
}

typedef struct { char pad_00[4]; f32 awayY; char pad_08[4]; Vec postPos; char pad_18[4]; f32 speed; } FlyWork;

f32 groundPound_ButterflyFly(omObjData *obj, f32 angle) {
    FlyWork *work = obj->data;
    f32 dx = obj->trans.x - work->postPos.x;
    f32 dz = obj->trans.z - work->postPos.z;

    if (dx * dx + dz * dz > 57600.0f) {
        angle = groundPound_AngleTurn(0, angle, dx, dz);
    }
    angle = groundPound_ButterflySway(work, angle);
    groundPound_ButterflyMove(obj, angle, work->speed, work->postPos.y, work->awayY);
    return angle;
}

typedef struct { f32 awayX; f32 awayY; f32 awayZ; f32 postX; f32 postY; f32 postZ; char pad_18[4]; f32 speed; char pad_20[4]; s16 timer; char pad_26[4]; s8 state; } LandWork;

// Flies to the post and sits down.
f32 groundPound_ButterflyLand(omObjData *obj, f32 angle) {
    LandWork *work = obj->data;
    f32 dx = obj->trans.x - work->postX;
    f32 dz = obj->trans.z - work->postZ;
    f32 value = dx * dx + dz * dz;
    f32 dist;
    s32 isNear;

    if (value < 196.0f) {
        work->state = 1;
        work->awayX = work->postX;
        work->awayY = work->postY;
        work->awayZ = work->postZ;
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        Hu3DMotionAttrChange(obj->model[0], 2, 0);
        work->timer = 120;
    } else {
        dist = kmc_sqrtf(value);
        if (value < 3600.0f) {
            if (dist > 0.01f) {
                value = (work->awayY - work->postY) / dist;
                work->awayY -= value;
            }
        }
        isNear = groundPound_LandTime < 25;
        if (groundPound_LandTime < 48) {
            angle = groundPound_AngleTurn(isNear, angle, dx, dz);
        } else if (value > 57600.0f) {
            angle = groundPound_AngleTurn(isNear, angle, dx, dz);
        }
        if (groundPound_LandTime != 0) {
            if (dist / work->speed > groundPound_LandTime - 15) {
                work->speed = dist / groundPound_LandTime;
            } else {
                angle = groundPound_ButterflySway(work, angle);
            }
        }
        groundPound_ButterflyMove(obj, angle, work->speed, work->postY, work->awayY);
    }
    return angle;
}

typedef struct {
    /* 0x00 */ f32 awayX;
    /* 0x04 */ f32 awayY;
    /* 0x08 */ f32 awayZ;
    /* 0x0C */ char pad_0C[4];
    /* 0x10 */ f32 postY;
    /* 0x14 */ char pad_14[8];
    /* 0x1C */ f32 speed;
    /* 0x20 */ char pad_20[10];
    /* 0x2A */ s8 state;
} AwayWork;

// Flies out of the picture.
f32 groundPound_ButterflyAway(omObjData *obj, f32 angle) {
    f32 newAngle;
    f32 posY;
    f32 dz;
    f32 dx;
    AwayWork *work;

    work = obj->data;
    dx = obj->trans.x - work->awayX;
    dz = obj->trans.z - work->awayZ;
    if (((dx * dx) + (dz * dz)) < 1024.0f) {
        work->state = 0;
        Hu3DMotionAttrChange(*obj->model, 2, 0);
        Hu3DModelAttrChange(*obj->model, 4, 4);
        return angle;
    }
    posY = obj->trans.y;
    if (posY < work->awayY) {
        obj->trans.y = posY + 12.0f;
    }
    newAngle = groundPound_ButterflySway(work, groundPound_AngleTurn(0, angle, dx, dz));
    groundPound_ButterflyMove(obj, newAngle, work->speed, work->postY, work->awayY);
    return newAngle;
}

typedef struct {
    f32 x;
    f32 z;
    u16 flags;
    s16 no;
} PostEntry;
extern PostEntry groundPound_PointedPost[];
// flags: 1 = the post exists, 2 = it was pounded. no = number of its butterfly.
typedef struct { f32 x; f32 z; u16 flags; u16 no; } Post;
extern Post groundPound_FlatPost[];
// kind: 0 = flat post, 1 = pointed post.
typedef struct { u8 kind; u8 index; } PostCell;
extern PostCell groundPound_PostList[];
// Butterflies created so far.
extern u16 groundPound_ButterflyNum;
// Four butterflies that are already in the air at the start.
extern u8 groundPound_FlyFirstNo[];

// state: 0 = gone, 1 = sits, 2 = flies around the post, 3 = flies away, 4 = lands.
typedef struct { Vec awayPos; Vec postPos; f32 angle; f32 speed; s16 animNo; s16 colorNo; s16 timer; char pad_26[3]; u8 nextState; u8 state; } ButterflyWork;
extern s16 groundPound_ButterflyAnim[];
// Second entry of ButterflyAnim.
extern u16 groundPound_ButterflyLightAnim[];
void HmfAnimKill(s16 player);

// Runs one butterfly: it sits, flies to a post or flies away.
void groundPound_ButterflyMain(omObjData *obj) {
    ButterflyWork *work = obj->data;
    f32 angle = work->angle;
    f32 x;

    if (work->nextState != 0) {
        switch (work->nextState) {
            case 4:
                work->speed *= 1.5f;
                break;
            case 3:
                work->timer = 12;
                groundPound_ButterflyAwayPosGet(&work->postPos, &work->awayPos);
                work->awayPos.y = work->postPos.y + 120.0f;
                work->speed = 30.0f;
                Hu3DMotionCopy(obj->model[0], obj->motion[1]);
                Hu3DMotionAttrChange(obj->model[0], 2, 2);
                break;
        }
        work->state = work->nextState;
        work->nextState = 0;
    }
    if (work->state != 0) {
        angle = ((f32 (**)(omObjData *, f32)) groundPound_ButterflyFuncTbl)[work->state](obj, angle);
    }
    if (work->angle != angle) {
        work->angle = angle;
        x = sindf(angle) * 45.0f;
        omSetRot(obj, 90.0f - cosdf(angle) * 45.0f, x, angle);
    }
    if (obj->work[0] != obj->work[1]) {
        obj->work[1] = obj->work[0];
        if (obj->work[0] != 0) {
            HmfAnimKill(work->animNo);
            work->animNo = HmfAnimLink(HmfModelData[obj->model[0]].hmf, groundPound_ButterflyLightAnim[work->colorNo], 0, "c130t000_DEF");
            Hu3DModelRemakeStatic(obj->model[0]);
        } else {
            HmfAnimKill(work->animNo);
            work->animNo = HmfAnimLink(HmfModelData[obj->model[0]].hmf, (u16) groundPound_ButterflyAnim[work->colorNo], 0, "c130t000_DEF");
            Hu3DModelRemakeStatic(obj->model[0]);
        }
    }
    obj->work[0] = 0;
}

typedef struct { Vec awayPos; Vec postPos; f32 angle; f32 speed; s16 animNo; s16 colorNo; s16 timer; s16 swayDir; u8 no; u8 nextState; u8 state; } ButterflyInitWork;
s32 groundPound_RandomGet(void);

// Loads a butterfly in a random color.
void groundPound_ButterflyInit(omObjData *obj) {
    ButterflyInitWork *work;
    Post *post;
    Vec *pos;
    Vec *postPos;
    void *data;
    s16 model;
    s32 found;
    s32 i;

    obj->data = HuMemAllocTag(sizeof(ButterflyInitWork), 0x7918);
    memset(obj->data, 0, sizeof(ButterflyInitWork));
    work = obj->data;
    if (groundPound_PostList[groundPound_ButterflyNum].kind == 0) {
        post = &groundPound_FlatPost[groundPound_PostList[groundPound_ButterflyNum].index];
    } else {
        post = &((Post *) groundPound_PointedPost)[groundPound_PostList[groundPound_ButterflyNum].index];
    }
    model = LoadFormFile(0x240002, 0x689);
    obj->model[0] = model;
    MotionRead(obj, 0, 0x240002);
    MotionRead(obj, 1, 0x240003);
    if (groundPound_ButterflyAnim[0] < 0) {
        for (i = 0; i < 6; i++) {
            data = DataRead(groundPound_ButterflyAnimFile[i]);
            groundPound_ButterflyAnim[i] = HmfAnimCreate((HmfData *) -1, data, 0, "c130t000_DEF");
            HuMemDirectFree(data);
        }
    }
    i = rand8() & 0xFF;
    work->colorNo = 0;
    if (i < 85) {
        work->colorNo = 2;
    } else if (i < 170) {
        work->colorNo = 4;
    }
    work->animNo = HmfAnimLink(HmfModelData[model].hmf, (u16) groundPound_ButterflyAnim[work->colorNo], 0, "c130t000_DEF");
    Hu3DModelRemakeStatic(model);
    Hu3DMotionCopy(model, obj->motion[1]);
    Hu3DMotionAttrChange(model, 2, 2);
    i = (u8) (rand8() % 10);
    i *= 2;
    Hu3DMotionTimeSet(model, i);
    omSetRot(obj, 20.0f, 0.0f, 0.0f);
    i = (u32) groundPound_RandomGet() % 360;
    i -= 180;
    work->angle = i;
    i = rand8() & 0xF;
    work->speed = (i + 32) / 4.0f;
    work->timer = 8;
    work->no = groundPound_ButterflyNum;
    work->swayDir = 0;
    work->nextState = 0;
    obj->work[0] = 0;
    obj->work[1] = 0;
    pos = &work->awayPos;
    postPos = &pos[1];
    postPos->x = post->x;
    postPos->y = 180.0f;
    postPos->z = post->z + 90.0f;
    found = 0;
    for (i = 0; i < 4; i++) {
        if (groundPound_FlyFirstNo[i] == groundPound_ButterflyNum) {
            found++;
            break;
        }
    }
    if (found) {
        pos->x = postPos->x;
        pos->z = postPos->z;
        work->state = 2;
    } else {
        work->state = 0;
        groundPound_ButterflyAwayPosGet(postPos, pos);
    }
    pos->y = postPos->y + 60.0f;
    omSetTra(obj, pos->x, pos->y, pos->z);
    obj->func_ptr = groundPound_ButterflyMain;
    groundPound_ButterflyNum++;
}

typedef struct { omObjData *stage; omObjData *flatPost; omObjData *pointedPost; } StageObjs;
// Always 0.
extern u16 groundPound_FieldNo;
// Set, but never read.
extern s16 groundPound_UnusedValue[];
extern StageObjs groundPound_StageObj;

void groundPound_StageInit(omObjData *arg0);
void groundPound_FlatPostInit(omObjData *arg0);
void groundPound_PointedPostInit(omObjData *arg0);
// Chooses the places of the posts at random and creates the objects.
void groundPound_StageCreate(void) {
    s32 i;
    s32 j;
    s32 value;

    groundPound_FieldNo = 0;
    groundPound_PostNum = 0;
    groundPound_ButterflyNum = 0;
    for (i = 0; i < 16; i++) {
        groundPound_ButterflyObj[i] = NULL;
    }
    groundPound_UnusedValue[0] = -1;
    groundPound_UnusedValue[1] = -1;
    for (i = 0; i < 6; i++) {
        groundPound_ButterflyAnim[i] = -1;
    }
    groundPound_StageObj.stage = omAddObj(4, 0x18, 0, -1, groundPound_StageInit);
    groundPound_PostPlaceInit();
    groundPound_StageObj.flatPost = omAddObj(4, 7, 0, -1, groundPound_FlatPostInit);
    groundPound_StageObj.pointedPost = omAddObj(4, 9, 0, -1, groundPound_PointedPostInit);
    for (i = 0; i < 4; i++) {
        groundPound_FlyFirstNo[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        do {
            value = (rand8() & 0xFF) % groundPound_PostNum;
            if (i != 0) {
                for (j = 0; j < i; j++) {
                    if (groundPound_FlyFirstNo[j] == value) {
                        break;
                    }
                }
                if (j != i) {
                    value = 1;
                    continue;
                }
            }
            groundPound_FlyFirstNo[i] = value;
            value = 0;
        } while (value);
    }
    for (i = 0; i < groundPound_PostNum; i++) {
        groundPound_ButterflyObj[i] = omAddObj(8, 8, 2, -1, groundPound_ButterflyInit);
    }
}

void groundPound_StageMain(void) {
    if (groundPound_LandTime != 0) {
        groundPound_LandTime -= 1;
    }
}

typedef struct { s32 unk_00; s8 unk_04; s8 floorNo; char pad_06[0x26]; } StageWork;
extern omObjData *MgFloorObjs[];

// The ground and 18 trees.
void groundPound_StageInit(omObjData *obj) {
    StageWork *work;
    s16 source;
    s16 model;
    s32 count;
    u32 i;

    obj->model[0] = ModelRead(0x370000, 0x699);
    obj->scale.y = 0.0001f;
    obj->trans.y = -1.3f;
    source = obj->model[1] = ModelRead(0x1D0004, 0x699);
    count = 2;
    Hu3DModelPosSet(source, 265.0f, 10.0f, -660.0f);
    Hu3DModelScaleSet(source, 1.6f, 1.6f, 1.6f);
    for (i = 0; i < 17; i++) {
        model = obj->model[count++] = Hu3DModelLink(source);
        Hu3DModelPosSet(model, groundPound_TreePlaceTbl[i].x, groundPound_TreePlaceTbl[i].y, groundPound_TreePlaceTbl[i].z);
        Hu3DModelScaleSet(model, groundPound_TreePlaceTbl[i].scale, groundPound_TreePlaceTbl[i].scale, groundPound_TreePlaceTbl[i].scale);
    }
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = obj;
    work = obj->data = HuMemAllocTag(0x2C, 0x7918);
    memset(work, 0, 0x2C);
    work->unk_04 = 1;
    work->floorNo = 0;
    MgObjBoxSet(obj, 0.0f, -950.0f, -600.0f, 310.0f, 600.0f);
    MgObjNoBounceSet(obj);
    obj->func_ptr = groundPound_StageMain;
}

// Links one model for every post of the list.
s32 groundPound_PostModelCreate(omObjData *obj, s32 no, Post *post, s32 file, s32 attr, s32 max) {
    while ((post->flags != 0) & (no < max)) {
        if (no == 0) {
            obj->model[0] = ModelRead(file, attr);
            obj->trans.x = post->x;
            obj->trans.y = 0.0f;
            obj->trans.z = post->z;
        } else {
            obj->model[no] = Hu3DModelLink(obj->model[0]);
            Hu3DModelPosSet(obj->model[no], post->x, 0.0f, post->z);
        }
        post++;
        no++;
    }
    return no;
}

// Counts down while a flat post goes into the ground.
extern u8 groundPound_FlatPostSink[];

// Moves the pounded posts down.
void groundPound_FlatPostMain(omObjData *obj) {
    s16 *model = obj->model;
    Post *post = groundPound_FlatPost;
    u8 *sink = groundPound_FlatPostSink;
    f32 y;
    s32 i;

    for (i = 0; i < 7; sink++, post++, i++, model++) {
        if (*sink != 0) {
            switch (*sink) {
                case 10:
                    *sink = 2;
                case 2:
                    y = -61.9f;
                    break;
                case 1:
                    y = -123.8f;
                    break;
            }
            if (i != 0) {
                Hu3DModelPosSet(*model, post->x, y, post->z);
            } else {
                obj->trans.y = y;
            }
            *sink -= 1;
        }
    }
}

void groundPound_FlatPostInit(omObjData *obj) {
    u8 *sink = groundPound_FlatPostSink;
    s32 i;

    for (i = 7; i != 0; i--) {
        *sink++ = 0;
    }
    groundPound_PostModelCreate(obj, 0, groundPound_FlatPost, 0x240001, 0x699, 7);
    obj->func_ptr = groundPound_FlatPostMain;
}

void groundPound_PointedPostInit(omObjData *obj) {
    groundPound_PostModelCreate(obj, 0, groundPound_PointedPost, 0x240000, 0x699, 9);
    obj->func_ptr = NULL;
}

extern PostCell groundPound_PostGrid[][4];
extern Vec groundPound_PlayerStartPos;

// Puts the flat and the pointed posts in random order on the field.
void groundPound_PostPlaceInit(void) {
    u8 kinds[16];
    Vec pos;
    FieldData *field = &groundPound_FieldTbl[groundPound_FieldNo];
    s32 i;
    u8 *kindPtr;
    s32 j;
    s32 flatNo;
    s32 pointedNo;
    s32 index;
    u8 count;
    u8 kind;

    groundPound_PlayerStartPos.x = field->playerX;
    groundPound_PlayerStartPos.y = 0.0f;
    groundPound_PlayerStartPos.z = field->playerZ;
    kindPtr = kinds;
    for (i = 0; i < field->pointedNum; i++) {
        *kindPtr++ = 1;
    }
    for (; i < 16; i++) {
        *kindPtr++ = 0;
    }
    count = field->rows * field->columns;
    index = 64;
    do {
        index--;
        i = rand8() % count;
        j = rand8() % count;
        kind = kinds[i];
        kinds[i] = kinds[j];
        kinds[j] = kind;
    } while (index != 0);
    count = 0;
    flatNo = 0;
    pointedNo = 0;
    pos.z = field->startZ;
    for (j = 0; j < field->rows; j++) {
        pos.x = field->startX;
        for (i = 0; i < field->columns; i++) {
            groundPound_PostGrid[i][j].kind = kind = kinds[count];
            if (kind == 0) {
                groundPound_PostGrid[i][j].index = flatNo;
                groundPound_FlatPost[flatNo].x = pos.x;
                groundPound_FlatPost[flatNo].z = pos.z;
                groundPound_FlatPost[flatNo].flags = 1;
                groundPound_FlatPost[flatNo].no = groundPound_PostNum;
                index = flatNo++;
            } else {
                groundPound_PostGrid[i][j].index = pointedNo;
                groundPound_PointedPost[pointedNo].x = pos.x;
                groundPound_PointedPost[pointedNo].z = pos.z;
                groundPound_PointedPost[pointedNo].flags = 1;
                groundPound_PointedPost[pointedNo].no = groundPound_PostNum;
                index = pointedNo++;
            }
            groundPound_PostList[groundPound_PostNum].kind = kind;
            groundPound_PostList[groundPound_PostNum].index = index;
            groundPound_PostNum++;
            pos.x += field->stepX;
            count++;
        }
        pos.z += field->stepZ;
    }
    for (; flatNo < 7; flatNo++) {
        groundPound_FlatPost[flatNo].flags = 0;
    }
    for (; pointedNo < 9; pointedNo++) {
        groundPound_PointedPost[pointedNo].flags = 0;
    }
}

// x beside the posts, if the player stands behind a column of posts. 0 = the player can stay.
f32 groundPound_WalkGoalXGet(omObjData *player) {
    f32 result = 0.0f;
    FieldData *field = &groundPound_FieldTbl[groundPound_FieldNo];
    f32 left;
    f32 x;
    f32 limit;
    s32 i;

    limit = field->startZ + field->rows * field->stepZ;
    if (player->trans.z < limit) {
        left = field->startX;
        limit = left + 80.0f;
        left -= 80.0f;
        x = player->trans.x;
        for (i = 0; i < field->columns; i++, left += field->stepX, limit += field->stepX) {
            if ((i == 0) & (x < limit)) {
                result = limit - 20.0f;
                break;
            }
            if ((i == field->columns - 1) & (left < x)) {
                result = left + 20.0f;
                break;
            }
            if ((left < x) & (x < limit)) {
                if (x - left > limit - x) {
                    result = limit - 20.0f;
                } else {
                    result = left + 20.0f;
                }
                break;
            }
        }
    }
    return result;
}
