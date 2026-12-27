// The title screen. Opening: the logo flies in turning, two ribbons cross in front of it and it stays as ten letters.
// Then the picture waits for START. START in the opening skips it.

#include "common.h"
#include "314950.h"

// 0 = logo parts hidden, 1 = shown, 2 = the letters fly to the logo, 3 = they follow it one after another.
s32 pressStartScreen_LetterMode = 0;
// Cleared when the music ends without START; the logos are shown again then.
s32 pressStartScreen_StartF = 300;

Vec3f pressStartScreen_LetterStartPosTbl[] = {
    { 0.0f, 100.0f, 3500.0f },
    { 0.0f, -100.0f, 3500.0f },
    { 0.0f, 300.0f, 3500.0f },
    { 0.0f, -300.0f, 3500.0f },
    { 0.0f, 300.0f, 3500.0f },
    { 0.0f, -300.0f, 3500.0f },
    { 0.0f, 300.0f, 3500.0f },
    { 0.0f, 100.0f, 3500.0f },
    { 0.0f, -100.0f, 3500.0f },
    { 0.0f, 100.0f, 3500.0f }
};

f32 pressStartScreen_LetterStartRotTbl[] = { 5.0f, -5.0f, 5.0f, -5.0f, 5.0f, -5.0f, 5.0f, -5.0f, 5.0f, -5.0f };
// The outer letters follow more slowly.
f32 pressStartScreen_LetterDelayTbl[] = { 8.0f, 7.0f, 6.0f, 4.0f, 2.0f, 2.0f, 4.0f, 6.0f, 7.0f, 8.0f };
s32 pressStartScreen_LetterTime = 0;
f32 pressStartScreen_WaveTime = 0.0f;

void pressStartScreen_VtxWaveSet(HmfData *arg0, f32 arg1, s16 arg2);

typedef struct RibbonObj1 {
/* 0x00 */ char pad_00[0x20];
/* 0x20 */ f32 posZ;
/* 0x24 */ char pad_24[0x1C];
/* 0x40 */ s16 *model;
} RibbonObj1;

// model[0] is the golden logo, model[1] and [2] are two parts behind the letters, model[3] to [12] are the letters.
extern omObjData *pressStartScreen_LogoObj;

typedef struct RibbonObj2 {
/* 0x00 */ char pad_00[0x20];
/* 0x20 */ f32 posZ;
/* 0x24 */ char pad_24[0x1C];
/* 0x40 */ s16 *model;
} RibbonObj2;

void pressStartScreen_ExitMain(void);
void MBWipeSprKill(void);

typedef struct SprImage {
    u8 *pixels;
    s16 width;
    s16 height;
} SprImage;

typedef struct SprRes {
    SprImage *images;
} SprRes;

typedef struct SprMember {
    char unk_00[0x4C];
    SprRes *res;
} SprMember;

SprMember *HuSprGet(s16 group, s16 member);
void *DataReadTemp(s32);
void DataCloseTemp(void *);
void pressStartScreen_LogoMain(omObjData *arg0);
void pressStartScreen_ExitWatch(omObjData *arg0);
void pressStartScreen_Main(void);
void pressStartScreen_RibbonRMain(RibbonObj1 *arg0);
void pressStartScreen_RibbonLMain(RibbonObj2 *arg0);
s32 MBSavePadGet(void);
void MBMovieSprDispOn(void);

s32 GWPlayerPadInit(void);

