// The end of a board: Koopa Troopa shows stars and coins, gives the three bonus stars and names the Super Star.
// The star then flies away, and the ending of the board follows.

#include "common.h"
#include "278ED0.h"

void *unknownEndGameBonuses0_StarTrail[] = { NULL, NULL, NULL, NULL };
s32 unknownEndGameBonuses0_FlashModel = -1;
omObjData *unknownEndGameBonuses0_FlashObj = NULL;
omObjData *unknownEndGameBonuses0_NumObj[] = { NULL, NULL, NULL, NULL };
s32 unknownEndGameBonuses0_BackNoTbl[] = { 1, 8, 19, 28, 40, 48, 57, 69 };

Vec3f unknownEndGameBonuses0_PlayerPosTbl[][4] = {
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } }
};

Vec3f unknownEndGameBonuses0_WinnerPos = { 0.0f, 25.0f, 2500.0f };
NokoPos unknownEndGameBonuses0_NokoPos = { -345.0f, 0.0f, 2040.0f };
s32 unknownEndGameBonuses0_MarioMotTbl[] = { 7, 0x10038, 0x10010, 0xA008B, 0x10000, 0x1003F, 0x1000F, 0x10001 };
s32 unknownEndGameBonuses0_LuigiMotTbl[] = { 7, 0x20038, 0x20010, 0xA008C, 0x20000, 0x2003F, 0x2000F, 0x20001 };
s32 unknownEndGameBonuses0_PeachMotTbl[] = { 7, 0x60038, 0x60010, 0xA008D, 0x60000, 0x6003F, 0x6000F, 0x60001 };
s32 unknownEndGameBonuses0_YoshiMotTbl[] = { 7, 0x30038, 0x30010, 0xA008E, 0x30000, 0x3003F, 0x3000F, 0x30001 };
s32 unknownEndGameBonuses0_WarioMotTbl[] = { 7, 0x40038, 0x40010, 0xA008F, 0x40000, 0x4003F, 0x4000F, 0x40001 };
s32 unknownEndGameBonuses0_DonkeyMotTbl[] = { 7, 0x50038, 0x50010, 0xA0090, 0x50000, 0x5003F, 0x5000F, 0x50001 };

s32 unknownEndGameBonuses0_CharMotTbl[] = {
    (s32) unknownEndGameBonuses0_MarioMotTbl,
    (s32) unknownEndGameBonuses0_LuigiMotTbl,
    (s32) unknownEndGameBonuses0_PeachMotTbl,
    (s32) unknownEndGameBonuses0_YoshiMotTbl,
    (s32) unknownEndGameBonuses0_WarioMotTbl,
    (s32) unknownEndGameBonuses0_DonkeyMotTbl
};

u8 unknownEndGameBonuses0_SePanTbl[] = { 32, 48, 80, 96 };

void unknownEndGameBonuses0_BackInit(void);
void unknownEndGameBonuses0_ObjInit(void);
void unknownEndGameBonuses0_Main(void);
void unknownEndGameBonuses0_ExitWatch(omObjData *obj);

extern s32 unknownEndGameBonuses0_NumGroup[4];
extern s32 unknownEndGameBonuses0_NumAnim;
extern Object *unknownEndGameBonuses0_StarObj[];

extern Object *unknownEndGameBonuses0_NokoObj;
extern s32 unknownEndGameBonuses0_CoinModel[4];

void MBPlayerModelCreate(s16, void *);

void unknownEndGameBonuses0_OvlEntry(void) {
    unknownEndGameBonuses0_BoardNo = GwSystem.curBoardIndex;
    omInitObjMan(80, 80);
    unknownEndGameBonuses0_BackInit();
    unknownEndGameBonuses0_ObjInit();
    HuWinInit();
    omAddPrcObj(unknownEndGameBonuses0_Main, 0x300, 0x4000, 0);
    omAddObj(0x1000, 0, 0, -1, unknownEndGameBonuses0_ExitWatch);
    WipeColorSet(255, 255, 255);
    SetFadeInTypeAndTime(2, 16);
}

void unknownEndGameBonuses0_FlashMain(omObjData *obj) {
    obj->scale.x += 0.4f;
    obj->scale.y += 0.4f;
    obj->scale.z += 0.4f;
    if (obj->scale.x >= 5.0f) {
        Hu3DModelKill((s16) unknownEndGameBonuses0_FlashModel);
        unknownEndGameBonuses0_FlashModel = -1;
        unknownEndGameBonuses0_FlashObj = NULL;
        omDelObj(obj);
    }
}

void HuSndSePanSet(s16 arg0, u8 arg1);

