// The unused tongue minigame: the players, the result and the computer players.
#include "common.h"
#include "UnusedMinigame1.h"

// The end of unusedMinigame1_TongueTexName0, see 111890.c.
const char unusedMinigame1_TongueTexName0End[] = "F";

extern const char unusedMinigame1_TongueTexName4[];
extern const char unusedMinigame1_TongueTexName5[];
extern const char unusedMinigame1_TongueTexName3[];
extern const char unusedMinigame1_TongueTexName2[];
extern const char unusedMinigame1_TongueTexName1[];

f32 unusedMinigame1_RiderScaleY[] = { 1.0f, 1.0f, 1.0f, 0.9f, 0.8f, 0.7f }; // height of the rider for each character

s32 unusedMinigame1_TongueTexNames[] = {
    (s32) &unusedMinigame1_TongueTexName1, (s32) &unusedMinigame1_TongueTexName2, (s32) &unusedMinigame1_TongueTexName3,
    (s32) &unusedMinigame1_TongueTexName5, (s32) &unusedMinigame1_TongueTexName4,
};

u8 unusedMinigame1_BabyAnimBanks[] = { 2, 1, 0, 4, 3, 0, 0, 0 };

Vec unusedMinigame1_PlayerPos[] = {
    { -406.5f, 298.7f, -45.0f },
    { -406.5f, 298.7f, 155.0f },
    { -406.5f, 298.7f, 355.0f },
    { -406.5f, 298.7f, 555.0f },
    { 0.0f, 0.0f, 0.0f },
};

// Loads the Yoshi, the rider, the tongue and the baby of a player. A player with Yoshi has no rider.
void unusedMinigame1_PlayerInit(omObjData *obj) {
    YoshiWork *work;
    Vec3f *pos;
    void *data;
    s32 dir;
    s32 file;
    s32 i;
    u16 mdl;
    s16 anm;
    s8 chr;
    u8 kind;

    chr = GwPlayer[unusedMinigame1_PlayerNo].character;
    dir = CharFileNoTbl[chr].motionDir;
    file = CharFileNoTbl[chr].model[0];
    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    obj->data = HuMemAllocTag(0x24, 0x7918);
    memset(obj->data, 0, 0x24);
    work = obj->data;
    pos = &unusedMinigame1_PlayerPos[unusedMinigame1_PlayerNo];
    if (chr == 3) {
        kind = 4;
    } else {
        kind = unusedMinigame1_ColorOrder[unusedMinigame1_ColorNo];
    }
    if (unusedMinigame1_TongueTexModel < 0) {
        mdl = ModelRead2(0x1A0005, 0x289);
        obj->model[6] = mdl;
        unusedMinigame1_TongueTexModel2 = mdl;
        unusedMinigame1_TongueTexModel = mdl;
        Hu3DModelAttrChange(mdl, 4, 4);
    }
    mdl = LoadFormFile(0x1A0004, 0x289);
    obj->model[0] = mdl;
    omSetTra(obj, pos->x, pos->y, pos->z);
    Hu3DMotionAttrChange(mdl, 8, 8);
    if (unusedMinigame1_TongueTexModel >= 0) {
        Hu3DModelTexReplace(mdl, unusedMinigame1_TongueTexName0, unusedMinigame1_TongueTexNames[kind]);
        Hu3DModelRemakeStatic(mdl);
        Hu3DModelDynamicFree(mdl);
    }
    if (chr != 3) {
        mdl = LoadFormFile(dir | file, 0x299);
        obj->model[2] = mdl;
        MotionRead(obj, 1, dir | 0x6B);
        Hu3DMotionCopy(mdl, obj->motion[1]);
        Hu3DMotionAttrChange(mdl, 8, 8);
        Hu3DModelScaleSet(mdl, 1.0f, unusedMinigame1_RiderScaleY[chr], 1.0f);
        Hu3DModelPosSet(mdl, pos->x, pos->y + 20.0f, pos->z);
    }
    if (unusedMinigame1_LinkModels.shadow < 0) {
        mdl = ModelRead2(6, 0x289);
        unusedMinigame1_LinkModels.shadow = mdl;
    } else {
        mdl = Hu3DModelLink(unusedMinigame1_LinkModels.shadow);
    }
    obj->model[1] = mdl;
    MgModelVtxBufCopy(mdl);
    Hu3DModelPosSet(mdl, pos->x + 10.0f, pos->y, pos->z);
    if (chr != 3) {
        Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    } else {
        Hu3DModelScaleSet(mdl, 0.8f, 1.0f, 0.8f);
    }
    if (unusedMinigame1_LinkModels.tongue < 0) {
        mdl = ModelRead2(0x1A0003, 0x289);
        unusedMinigame1_LinkModels.tongue = mdl;
    } else {
        mdl = Hu3DModelLink(unusedMinigame1_LinkModels.tongue);
    }
    obj->model[3] = mdl;
    Hu3DModelPosSet(mdl, pos->x + 60.0f, pos->y + 40.0f, pos->z);
    mdl = LoadFormFile(0x1A000A, 0x289);
    obj->model[5] = mdl;
    Hu3DModelPosSet(mdl, pos->x + 130.0f, pos->y + 80.0f, pos->z);
    HmfModelObjAttrSet(mdl, 0x70000000, 0x70000000);
    if (unusedMinigame1_BabyAnim < 0) {
        data = DataRead(0x1A000C);
        anm = HmfAnimCreate(HmfModelData[(s16) mdl].hmf, data, 0, "baby2_DEF");
        unusedMinigame1_BabyAnim = anm;
        HuMemDirectFree(data);
    } else {
        anm = HmfAnimLink(HmfModelData[(s16) mdl].hmf, unusedMinigame1_BabyAnim, 0, "baby2_DEF");
    }
    HmfAnimBankSet(anm, unusedMinigame1_BabyAnimBanks[kind]);
    work->babyAnim = anm;
    if (unusedMinigame1_NoTearsAnim < 0) {
        data = DataRead(0x1A000F);
        anm = HmfAnimCreate(HmfModelData[(s16) mdl].hmf, data, 0, "namida_IA44");
        unusedMinigame1_NoTearsAnim = anm;
        HuMemDirectFree(data);
    } else {
        anm = HmfAnimLink(HmfModelData[(s16) mdl].hmf, unusedMinigame1_NoTearsAnim, 0, "namida_IA44");
    }
    work->tearsAnim = anm;
    Hu3DModelRemakeStatic(mdl);
    MotionRead(obj, 2, 0x1A000B);
    work->color = kind;
    work->chr = chr;
    work->playerNo = unusedMinigame1_PlayerNo;
    work->flags = 0;
    work->posX = pos->x;
    work->posY = pos->y;
    work->posZ = pos->z;
    work->port = GwPlayer[work->playerNo].port;
    work->time = 0;
    unusedMinigame1_ColorNo++;
    unusedMinigame1_PlayerNo++;
    obj->func_ptr = unusedMinigame1_PlayerMain;
}