// Sets up the title screen.
void pressStartScreen_OvlEntry(void) {
    s32 i;

    omSysPauseEnableFlag = 1;
    InitCameras(1);
    omInitObjMan(16, 4);
    HuWinInit();
    SLInitMesCreate();
    Hu3DBGColorSet(255, 255, 255);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    Hu3DCamSetPerspective(0, 30.0f, 100.0f, 9000.0f);
    CRot.x = CRot.y = CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = 0.0f;
    CZoom = 3400.0f;
    HmfLightDirSet(1, 0.0f, 30.0f, 115.0f);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightDirSet(2, -103.0f, -32.0f, -51.0f);
    HmfLightColorSet(2, 100, 80, 20);
    pressStartScreen_MainProcess = omAddPrcObj(pressStartScreen_Main, 10, 0, 0);
    omAddObj(1000, 0, 0, -1, pressStartScreen_ExitWatch);
    GWPlayerPadInit();
    pressStartScreen_LogoObj = omAddObj(1, 13, 0, -1, pressStartScreen_LogoMain);
    pressStartScreen_LogoObj->model[0] = LoadFormFile(0x90082, 0x2B9);
    pressStartScreen_LogoObj->model[1] = LoadFormFile(0x90083, 0x2B9);
    pressStartScreen_LogoObj->model[2] = LoadFormFile(0x90084, 0x2B9);
    Hu3DModelAttrChange(pressStartScreen_LogoObj->model[0], 4, 4);
    for (i = 0; i < 10; i++) {
        pressStartScreen_LogoObj->model[i + 3] = LoadFormFile((i + 0x78) | 0x90000, 0x2B9);
        Hu3DModelPosSet(pressStartScreen_LogoObj->model[i + 3], 0.0f, 0.0f, 4000.0f);
    }
    pressStartScreen_RibbonObjR = omAddObj(1, 1, 0, -1, pressStartScreen_RibbonRMain);
    pressStartScreen_RibbonObjR->model[0] = LoadFormFile(0x90085, 0x2B9);
    pressStartScreen_RibbonObjR->rot.x = 8.0f;
    pressStartScreen_RibbonObjR->rot.z = 45.0f;
    Hu3DModelVtxBufferCopy(pressStartScreen_RibbonObjR->model[0]);
    omSetStatBit(pressStartScreen_RibbonObjR, 0xA0);
    pressStartScreen_RibbonObjL = omAddObj(1, 1, 0, -1, pressStartScreen_RibbonLMain);
    pressStartScreen_RibbonObjL->model[0] = LoadFormFile(0x90085, 0x2B9);
    pressStartScreen_RibbonObjL->rot.x = 352.0f;
    pressStartScreen_RibbonObjL->rot.z = 135.0f;
    Hu3DModelVtxBufferCopy(pressStartScreen_RibbonObjL->model[0]);
    Hu3DModelAttrChange(pressStartScreen_RibbonObjR->model[0], 4, 4);
    Hu3DModelAttrChange(pressStartScreen_RibbonObjL->model[0], 4, 4);
    if (WipeColorR == 0xFF) {
        SetFadeInTypeAndTime(255, 1);
    } else {
        SetFadeInTypeAndTime(255, 30);
    }
}