// The last star. work[0]: 0 swings over the players, 1 stops over player work[1], 2 rises, 4 waits.
void unknownEndGameBonuses0_StarMain(omObjData *obj) {
    switch (obj->work[0]) {
        case 0:
        case 1:
            HuSndSePanSet(unknownEndGameBonuses0_StarSe, (s32) (sinf(obj->scale.x * 0.017453292519943295) * 32.0f) + 64 & 0xFF);
            MBModelDispOn(unknownEndGameBonuses0_StarObj[obj->mdlcnt]);
            HuVecCopyXYZ(&unknownEndGameBonuses0_StarObj[obj->mdlcnt]->coords, sinf(obj->scale.x * 0.017453292519943295) * 350.0f + obj->trans.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y, obj->trans.z);
            unknownEndGameBonuses0_StarObj[obj->mdlcnt]->rot.x = 0.0f;
            unknownEndGameBonuses0_StarObj[obj->mdlcnt]->rot.z = 1.0f;
            if (obj->work[0] == 1) {
                if ((GwPlayer[obj->work[1]].player_obj->coords.x >= sinf(obj->scale.x * 0.017453292519943295) * 350.0f + obj->trans.x && GwPlayer[obj->work[1]].player_obj->coords.x <= sinf((obj->scale.x + 5.0f) * 0.017453292519943295) * 350.0f + obj->trans.x) || (GwPlayer[obj->work[1]].player_obj->coords.x <= sinf(obj->scale.x * 0.017453292519943295) * 350.0f + obj->trans.x && GwPlayer[obj->work[1]].player_obj->coords.x >= sinf((obj->scale.x + 5.0f) * 0.017453292519943295) * 350.0f + obj->trans.x)) {
                    HuVecCopyXYZ(&unknownEndGameBonuses0_StarObj[obj->mdlcnt]->coords, GwPlayer[obj->work[1]].player_obj->coords.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y, obj->trans.z);
                    obj->work[0] = 4;
                    obj->work[2] = 1;
                    obj->scale.y = 0.0f;
                    obj->rot.y = 0.0f;
                    unknownEndGameBonuses0_FlashModel = LoadFormFile(0xA0136, 0x2B9);
                    Hu3DModelPosSet(unknownEndGameBonuses0_FlashModel, GwPlayer[obj->work[1]].player_obj->coords.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y, obj->trans.z);
                    Hu3DModelScaleSet(unknownEndGameBonuses0_FlashModel, 3.0f, 3.0f, 3.0f);
                    unknownEndGameBonuses0_FlashObj = omAddObj(-0x8000, 1, 1, -1, unknownEndGameBonuses0_FlashMain);
                    unknownEndGameBonuses0_FlashObj->model[0] = unknownEndGameBonuses0_FlashModel;
                    unknownEndGameBonuses0_FlashObj->trans.x = GwPlayer[obj->work[1]].player_obj->coords.x;
                    unknownEndGameBonuses0_FlashObj->trans.y = sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y;
                    unknownEndGameBonuses0_FlashObj->trans.z = obj->trans.z;
                    unknownEndGameBonuses0_FlashObj->rot.x = 90.0f;
                    unknownEndGameBonuses0_FlashObj->rot.y = unknownEndGameBonuses0_FlashObj->rot.z = 0.0f;
                    unknownEndGameBonuses0_FlashObj->scale.x = unknownEndGameBonuses0_FlashObj->scale.y = unknownEndGameBonuses0_FlashObj->scale.z = 1.0f;
                    break;
                }
            }
            obj->scale.x += 5.0f;
            if (obj->scale.x >= 360.0f) {
                obj->scale.x -= 360.0f;
            }
            obj->work[3]++;
            break;
        case 2:
            HuVecCopyXYZ(&unknownEndGameBonuses0_StarObj[obj->mdlcnt]->coords, GwPlayer[obj->work[1]].player_obj->coords.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y + obj->scale.y + sinf(obj->rot.y * 0.017453292519943295) * 8.0f, obj->trans.z);
            obj->scale.y += 10.0f;
            obj->work[3]++;
            break;
        case 3:
            break;
        case 4:
            HuVecCopyXYZ(&unknownEndGameBonuses0_StarObj[obj->mdlcnt]->coords, GwPlayer[obj->work[1]].player_obj->coords.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y + sinf(obj->rot.y * 0.017453292519943295) * 8.0f, obj->trans.z);
            obj->rot.y += 10.0f;
            if (obj->rot.y >= 360.0f) {
                obj->rot.y -= 360.0f;
            }
            break;
    }
}