// Adds the four players.
void unusedMinigame1_PlayerCreate(void) {
    s32 i;

    D_800F9468_UnusedMinigame1 = -1;
    unusedMinigame1_BabyAnim = -1;
    unusedMinigame1_TongueTexModel = -1;
    unusedMinigame1_ColorNo = 0;
    for (i = 0; i < 8; i++) {
        unusedMinigame1_ModelNos[i] = -1;
    }
    unusedMinigame1_StartSoundF = 0;
    unusedMinigame1_PlayerNo = 0;
    for (i = 0; i < 4; i++) {
        unusedMinigame1_PlayerObjs[i] = omAddObj(8, 8, 4, -1, unusedMinigame1_PlayerInit);
    }
}

// The part of YoshiWork that ResultExec reads.
typedef struct YoshiWorkPart {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ f32 tongueX;
    /* 0x14 */ char unk_14[0xE];
    /* 0x22 */ s8 chr;
} YoshiWorkPart;

// Gives 10 coins to the nearest players and shows the message.
void unusedMinigame1_ResultExec(void) {
    s32 dist[4];
    s32 winners[4];
    s32 chars[4];
    YoshiWorkPart *work;
    s32 min;
    s32 n;
    s32 i;

    min = 10000;
    n = 0;
    for (i = 0; i < 4; i++) {
        work = unusedMinigame1_PlayerObjs[i]->data;
        dist[i] = 344.0f - work->tongueX;
        if ((dist[i] >= 0) && (dist[i] < 40)) {
            if (dist[i] < min) {
                min = dist[i];
                winners[0] = i;
                chars[0] = work->chr;
                n = 1;
            } else if (dist[i] == min) {
                winners[n] = i;
                chars[n] = work->chr;
                n++;
            }
        }
    }
    if (n != 0) {
        for (i = 0; i < n; i++) {
            GwPlayer[winners[i]].coins_mg += 10;
        }
        switch (n) {
        case 1:
            GMesCreate(4, chars[0]);
            break;
        case 2:
            GMesCreate(0xF, chars[0], chars[1]);
            break;
        case 3:
            GMesCreate(0x13, chars[0], chars[1], chars[2]);
            break;
        case 4:
            GMesCreate(4, 6);
            break;
        }
        PlayMusic(0x32);
    } else {
        GMesCreate(0x11);
        PlayMusic(0x34);
    }
}