// Places the logo and its letters.
void pressStartScreen_LogoMain(omObjData *obj) {
    s32 i;
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    // Both arms are the same; the compiler merges them after it has chosen the registers, and it chooses others without the if. w has no value yet here.
    if (w) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    } else {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    }
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
    if (pressStartScreen_LetterMode != 0) {
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        Hu3DModelAttrChange(obj->model[2], 4, 0);
    } else {
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        Hu3DModelAttrChange(obj->model[2], 4, 4);
    }
    if (pressStartScreen_LetterMode == 2) {
        pressStartScreen_LetterTime++;
        if (pressStartScreen_LetterTime > 15) {
            pressStartScreen_LetterTime = 15;
        }
        for (i = 0; i < 10; i++) {
            x = (pressStartScreen_LetterStartPosTbl[i].x - obj->trans.x) * (15 - pressStartScreen_LetterTime) / 15.0f;
            y = (pressStartScreen_LetterStartPosTbl[i].y - obj->trans.y) * (15 - pressStartScreen_LetterTime) / 15.0f;
            z = pressStartScreen_LetterStartPosTbl[i].z - obj->trans.z;
            w = z * (15 - pressStartScreen_LetterTime) / 15.0f;
            Hu3DModelPosSet(obj->model[i + 3], x + obj->trans.x, y + obj->trans.y, w + obj->trans.z);
            if (pressStartScreen_LetterStartRotTbl[i] > 0.0f) {
                z = pressStartScreen_LetterStartRotTbl[i] - pressStartScreen_LetterTime * 0.5f;
            } else {
                z = pressStartScreen_LetterStartRotTbl[i] + pressStartScreen_LetterTime * 0.5f;
            }
            if (z < 0.0f) {
                z += 360.0f;
            }
            Hu3DModelRotSet(obj->model[i + 3], 0.0f, 0.0f, z);
        }
    }
    if (pressStartScreen_LetterMode == 3) {
        for (i = 0; i < 10; i++) {
            pressStartScreen_LetterPosTbl[i].x += (pressStartScreen_LogoObj->trans.x - pressStartScreen_LetterPosTbl[i].x) / pressStartScreen_LetterDelayTbl[i];
            pressStartScreen_LetterPosTbl[i].y += (pressStartScreen_LogoObj->trans.y - pressStartScreen_LetterPosTbl[i].y) / pressStartScreen_LetterDelayTbl[i];
            pressStartScreen_LetterPosTbl[i].z += (pressStartScreen_LogoObj->trans.z - pressStartScreen_LetterPosTbl[i].z) / pressStartScreen_LetterDelayTbl[i];
            pressStartScreen_LetterRotTbl[i].x += (pressStartScreen_LogoObj->rot.x - pressStartScreen_LetterRotTbl[i].x) / pressStartScreen_LetterDelayTbl[i];
            pressStartScreen_LetterRotTbl[i].y += (pressStartScreen_LogoObj->rot.y - pressStartScreen_LetterRotTbl[i].y) / pressStartScreen_LetterDelayTbl[i];
            pressStartScreen_LetterRotTbl[i].z += (pressStartScreen_LogoObj->rot.z - pressStartScreen_LetterRotTbl[i].z) / pressStartScreen_LetterDelayTbl[i];
            Hu3DModelPosSet(obj->model[i + 3], pressStartScreen_LetterPosTbl[i].x, pressStartScreen_LetterPosTbl[i].y, pressStartScreen_LetterPosTbl[i].z);
            Hu3DModelRotSet(obj->model[i + 3], pressStartScreen_LetterRotTbl[i].x, pressStartScreen_LetterRotTbl[i].y, pressStartScreen_LetterRotTbl[i].z);
        }
    }
    if (pressStartScreen_LetterMode != 0) {
        for (i = 0; i < 10; i++) {
            Hu3DModelAttrChange(obj->model[i + 3], 4, 0);
        }
    } else {
        for (i = 0; i < 10; i++) {
            Hu3DModelAttrChange(obj->model[i + 3], 4, 4);
        }
    }
}

// Bends one part of a model like a flag in the wind.
void pressStartScreen_VtxWaveSet(HmfData *hmf, f32 time, s16 objNo) {

    HmfVtx *src;
    HmfVtx *dst;
    s16 count;
    s16 i;
    s16 x;
    s16 y;
    s16 z;
    f32 wave;

    src = &hmf->vtx[hmf->objs[objNo].vtxStart];
    dst = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[objNo].vtxStart];
    count = hmf->objs[objNo].vtxNum;
    for (i = 0; i < count; i++) {
        x = src->x;
        y = src->y;
        z = src->z;
        wave = cosdf((x - time) * 40.0f) * (40.0f - x);
        *dst = *src;
        dst->x = x;
        dst->y = y;
        dst->z = z + wave;
        src++;
        dst++;
    }
}

void pressStartScreen_ObjWaveSet(s16 modelNo, f32 time, s8 *objName) {
    s8 objNo;
    HmfData *hmf;

    hmf = HmfModelData[modelNo].hmf;
    objNo = Hu3DObjIndexGet(hmf, objName);
    if (objNo != -1) {
        pressStartScreen_VtxWaveSet(hmf, time, objNo);
    }
}
/* Warning: struct Hu3DMotionInfo is not defined (only forward-declared) */

void pressStartScreen_RibbonRMain(RibbonObj1 *obj) {
    pressStartScreen_ObjWaveSet(*obj->model, pressStartScreen_WaveTime, "01a_011");
    obj->posZ = pressStartScreen_LogoObj->trans.z + 100.0f;
}