// Makes the highest number grow and shrink.
void unknownEndGameBonuses0_NumMain(omObjData *obj) {
    f32 scale;
    s32 i;
    s32 *groups;

    scale = sinf(obj->rot.x * (M_PI / 180.0)) * 0.3f + 1.0;
    for (i = 0; i < obj->work[1]; i++) {
        groups = unknownEndGameBonuses0_NumGroup;
        SprScaleSet(groups[obj->work[0]], i, scale, scale);
    }
    obj->rot.x += 30.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Creates the digits for a number of coins.
void unknownEndGameBonuses0_CoinNumCreate(void) {
    s32 digits[3];
    Vec pos;
    Vec2f screenPos;
    void *data;
    s32 i;
    s32 j;
    s32 digitNum;
    s32 value;

    data = DataRead(0xA0129);
    unknownEndGameBonuses0_NumAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        unknownEndGameBonuses0_NumGroup[i] = SprCreate(3, 5);
        value = GwPlayer[i].coins;
        if (value >= 100) {
            digitNum = 3;
            digits[0] = value / 100;
            value -= digits[0] * 100;
            digits[1] = value / 10;
            value -= digits[1] * 10;
            digits[2] = value;
        } else if (value >= 10) {
            digitNum = 2;
            value %= 100;
            digits[0] = value / 10;
            value -= digits[0] * 10;
            digits[1] = value;
        } else {
            digitNum = 1;
            digits[0] = value;
        }
        for (j = 0; j < digitNum; j++) {
            SprAnimSet(unknownEndGameBonuses0_NumGroup[i], j, unknownEndGameBonuses0_NumAnim, 0);
            HuSprAnmModeSet(unknownEndGameBonuses0_NumGroup[i], j, 1);
            HuSprAnmSet(unknownEndGameBonuses0_NumGroup[i], j, digits[j], 0);
            SprPrioSet(unknownEndGameBonuses0_NumGroup[i], j, 0x4790);
            SprAttrSet(unknownEndGameBonuses0_NumGroup[i], j, 0x1000);
            HuSprColorSet(unknownEndGameBonuses0_NumGroup[i], j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = GwPlayer[i].player_obj->coords.x;
                pos.y = GwPlayer[i].player_obj->coords.y + 300.0f;
                pos.z = GwPlayer[i].player_obj->coords.z;
                MBCamera3Dto2D(&pos, &screenPos);
                SprPosSet(unknownEndGameBonuses0_NumGroup[i], 0, screenPos.x - (digitNum - 1) * 7, screenPos.y);
            } else {
                SprPosSet(unknownEndGameBonuses0_NumGroup[i], j, j * 14, 0);
            }
        }
        value = GwPlayer[i].coins;
        for (j = 0; j < 4; j++) {
            if (j != i && value < GwPlayer[j].coins) {
                value = GwPlayer[j].coins;
            }
        }
        if (value == GwPlayer[i].coins) {
            unknownEndGameBonuses0_NumObj[i] = omAddObj(0x1000, 0, 0, -1, unknownEndGameBonuses0_NumMain);
            unknownEndGameBonuses0_NumObj[i]->work[0] = i;
            unknownEndGameBonuses0_NumObj[i]->work[1] = digitNum;
            unknownEndGameBonuses0_NumObj[i]->rot.x = 0.0f;
        }
    }
}

// Frees the digits for the coins.
void unknownEndGameBonuses0_CoinNumKill(void) {
    s32 i = 0;
    omObjData **objs = unknownEndGameBonuses0_NumObj;
    s32 *slots = unknownEndGameBonuses0_NumGroup;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        SprKill(slots[i]);
    }
    SprAnimKill(unknownEndGameBonuses0_NumAnim);
    HuPrcVSleep();
}

// Creates the digits for a number of stars.
void unknownEndGameBonuses0_StarNumCreate(void) {
    s32 digits[2];
    Vec pos;
    Vec2f screenPos;
    void *data;
    s32 i;
    s32 j;
    s32 digitNum;
    s32 value;

    data = DataRead(0xA0129);
    unknownEndGameBonuses0_NumAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        unknownEndGameBonuses0_NumGroup[i] = SprCreate(2, 5);
        value = GwPlayer[i].stars;
        if (value >= 10) {
            digitNum = 2;
            value %= 100;
            digits[0] = value / 10;
            value -= digits[0] * 10;
            digits[1] = value;
        } else {
            digitNum = 1;
            digits[0] = value;
        }
        for (j = 0; j < digitNum; j++) {
            SprAnimSet(unknownEndGameBonuses0_NumGroup[i], j, unknownEndGameBonuses0_NumAnim, 0);
            HuSprAnmModeSet(unknownEndGameBonuses0_NumGroup[i], j, 1);
            HuSprAnmSet(unknownEndGameBonuses0_NumGroup[i], j, digits[j], 0);
            SprPrioSet(unknownEndGameBonuses0_NumGroup[i], j, 0x4790);
            SprAttrSet(unknownEndGameBonuses0_NumGroup[i], j, 0x1000);
            HuSprColorSet(unknownEndGameBonuses0_NumGroup[i], j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = GwPlayer[i].player_obj->coords.x;
                pos.y = GwPlayer[i].player_obj->coords.y + 300.0f;
                pos.z = GwPlayer[i].player_obj->coords.z;
                MBCamera3Dto2D(&pos, &screenPos);
                SprPosSet(unknownEndGameBonuses0_NumGroup[i], 0, screenPos.x - (digitNum - 1) * 7, screenPos.y);
            } else {
                SprPosSet(unknownEndGameBonuses0_NumGroup[i], j, j * 14, 0);
            }
        }
        value = GwPlayer[i].stars;
        for (j = 0; j < 4; j++) {
            if (j != i && value < GwPlayer[j].stars) {
                value = GwPlayer[j].stars;
            }
        }
        if (value == GwPlayer[i].stars) {
            unknownEndGameBonuses0_NumObj[i] = omAddObj(0x1000, 0, 0, -1, unknownEndGameBonuses0_NumMain);
            unknownEndGameBonuses0_NumObj[i]->work[0] = i;
            unknownEndGameBonuses0_NumObj[i]->work[1] = digitNum;
            unknownEndGameBonuses0_NumObj[i]->rot.x = 0.0f;
        }
    }
}

// Frees the digits for the stars.
void unknownEndGameBonuses0_StarNumKill(void) {
    s32 i = 0;
    omObjData **objs = unknownEndGameBonuses0_NumObj;
    s32 *slots = unknownEndGameBonuses0_NumGroup;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        SprKill(slots[i]);
    }
    SprAnimKill(unknownEndGameBonuses0_NumAnim);
    HuPrcVSleep();
}