// Writes the distance above each tongue and sets the face of the baby.
void unusedMinigame1_ResultShow(omObjData *obj) {
    Vec vec;
    Vec vec2;
    YoshiWork *work;
    s32 left;
    s32 x;
    s32 y;
    s32 near;
    s16 mdl;
    void *data;

    work = obj->data;
    vec.x = work->tongueX;
    vec.y = work->posY + 80.0f;
    vec.z = work->posZ;
    unusedMinigame1_ScreenPosGet(0, &vec, &vec2);
    x = (s32) vec2.x + 0xA0;
    y = (s32) vec2.y + 0x68;
    left = 344.0f - work->tongueX;
    fontcolor = 0xF;
    near = 0;
    if (left < 0) {
        sprintf(pfStrBuf, (s8 *) "TOO LATE!");
        if (x > 0x108) {
            x = 0x108;
        }
        print8((x - 0x20), y, (s32) pfStrBuf);
    } else if (left < 2) {
        sprintf(pfStrBuf, (s8 *) "JUST!");
        print8((x - 0x18), y, (s32) pfStrBuf);
        near++;
    } else if (left < 0x28) {
        sprintf(pfStrBuf, (s8 *) "%d LEFT", left);
        print8((x - 0x18), y, (s32) pfStrBuf);
        near++;
    } else {
        sprintf(pfStrBuf, (s8 *) "TOO FAR!");
        if (x < 0x30) {
            x = 0x30;
        }
        print8((x - 0x20), y, (s32) pfStrBuf);
    }
    if (!(work->flags & 4)) {
        if (near != 0) {
            HmfAnimBankSet(work->babyAnim, unusedMinigame1_BabyAnimBanks[work->color] + 5);
        } else {
            mdl = obj->model[5];
            HmfAnimKill(work->tearsAnim);
            if (unusedMinigame1_TearsAnim < 0) {
                data = DataRead(0x1A000E);
                unusedMinigame1_TearsAnim = HmfAnimCreate(HmfModelData[mdl].hmf, data, 0, "namida_IA44");
                HuMemDirectFree(data);
            } else {
                HmfAnimLink((s32) HmfModelData[mdl].hmf, unusedMinigame1_TearsAnim, 0, "namida_IA44");
            }
            Hu3DMotionCopy(mdl, obj->motion[2]);
            Hu3DMotionAttrChange(mdl, 2, 2);
            HmfAnimBankSet(work->babyAnim, unusedMinigame1_BabyAnimBanks[work->color] + 0xA);
            Hu3DModelRemakeStatic(mdl);
        }
        work->flags |= 4;
    }
}

// Runs a player every frame: the tongue grows until A is pressed.
void unusedMinigame1_PlayerMain(omObjData *obj) {
    YoshiWork *work;
    s32 isPressed;

    work = obj->data;
    switch (mgPlayStat) {
    case 1:
        work->time++;
        if (work->time == 0x14) {
            if (!(unusedMinigame1_StartSoundF & 1)) {
                unusedMinigame1_StartSoundF |= 1;
                HuAudFXPlayPlayerChecked(0, 0);
            }
            HuAudFXPlayPlayerChecked(0, work->playerNo);
            work->flags = 1;
        }
        if (!(work->flags & 2)) {
            Hu3DMotionAttrChange(obj->model[0], 8, 0);
            Hu3DMotionAttrChange(obj->model[2], 8, 0);
            work->flags |= 2;
        }
        if (work->flags & 1) {
            isPressed = 0;
            if (GwPlayer[work->playerNo].flags & 1) {
                isPressed = unusedMinigame1_ComMain(obj);
            } else {
                isPressed += ContBtn[work->port] >> 0xF;
            }
            if (isPressed != 0) {
                HuAudFXPlayPlayerChecked(0, work->playerNo);
                work->flags &= 0xFFFE;
                return;
            }
            work->tongueScale = unusedMinigame1_TongueScale;
            Hu3DModelScaleSet(obj->model[3], unusedMinigame1_TongueScale, 1.0f, 1.0f);
            work->tongueX = (unusedMinigame1_TongueScale * 70.0f) + 60.0f + work->posX;
            Hu3DModelPosSet(obj->model[5], work->tongueX, work->posY + 80.0f, work->posZ);
            return;
        }
        return;
    case 2:
        unusedMinigame1_ResultShow(obj);
        break;
    }
}

// Returns 1 when a computer player stops the tongue. The chance depends on the distance.
s32 unusedMinigame1_ComMain(omObjData *obj) {
    YoshiWork *work;
    s32 ret;
    s32 left;
    u32 chance;
    u8 r;

    work = obj->data;
    ret = 0;
    r = rand8();
    left = 344.0f - work->tongueX;
    chance = 0;
    if (left < -4) {
        chance = 0x20;
    } else if (left < 0xC) {
        chance = 0x48;
    } else if (left < 0x32) {
        chance = 0x28;
    }
    ret += r < chance;
    return ret;
}

// Returns 1 when the riders have finished their first motion.
s32 unusedMinigame1_RiderMotionCheck(void) {
    omObjData *obj;
    s32 ret;
    s16 mdl;

    for (ret = 0; ret < 4; ret++) {
        obj = unusedMinigame1_PlayerObjs[ret];
        if (((s8 *) obj->data)[0x22] != 3) {
            break;
        }
    }
    mdl = obj->model[2];
    ret = 0;
    if (mdl != 0) {
        if (Hu3DMotionTimeGet(mdl) >= Hu3DModelMotionMaxTimeGet(mdl)) {
            ret = 1;
        }
    }
    return ret;
}