void pressStartScreen_RibbonLMain(RibbonObj2 *obj) {
    pressStartScreen_ObjWaveSet(*obj->model, pressStartScreen_WaveTime, "01a_011");
    obj->posZ = pressStartScreen_LogoObj->trans.z + 200.0f;
}

void pressStartScreen_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        HuAudSeqFadeOut(0x28);
        WipeColorSet(0, 0, 0);
        InitFadeOut(0, 0x1E);
        obj->func_ptr = pressStartScreen_ExitMain;
    }
}

// After START the village comes next, otherwise the logos, which can be skipped then.
void pressStartScreen_ExitMain(void) {
    if (WipeStatGet() == 0) {
        MBWipeSprKill();
        HuWinAllKill();
        if (pressStartScreen_StartF != 0) {
            omOvlCallEx(0x69, 0, 0x91);
            return;
        }
        omOvlGotoEx(0x66, 1, 0x91);
    }
}

// Opening of the title screen. START skips it.
void pressStartScreen_OpeningMain(void) {
    s32 i;
    f32 speed;

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    pressStartScreen_LetterMode = 0;
    pressStartScreen_LogoObj->trans.x = 0.0f;
    pressStartScreen_LogoObj->trans.y = -100.0f;
    pressStartScreen_LogoObj->trans.z = -5000.0f;
    PlaySound(0);
    Hu3DModelAttrChange(*pressStartScreen_LogoObj->model, 4, 0);
    for (i = 0; i < 25; i++) {
        pressStartScreen_LogoObj->trans.z += 200.0f;
        pressStartScreen_LogoObj->rot.z += 14.4f;
        if (pressStartScreen_LogoObj->rot.z > 360.0f) {
            pressStartScreen_LogoObj->rot.z -= 360.0f;
        }
        if (MBSavePadGet() & 0x1000) {
            return;
        }
        HuPrcVSleep();
    }
    pressStartScreen_RibbonObjR->trans.x = 1530.0f;
    pressStartScreen_RibbonObjR->trans.y = 1400.0f;
    pressStartScreen_RibbonObjL->trans.x = -1530.0f;
    pressStartScreen_RibbonObjL->trans.y = 1400.0f;
    Hu3DModelAttrChange(*pressStartScreen_RibbonObjR->model, 4, 0);
    Hu3DModelAttrChange(*pressStartScreen_RibbonObjL->model, 4, 0);
    PlaySound(3);
    for (i = 0; i < 33; i++) {
        pressStartScreen_WaveTime += 3.0f;
        if (pressStartScreen_WaveTime > 9.0f) {
            pressStartScreen_WaveTime -= 9.0f;
        }
        if (i < 25) {
            pressStartScreen_LogoObj->rot.z += 14.4f;
        }
        pressStartScreen_RibbonObjR->trans.x -= 50.0f;
        pressStartScreen_RibbonObjR->trans.y -= 50.0f;
        if (i == 5) {
            PlaySound(4);
        }
        if (i >= 5) {
            pressStartScreen_RibbonObjL->trans.x += 50.0f;
            pressStartScreen_RibbonObjL->trans.y -= 50.0f;
        }
        pressStartScreen_LogoObj->trans.z += 100.0f;
        if (pressStartScreen_LogoObj->rot.z > 360.0f) {
            pressStartScreen_LogoObj->rot.z -= 360.0f;
        }
        if (MBSavePadGet() & 0x1000) {
            return;
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(*pressStartScreen_RibbonObjR->model, 4, 4);
    Hu3DModelAttrChange(*pressStartScreen_RibbonObjL->model, 4, 4);
    pressStartScreen_LetterMode = 1;
    for (i = 0; i < 15; i++) {
        pressStartScreen_LogoObj->trans.z -= 100.0f;
        if (MBSavePadGet() & 0x1000) {
            return;
        }
        HuPrcVSleep();
    }
    PlaySound(0x96);
    pressStartScreen_LetterMode = 2;
    for (i = 0; i < 16; i++) {
        pressStartScreen_LogoObj->trans.z -= 100.0f;
        if (MBSavePadGet() & 0x1000) {
            return;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        pressStartScreen_LetterPosTbl[i].x = pressStartScreen_LogoObj->trans.x;
        pressStartScreen_LetterPosTbl[i].y = pressStartScreen_LogoObj->trans.y;
        pressStartScreen_LetterPosTbl[i].z = pressStartScreen_LogoObj->trans.z;
        pressStartScreen_LetterRotTbl[i].x = pressStartScreen_LogoObj->rot.x;
        pressStartScreen_LetterRotTbl[i].y = pressStartScreen_LogoObj->rot.y;
        pressStartScreen_LetterRotTbl[i].z = pressStartScreen_LogoObj->rot.z;
    }
    pressStartScreen_LetterMode = 3;
    speed = 10.0f;
    for (i = 0; i < 16; i++) {
        if (i < 4) {
            pressStartScreen_LogoObj->rot.x -= 8.0f;
        } else {
            pressStartScreen_LogoObj->rot.x += 8.0f;
        }
        pressStartScreen_LogoObj->trans.z -= 100.0f;
        pressStartScreen_LogoObj->trans.y += speed;
        speed += 14.5f;
        if (MBSavePadGet() & 0x1000) {
            return;
        }
        HuPrcVSleep();
    }
    MBMovieSprDispOn();
    for (i = 1; i < 16; i++) {
        HuSprAlphaSet(pressStartScreen_BackSprGrp, 0, i * 17);
        if (MBSavePadGet() & 0x1000) {
            return;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 12; i++) {
        SprPosSet(pressStartScreen_LogoSprGrp, 0, 160, i * 8 - 44);
        if (MBSavePadGet() & 0x1000) {
            return;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 5; i++) {
        HuSprAlphaSet(pressStartScreen_TMSprGrp, 0, i * 51);
        if (MBSavePadGet() & 0x1000) {
            return;
        }
        HuPrcVSleep();
    }
}

// Copies the picture of one sprite into the alpha channel of another.
void pressStartScreen_SpriteAlphaCopy(s16 dstGroup, s16 dstMember, s16 srcGroup, s16 srcMember) {
    SprMember *dstSprite = HuSprGet(dstGroup, dstMember);
    SprMember *srcSprite = HuSprGet(srcGroup, srcMember);
    s16 width = dstSprite->res->images->width;
    s16 height = dstSprite->res->images->height;
    u8 *dst = dstSprite->res->images->pixels;
    u8 *src = srcSprite->res->images->pixels;
    s16 i;

    for (i = 0; i < width * height; i++, src++) {
        dst[3] = *src;
        dst += 4;
    }
}

// Creates the sprites of the logo.
s16 pressStartScreen_LogoSprCreate(void) {
    s16 group;
    s16 alphaGroup;
    s16 anim;
    void *data;

    group = SprCreate(1, 5);
    data = DataReadTemp(0x90072);
    anim = SprAnimRead(data);
    DataCloseTemp(data);
    SprAnimSet(group, 0, anim, 0);
    SprPosSet(group, 0, 0xA0, -0x2C);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, 0x1008);
    HuSprAlphaSet(group, 0, 0xFF);
    SprPrioSet(group, 0, 0x8000);
    alphaGroup = SprCreate(1, 5);
    data = DataReadTemp(0x90073);
    anim = SprAnimRead(data);
    DataCloseTemp(data);
    SprAnimSet(alphaGroup, 0, anim, 0);
    SprAttrReset(alphaGroup, 0, 0xFFFF);
    SprAttrSet(alphaGroup, 0, 0x9008);
    pressStartScreen_SpriteAlphaCopy(group, 0, alphaGroup, 0);
    return group;
}

// Small sprite at the upper right of the logo.
s16 pressStartScreen_TMSprCreate(void) {
    s16 group;
    s16 alphaGroup;
    s16 anim;
    void *data;

    group = SprCreate(1, 5);
    data = DataReadTemp(0x90074);
    anim = SprAnimRead(data);
    DataCloseTemp(data);
    SprAnimSet(group, 0, anim, 0);
    SprPosSet(group, 0, 0x109, 0x23);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, 0x1008);
    HuSprAlphaSet(group, 0, 0);
    SprPrioSet(group, 0, 0x7000);
    alphaGroup = SprCreate(1, 5);
    data = DataReadTemp(0x90075);
    anim = SprAnimRead(data);
    DataCloseTemp(data);
    SprAnimSet(alphaGroup, 0, anim, 0);
    SprAttrReset(alphaGroup, 0, 0xFFFF);
    SprAttrSet(alphaGroup, 0, 0x9008);
    pressStartScreen_SpriteAlphaCopy(group, 0, alphaGroup, 0);
    return group;
}

s16 MBWipeSprCreate(void);
void MBMovieSprDispOff(void);
s32 HuSndMusStateGet(void);

// Process of the title screen: opening, music and the blinking "PRESS START".
void pressStartScreen_Main(void) {
    s16 anim1;
    s16 anim2;
    s32 espText;
    s32 espShadow;
    s32 espStart;
    s32 alpha;
    s32 rising;
    s32 i;

    pressStartScreen_LogoSprGrp = pressStartScreen_LogoSprCreate();
    pressStartScreen_BackSprGrp = MBWipeSprCreate();
    MBMovieSprDispOff();
    HuSprAlphaSet(pressStartScreen_BackSprGrp, 0, 0);
    pressStartScreen_TMSprGrp = pressStartScreen_TMSprCreate();
    if (WipeColorR == 0xFF) {
        pressStartScreen_OpeningMain();
    }
    MBMovieSprDispOn();
    HuSprAlphaSet(pressStartScreen_BackSprGrp, 0, 255);
    HuSprAlphaSet(pressStartScreen_TMSprGrp, 0, 255);
    SprPosSet(pressStartScreen_LogoSprGrp, 0, 160, 44);
    pressStartScreen_LetterMode = 0;
    Hu3DModelAttrChange(*pressStartScreen_RibbonObjR->model, 4, 4);
    Hu3DModelAttrChange(*pressStartScreen_RibbonObjL->model, 4, 4);
    Hu3DModelAttrChange(*pressStartScreen_LogoObj->model, 4, 4);
    anim1 = InitSprite(0x90076);
    anim2 = InitSprite(0x90077);
    espText = InitEspriteSlot(anim1, 0, 1);
    espShadow = InitEspriteSlot(anim2, 0, 1);
    SetBasicSpritePos((u16) espText, 160, 212);
    espPriSet(espText, 1);
    HuSprColorSet(espData[(s16) espText].unk_04, 0, 255, 255, 255);
    SetBasicSpritePos((u16) espShadow, 159, 211);
    espPriSet(espShadow, 2);
    HuSprColorSet(espData[(s16) espShadow].unk_04, 0, 0, 0, 0);
    while (1) {
        if (WipeStatGet() == 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcVSleep();
    PlayMusic(1);
    espStart = InitEspriteSlot((s16) InitSprite(0x90071), 0, 1);
    SetBasicSpritePos((u16) espStart, 160, 188);
    if (slInitF != 0) {
        espDispOff(espStart);
    }
    rising = 1;
    alpha = 50;
    while (1) {
        if (rising != 0) {
            alpha += 10;
            if (alpha > 255) {
                alpha = 255;
                rising = 0;
            }
        } else {
            alpha -= 10;
            if (alpha < 150) {
                alpha = 150;
                rising = 1;
            }
        }
        espTPLvlSet(espStart, alpha);
        if ((MBSavePadGet() & 0x1000) && slInitF == 0) {
            espTPLvlSet(espStart, 255);
            break;
        }
        if (HuSndMusStateGet() == 0) {
            pressStartScreen_StartF = 0;
            espTPLvlSet(espStart, 0);
            break;
        }
        HuPrcVSleep();
    }
    if (pressStartScreen_StartF != 0) {
        PlaySound(0x22);
    }
    omSysExitReq = 1;
    while (1) {
        for (i = 0; i < 10; i++) {
            if (nnRetraceCount & 4) {
                espDispOff(espStart);
            } else {
                ShowBasicSprite((u16) espStart);
            }
        }
        HuPrcVSleep();
    }
}