void HuSndSePanSet(s16 arg0, u8 arg1);

// Gives a star to every marked player. boardWork[10] and on counts the bonus stars.
void unknownEndGameBonuses0_BonusStarGive(s32 count, u8 *flags) {
    s16 seIds[4] = {0x67, 0x68, 0x69, 0x67};
    s32 seCount = 0;
    s32 y;
    s32 i;
    s32 frame;
    s16 se;

    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            GwCommon.boardWork[10 + i]++;
            MBMotionShiftSetQuick(GwPlayer[i].player_obj, 5, 0);
            se = PlaySound(seIds[seCount++]);
            if (count != 1) {
                HuSndSePanSet(se, unknownEndGameBonuses0_SePanTbl[i]);
            }
            unknownEndGameBonuses0_StarTrail[i] = MBTrailCreate(unknownEndGameBonuses0_StarObj[i], 1);
            for (frame = 0, y = 800; y >= 250; y -= 15, frame++) {
                MBModelDispOn(unknownEndGameBonuses0_StarObj[i]);
                HuVecCopyXYZ(&unknownEndGameBonuses0_StarObj[i]->coords, GwPlayer[i].player_obj->coords.x, y + GwPlayer[i].player_obj->coords.y, GwPlayer[i].player_obj->coords.z - 50.0f);
                unknownEndGameBonuses0_StarObj[i]->rot.x = sinf(((y * 2 - 160) * (M_PI / 180.0)));
                unknownEndGameBonuses0_StarObj[i]->rot.z = cosf(((y * 2 - 160) * (M_PI / 180.0)));
                if (frame == 9) {
                    se = CharFXPlayPlayer(1105, i);
                    if (count != 1) {
                        HuSndSePanSet(se, unknownEndGameBonuses0_SePanTbl[i]);
                    }
                }
                HuPrcVSleep();
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            MBTrailStop(unknownEndGameBonuses0_StarTrail[i]);
            unknownEndGameBonuses0_StarTrail[i] = NULL;
        }
    }
    for (y = 0; y < 4; y++) {
        if (flags[y] != 0) {
            MBModelMotionWait(GwPlayer[y].player_obj);
        }
    }
    HuPrcSleep(10);
    do {
        for (i = 0; i < 4; i++) {
            unknownEndGameBonuses0_StarObj[i]->xScale -= 0.1f;
            unknownEndGameBonuses0_StarObj[i]->yScale -= 0.1f;
            unknownEndGameBonuses0_StarObj[i]->zScale -= 0.1f;
            unknownEndGameBonuses0_StarObj[i]->coords.y -= 20.0f;
        }
        HuPrcVSleep();
    } while (!(unknownEndGameBonuses0_StarObj[0]->xScale <= 0.05f));
    for (i = 0; i < 4; i++) {
        MBModelDispOff(unknownEndGameBonuses0_StarObj[i]);
        HuVecCopyXYZ(&unknownEndGameBonuses0_StarObj[i]->xScale, 0.75f, 0.75f, 0.75f);
    }
    for (y = 0; y < 4; y++) {
        if (flags[y] != 0) {
            MBMotionShiftSetQuick(GwPlayer[y].player_obj, 3, 2);
        }
    }
}

void MBPlayerButtonWait(void);
void MBDiceValueClear(void);
void MBDiceBlockCreate(s32 playerNo);
void MBDiceNumberSprCreate(s32 arg0);
void MBDiceTurnOrderSet(void);
s32 MBDiceRollValueGet(s32 playerNo);

// work: 0 temporary values, 1 stars and later the order of the dice, 2 points and later players per place, 3 place.
void unknownEndGameBonuses0_Main(void) {
    s32 work[4][4];
    u8 state[4];
    u8 frames[4];
    u8 flags[4];
    s32 i;
    s32 j;
    s32 k;
    s16 window;
    omObjData *star;

    HuPrcSleep(16);
    PlayMusic(16);
    HuPrcSleep(10);
    for (j = 0; j < 4; j++) {
        GwCommon.boardWork[10 + j] = 0;
    }
    {
        s16 window;

        window = CreateTextWindow(30, 42, 18, 4);
        LoadStringIntoWindow(window, (void *) 0x106, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    for (i = 0; i < 4; i++) {
        work[1][i] = GwPlayer[i].stars;
        flags[i] = 0;
        for (j = 0; j < 4; j++) {
            if (j != i && GwPlayer[i].stars < GwPlayer[j].stars) {
                flags[i] = 1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            MBMotionShiftSetQuick(GwPlayer[i].player_obj, 4, 0);
        }
    }
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].stars != 0) {
            PlaySound(0x48);
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (work[1][i] > 0) {
            unknownEndGameBonuses0_StarTrail[i] = MBTrailCreate(unknownEndGameBonuses0_StarObj[i], 1);
        }
    }
    for (k = 200; k < 800; k += 15) {
        for (i = 0; i < 4; i++) {
            if (work[1][i] > 0) {
                MBModelDispOn(unknownEndGameBonuses0_StarObj[i]);
                HuVecCopyXYZ(&unknownEndGameBonuses0_StarObj[i]->coords, GwPlayer[i].player_obj->coords.x, k + GwPlayer[i].player_obj->coords.y, GwPlayer[i].player_obj->coords.z);
                unknownEndGameBonuses0_StarObj[i]->rot.x = sinf(k * 2 * 0.017453292519943295);
                unknownEndGameBonuses0_StarObj[i]->rot.z = cosf(k * 2 * 0.017453292519943295);
            }
        }
        HuPrcVSleep();
        if (k == 350) {
            unknownEndGameBonuses0_StarNumCreate();
        }
    }
    for (i = 0; i < 4; i++) {
        if (work[1][i] > 0) {
            MBTrailStop(unknownEndGameBonuses0_StarTrail[i]);
            unknownEndGameBonuses0_StarTrail[i] = NULL;
        }
    }
    MBPlayerButtonWait();
    unknownEndGameBonuses0_StarNumKill();
    for (j = 0; j < 4; j++) {
        if (flags[j] != 0) {
            MBMotionShiftSetQuick(GwPlayer[j].player_obj, 3, 2);
        }
    }
    {
        s16 window;

        window = CreateTextWindow(30, 42, 17, 4);
        LoadStringIntoWindow(window, (void *) 0xFD, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins != 0) {
            PlaySound(0x65);
            break;
        }
    }
    for (k = 200, j = 0; k < 310; k += 5, j += 20) {
        for (i = 0; i < 4; i++) {
            Hu3DModelAttrChange(unknownEndGameBonuses0_CoinModel[i], 4, 0);
            Hu3DModelPosSet(unknownEndGameBonuses0_CoinModel[i], GwPlayer[i].player_obj->coords.x, k + GwPlayer[i].player_obj->coords.y, GwPlayer[i].player_obj->coords.z);
            Hu3DModelRotSet(unknownEndGameBonuses0_CoinModel[i], 0.0f, j, 0.0f);
            Hu3DModelScaleSet(unknownEndGameBonuses0_CoinModel[i], 0.25f - j / 1000.0f, 0.25f - j / 1000.0f, 0.25f - j / 1000.0f);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrChange(unknownEndGameBonuses0_CoinModel[i], 4, 4);
    }
    unknownEndGameBonuses0_CoinNumCreate();
    MBPlayerButtonWait();
    unknownEndGameBonuses0_CoinNumKill();
    {
        s16 window;

        window = CreateTextWindow(30, 42, 18, 4);
        LoadStringIntoWindow(window, (void *) 0x107, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    {
        s16 window;

        window = CreateTextWindow(30, 42, 18, 4);
        LoadStringIntoWindow(window, (void *) 0x108, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    for (j = 0, i = -100000; j < 4; j++) {
        if (i < GwPlayer[j].coins_total) {
            i = GwPlayer[j].coins_total;
        }
    }
    for (j = 0, k = 0; j < 4; j++) {
        if (GwPlayer[j].coins_total == i) {
            flags[j] = 1;
            k++;
        } else {
            flags[j] = 0;
        }
    }
    {
        u8 widths[4] = {15, 17, 17, 17};
        u8 heights[4] = {2, 3, 4, 4};
        s32 messages[4] = {0x109, 0x10A, 0x10B, 0x10C};

        window = CreateTextWindow(30, 42, widths[k - 1], heights[k - 1]);
        for (j = 0, i = 0; j < 4; j++) {
            if (flags[j] != 0) {
                work[0][i] = j;
                HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[j].character], i++);
            }
        }
        LoadStringIntoWindow(window, (void *) messages[k - 1], -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    if (k == 1) {
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses0_WinnerPos, 1, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses0_WinnerPos, 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 6, 2);
        HuPrcSleep(30);
        MBTweenTurnCreate(work[0][0], Hu3DCameraCur, 1, 0);
    }
    if (k != 4) {
        unknownEndGameBonuses0_BonusStarGive(k, flags);
    }
    if (k == 1) {
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses0_PlayerPosTbl[unknownEndGameBonuses0_BoardNo][work[0][0]], 10, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses0_PlayerPosTbl[unknownEndGameBonuses0_BoardNo][work[0][0]], 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 6, 2);
        HuPrcSleep(30);
        MBTweenTurnCreate(work[0][0], Hu3DCameraCur, 10, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 3, 2);
    }
    {
        s16 window;

        window = CreateTextWindow(30, 42, 15, 4);
        LoadStringIntoWindow(window, (void *) 0x10D, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    for (j = 0, i = -100000; j < 4; j++) {
        if (i < GwPlayer[j].coins_max) {
            i = GwPlayer[j].coins_max;
        }
    }
    for (j = 0, k = 0; j < 4; j++) {
        if (GwPlayer[j].coins_max == i) {
            flags[j] = 1;
            k++;
        } else {
            flags[j] = 0;
        }
    }
    {
        u8 widths[4] = {15, 17, 17, 17};
        u8 heights[4] = {2, 3, 4, 4};
        s32 messages[4] = {0x10E, 0x10F, 0x110, 0x111};

        window = CreateTextWindow(30, 42, widths[k - 1], heights[k - 1]);
        for (j = 0, i = 0; j < 4; j++) {
            if (flags[j] != 0) {
                work[0][i] = j;
                HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[j].character], i++);
            }
        }
        LoadStringIntoWindow(window, (void *) messages[k - 1], -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    if (k == 1) {
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses0_WinnerPos, 1, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses0_WinnerPos, 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 6, 2);
        HuPrcSleep(30);
        MBTweenTurnCreate(work[0][0], Hu3DCameraCur, 1, 0);
    }
    if (k != 4) {
        unknownEndGameBonuses0_BonusStarGive(k, flags);
    }
    if (k == 1) {
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses0_PlayerPosTbl[unknownEndGameBonuses0_BoardNo][work[0][0]], 10, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses0_PlayerPosTbl[unknownEndGameBonuses0_BoardNo][work[0][0]], 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 6, 2);
        HuPrcSleep(30);
        MBTweenTurnCreate(work[0][0], Hu3DCameraCur, 10, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 3, 2);
    }
    {
        s16 window;

        window = CreateTextWindow(30, 42, 16, 4);
        LoadStringIntoWindow(window, (void *) 0x112, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    for (j = 0, i = -100000; j < 4; j++) {
        if (i < (s8) GwPlayer[j].happening_count) {
            i = (s8) GwPlayer[j].happening_count;
        }
    }
    for (j = 0, k = 0; j < 4; j++) {
        if ((s8) GwPlayer[j].happening_count == i) {
            flags[j] = 1;
            k++;
        } else {
            flags[j] = 0;
        }
    }
    {
        u8 widths[4] = {17, 17, 17, 19};
        u8 heights[4] = {2, 3, 4, 4};
        s32 messages[4] = {0x113, 0x114, 0x115, 0x116};

        window = CreateTextWindow(30, 42, widths[k - 1], heights[k - 1]);
        for (j = 0, i = 0; j < 4; j++) {
            if (flags[j] != 0) {
                work[0][i] = j;
                HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[j].character], i++);
            }
        }
        LoadStringIntoWindow(window, (void *) messages[k - 1], -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    if (k == 1) {
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses0_WinnerPos, 1, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses0_WinnerPos, 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 6, 2);
        HuPrcSleep(30);
        MBTweenTurnCreate(work[0][0], Hu3DCameraCur, 1, 0);
    }
    if (k != 4) {
        unknownEndGameBonuses0_BonusStarGive(k, flags);
    }
    if (k == 1) {
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses0_PlayerPosTbl[unknownEndGameBonuses0_BoardNo][work[0][0]], 10, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses0_PlayerPosTbl[unknownEndGameBonuses0_BoardNo][work[0][0]], 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 6, 2);
        HuPrcSleep(30);
        MBTweenTurnCreate(work[0][0], Hu3DCameraCur, 10, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 3, 2);
    }
    for (i = 0; i < 4; i++) {
        work[2][i] = (GwPlayer[i].stars + GwCommon.boardWork[10 + i]) * 1000 + GwPlayer[i].coins;
    }
    for (j = 0; j < 4; j++) {
        for (i = 0, k = 0; i < 4; i++) {
            if (j != i && work[2][j] < work[2][i]) {
                k++;
            }
        }
        work[3][j] = k;
    }
    for (j = 0; j < 4; j++) {
        work[2][j] = 0;
    }
    for (j = 0; j < 4; j++) {
        work[2][work[3][j]]++;
    }
    for (j = 0; j < 4; j++) {
        if (work[2][j] == 0) {
            break;
        }
    }
    for (j = 0; j < 4; j++) {
        if (work[2][j] >= 2) {
            window = CreateTextWindow(30, 42, 18, 4);
            for (i = 0, k = 0; i < 4; i++) {
                if (work[3][i] == j) {
                    HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[i].character], k++);
                }
            }
            if (k == 4) {
                LoadStringIntoWindow(window, (void *) 0x101, -1, -1);
            } else if (k == 3) {
                HuWinInsertMesSet(window, "\xA4", 3);
                LoadStringIntoWindow(window, (void *) 0x100, -1, -1);
            } else {
                HuWinInsertMesSet(window, "", 2);
                HuWinInsertMesSet(window, "", 3);
                LoadStringIntoWindow(window, (void *) 0xFF, -1, -1);
            }
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x432);
            WaitForTextConfirmation(window);
            HideTextWindow(window);
            MBDiceInit();
            MBDiceValueClear();
            for (i = 0; i < 4; i++) {
                if (work[3][i] == j) {
                    MBDiceBlockCreate(i);
                    MBDiceNumberSprCreate(i);
                    state[i] = 1;
                } else {
                    state[i] = 0;
                }
                frames[i] = 0;
                work[0][i] = rand8() % 30 + 5;
            }
            MBDiceTurnOrderSet();
            HuPrcSleep(20);
            while (1) {
                for (i = 0; i < 4; i++) {
                    work[0][i]--;
                    switch (state[i]) {
                        case 1:
                            if ((GwPlayer[i].flags & 1) ? (work[0][i] <= 0) : (ContBtnTrg[GwPlayer[i].port] & 0x8000)) {
                                state[i] = 2;
                                MBMotionSet(GwPlayer[i].player_obj, 2, 0);
                                MBMotionEndShiftSet(GwPlayer[i].player_obj, 3, 2);
                            }
                            break;
                        case 2:
                            frames[i]++;
                            if (frames[i] == 5) {
                                MBDiceBlockHit(i);
                                state[i] = 0;
                            }
                            break;
                    }
                }
                for (i = 0; i < 4; i++) {
                    if (state[i] != 0) {
                        break;
                    }
                }
                if (i == 4) {
                    break;
                }
                HuPrcVSleep();
            }
            HuPrcSleep(20);
            for (i = 0; i < 4; i++) {
                state[i] = MBDiceRollValueGet(i);
                work[1][i] = i;
            }
            for (k = 0; k < 4; k++) {
                for (i = k; i < 4; i++) {
                    if (state[k] < state[i]) {
                        work[0][0] = state[k];
                        state[k] = state[i];
                        state[i] = work[0][0];
                        work[0][0] = work[1][k];
                        work[1][k] = work[1][i];
                        work[1][i] = work[0][0];
                    }
                }
            }
            if ((work[2][j] == 2) | (work[2][j] == 4)) {
                window = CreateTextWindow(30, 60, 15, 1);
                HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[work[1][0]].character], 0);
                work[3][work[1][1]] = j + 1;
                if (work[2][j] == 4) {
                    work[3][work[1][2]] = j + 2;
                    work[3][work[1][3]] = j + 3;
                }
                LoadStringIntoWindow(window, (void *) 0x102, -1, -1);
                HuWinMesSpeedSet(window, 0);
                ShowTextWindow(window);
                PlaySound(0x432);
                WaitForTextConfirmation(window);
                HideTextWindow(window);
            } else {
                window = CreateTextWindow(30, 60, 16, 2);
                for (i = 0; i < 3; i++) {
                    HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[work[1][i]].character], i);
                    work[3][work[1][i]] = j + i;
                }
                LoadStringIntoWindow(window, (void *) 0x103, -1, -1);
                HuWinMesSpeedSet(window, 0);
                ShowTextWindow(window);
                PlaySound(0x432);
                WaitForTextConfirmation(window);
                HideTextWindow(window);
            }
            MBDiceKillAll();
        }
    }
    HuAudSeqFadeOut(130);
    HuPrcSleep(55);
    unknownEndGameBonuses0_AnnounceSe = PlaySound(0x479);
    unknownEndGameBonuses0_StarSe = PlaySound(0x62);
    unknownEndGameBonuses0_StarTrail[0] = MBTrailCreate(unknownEndGameBonuses0_StarObj[0], 0);
    star = omAddObj(0x1000, 0, 0, -1, unknownEndGameBonuses0_StarMain);
    star->mdlcnt = 0;
    star->scale.x = 0.0f;
    star->trans.x = 0.0f;
    star->trans.y = GwPlayer[0].player_obj->coords.y + 250.0f;
    star->trans.z = GwPlayer[0].player_obj->coords.z - 100.0f;
    star->work[0] = 0;
    star->work[3] = 0;
    HuPrcSleep(60);
    {
        s16 window;

        window = CreateTextWindow(30, 30, 13, 4);
        LoadStringIntoWindow(window, (void *) 0x104, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    for (i = 0; i < 4; i++) {
        if (work[3][i] == 0) {
            break;
        }
    }
    star->work[0] = 1;
    star->work[1] = i;
    star->work[2] = 0;
    while (1) {
        if (star->work[2] != 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuAudFXStop(unknownEndGameBonuses0_AnnounceSe);
    HuAudFXStop(unknownEndGameBonuses0_StarSe);
    PlaySound(0x64);
    MBTrailStop(unknownEndGameBonuses0_StarTrail[0]);
    unknownEndGameBonuses0_StarTrail[0] = NULL;
    HuPrcSleep(10);
    PlayMusic(63);
    for (j = 0; j < 4; j++) {
        if (j == i) {
            MBMotionSet(GwPlayer[j].player_obj, 0, 0);
        } else {
            MBMotionSet(GwPlayer[j].player_obj, 1, 0);
        }
    }
    HuPrcSleep(145);
    PlayMusic(64);
    HuPrcSleep(15);
    {
        s16 window;

        window = CreateTextWindow(30, 60, 7, 1);
        HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[i].character], 0);
        LoadStringIntoWindow(window, (void *) 0x105, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    PlaySound(0x6F);
    unknownEndGameBonuses0_StarTrail[0] = MBTrailCreate(unknownEndGameBonuses0_StarObj[0], 0);
    star->work[0] = 2;
    HuPrcSleep(60);
    omDelObj(star);
    MBTrailStop(unknownEndGameBonuses0_StarTrail[0]);
    unknownEndGameBonuses0_StarTrail[0] = NULL;
    for (j = 0; j < 4; j++) {
        GwCommon.boardWork[work[3][j]] = j;
    }
    {
        s16 window;

        window = CreateTextWindow(30, 30, 14, 4);
        HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[GwCommon.boardWork[0]].character], 0);
        LoadStringIntoWindow(window, (void *) 0x117, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void unknownEndGameBonuses0_ObjKill(void);
void unknownEndGameBonuses0_BackKill();

// Frees everything and goes on when the fade is over.
void unknownEndGameBonuses0_ExitMain(void) {
    if (WipeStatGet() == 0) {
        unknownEndGameBonuses0_BackKill();
        unknownEndGameBonuses0_ObjKill();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void unknownEndGameBonuses0_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(2, 20);
        HuAudSeqFadeOut(40);
        obj->func_ptr = unknownEndGameBonuses0_ExitMain;
    }
}

s32 MBStarModelBigCreate(void);

// Sets up the systems of the board and loads the characters.
void unknownEndGameBonuses0_ObjInit(void) {
    Object *noko;
    s32 i;

    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, (void *) unknownEndGameBonuses0_CharMotTbl[GwPlayer[i].character]);
        HuCharFaceMotionLoad(*GwPlayer[i].player_obj->omObj1->model, GwPlayer[i].character, 0);
        GwPlayer[i].player_obj->coords.x = unknownEndGameBonuses0_PlayerPosTbl[unknownEndGameBonuses0_BoardNo][i].x;
        GwPlayer[i].player_obj->coords.y = unknownEndGameBonuses0_PlayerPosTbl[unknownEndGameBonuses0_BoardNo][i].y;
        GwPlayer[i].player_obj->coords.z = unknownEndGameBonuses0_PlayerPosTbl[unknownEndGameBonuses0_BoardNo][i].z;
        GwPlayer[i].flags |= 2;
        MBVecDirGet(&GwPlayer[i].player_obj->coords, &Hu3DCameraCur->pos, &GwPlayer[i].player_obj->rot);
    }
    noko = unknownEndGameBonuses0_NokoObj = MBModelCreate(8, NULL);
    noko->coords.x = unknownEndGameBonuses0_NokoPos.x;
    noko->coords.y = unknownEndGameBonuses0_NokoPos.y;
    noko->coords.z = unknownEndGameBonuses0_NokoPos.z;
    MBVecDirGet(&noko->coords, &Hu3DCameraCur->pos, &noko->rot);
    MBFlagCreate(*unknownEndGameBonuses0_NokoObj->omObj1->model);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            unknownEndGameBonuses0_StarObj[0] = MBModelCreate(0x40, NULL);
            MBModelDispOff(unknownEndGameBonuses0_StarObj[0]);
            unknownEndGameBonuses0_CoinModel[0] = MBStarModelBigCreate();
            Hu3DModelAttrChange(unknownEndGameBonuses0_CoinModelNo[0].no, 4, 4);
        } else {
            unknownEndGameBonuses0_StarObj[i] = MBModelParamCreate(unknownEndGameBonuses0_StarObj[0]);
            MBModelDispOff(unknownEndGameBonuses0_StarObj[i]);
            unknownEndGameBonuses0_CoinModel[i] = Hu3DModelLink(unknownEndGameBonuses0_CoinModelNo[0].no);
        }
        HuVecCopyXYZ(&unknownEndGameBonuses0_StarObj[i]->coords, GwPlayer[i].player_obj->coords.x, GwPlayer[i].player_obj->coords.y + 200.0f, GwPlayer[i].player_obj->coords.z);
        HuVecCopyXYZ(&unknownEndGameBonuses0_StarObj[i]->xScale, 0.75f, 0.75f, 0.75f);
        unknownEndGameBonuses0_StarObj[i]->rot.x = 0.0f;
        unknownEndGameBonuses0_StarObj[i]->rot.z = 1.0f;
        Hu3DModelPosSet(unknownEndGameBonuses0_CoinModel[i], GwPlayer[i].player_obj->coords.x, GwPlayer[i].player_obj->coords.y + 200.0f, GwPlayer[i].player_obj->coords.z);
        Hu3DModelScaleSet(unknownEndGameBonuses0_CoinModel[i], 0.25f, 0.25f, 0.25f);
        Hu3DModelRotSet(unknownEndGameBonuses0_CoinModel[i], 0.0f, 0.0f, 0.0f);
    }
}

// Frees all models and objects.
void unknownEndGameBonuses0_ObjKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    MBCameraProcKill();
    MBModelKill(unknownEndGameBonuses0_NokoObj);
    for (i = 0; i < 4; i++) {
        MBModelKill(unknownEndGameBonuses0_StarObj[i]);
        Hu3DModelKill(unknownEndGameBonuses0_CoinModel[i]);
        if (unknownEndGameBonuses0_NumObj[i] != NULL) {
            omDelObj(unknownEndGameBonuses0_NumObj[i]);
        }
        if (unknownEndGameBonuses0_StarTrail[i] != NULL) {
            MBTrailStop(unknownEndGameBonuses0_StarTrail[i]);
        }
    }
    if (unknownEndGameBonuses0_FlashModel != -1) {
        Hu3DModelKill(unknownEndGameBonuses0_FlashModel);
        unknownEndGameBonuses0_FlashModel = -1;
    }
    if (unknownEndGameBonuses0_FlashObj != NULL) {
        omDelObj(unknownEndGameBonuses0_FlashObj);
        unknownEndGameBonuses0_FlashObj = NULL;
    }
    MBMotionEndShiftClose();
}

void unknownEndGameBonuses0_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(unknownEndGameBonuses0_BackNoTbl[unknownEndGameBonuses0_BoardNo]);
}

void unknownEndGameBonuses0_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
