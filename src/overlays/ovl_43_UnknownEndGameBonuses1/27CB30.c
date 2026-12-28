// The end of a board: Koopa Troopa shows stars and coins, gives the three bonus stars and names the Super Star.
// The star then comes to the winner, and the results follow. The code is mostly the same as in ovl_42.

#include "common.h"
#include "27CB30.h"

omObjData *unknownEndGameBonuses1_LastStarObj = NULL;
void *unknownEndGameBonuses1_StarTrail[] = { NULL, NULL, NULL, NULL };
s32 unknownEndGameBonuses1_FlashModel = -1;
omObjData *unknownEndGameBonuses1_FlashObj = NULL;
omObjData *unknownEndGameBonuses1_NumObj[] = { NULL, NULL, NULL, NULL };
s32 unknownEndGameBonuses1_BackNoTbl[] = { 1, 8, 19, 28, 40, 48, 57, 69 };

Vec3f unknownEndGameBonuses1_PlayerPosTbl[] = {
    { -190.0f, 0.0f, 2120.0f },
    { -15.0f, 0.0f, 2120.0f },
    { 160.0f, 0.0f, 2120.0f },
    { 335.0f, 0.0f, 2120.0f }
};

// The winner stands at the first place, the others beside.
Vec3f unknownEndGameBonuses1_FinalPosTbl[] = {
    { 0.0f, 25.0f, 2500.0f },
    { -200.0f, 0.0f, 2200.0f },
    { 175.0f, 0.0f, 2200.0f },
    { 325.0f, 0.0f, 2200.0f }
};

Vec3f unknownEndGameBonuses1_WinnerPos = { 0.0f, 25.0f, 2500.0f };
NokoPos unknownEndGameBonuses1_NokoPos = { -345.0f, 0.0f, 2040.0f };
s32 unknownEndGameBonuses1_MarioMotTbl[] = { 8, 0x1003A, 0x10010, 0xA008B, 0x10000, 0x1003F, 0x10001, 0x10097, 0x1000F };
s32 unknownEndGameBonuses1_LuigiMotTbl[] = { 8, 0x2003A, 0x20010, 0xA008C, 0x20000, 0x2003F, 0x20001, 0x20097, 0x2000F };
s32 unknownEndGameBonuses1_PeachMotTbl[] = { 8, 0x6003A, 0x60010, 0xA008D, 0x60000, 0x6003F, 0x60001, 0x60097, 0x6000F };
s32 unknownEndGameBonuses1_YoshiMotTbl[] = { 8, 0x3003A, 0x30010, 0xA008E, 0x30000, 0x3003F, 0x30001, 0x30097, 0x3000F };
s32 unknownEndGameBonuses1_WarioMotTbl[] = { 8, 0x4003A, 0x40010, 0xA008F, 0x40000, 0x4003F, 0x40001, 0x40097, 0x4000F };
s32 unknownEndGameBonuses1_DonkeyMotTbl[] = { 8, 0x5003A, 0x50010, 0xA0090, 0x50000, 0x5003F, 0x50001, 0x50097, 0x5000F };

s32 unknownEndGameBonuses1_CharMotTbl[] = {
    (s32) unknownEndGameBonuses1_MarioMotTbl,
    (s32) unknownEndGameBonuses1_LuigiMotTbl,
    (s32) unknownEndGameBonuses1_PeachMotTbl,
    (s32) unknownEndGameBonuses1_YoshiMotTbl,
    (s32) unknownEndGameBonuses1_WarioMotTbl,
    (s32) unknownEndGameBonuses1_DonkeyMotTbl
};

u8 unknownEndGameBonuses1_SePanTbl[] = { 32, 48, 80, 96 };

extern u8 unknownEndGameBonuses1_BoardNo;
void unknownEndGameBonuses1_BackInit(void);
void unknownEndGameBonuses1_ObjInit(void);
void unknownEndGameBonuses1_Main(void);
void unknownEndGameBonuses1_ExitWatch(omObjData *obj);

typedef struct LocalGAMEMES {
    char unk_00[0x14];
    s16 strGId[16];
    s16 strSprId[16];
} LocalGAMEMES;

extern LocalGAMEMES unknownEndGameBonuses1_WinnerMes;
extern char *unknownEndGameBonuses1_WinnerText[];
extern s16 unknownEndGameBonuses1_WinnerTextPos[];
extern s32 unknownEndGameBonuses1_NumGroup[4];
extern s32 unknownEndGameBonuses1_NumAnim;

extern Object *unknownEndGameBonuses1_StarObj[];
extern s32 unknownEndGameBonuses1_ExitTimer;
extern Object *unknownEndGameBonuses1_NokoObj;
extern s32 unknownEndGameBonuses1_CoinModel[4];

void MBPlayerModelCreate(s16, void *);

void unknownEndGameBonuses1_OvlEntry(void) {
    unknownEndGameBonuses1_BoardNo = GwSystem.curBoardIndex;
    omInitObjMan(80, 80);
    unknownEndGameBonuses1_BackInit();
    unknownEndGameBonuses1_ObjInit();
    HuWinInit();
    omAddPrcObj(unknownEndGameBonuses1_Main, 0x300, 0x4000, 0);
    omAddObj(0x1000, 0, 0, -1, unknownEndGameBonuses1_ExitWatch);
    WipeColorSet(255, 255, 255);
    SetFadeInTypeAndTime(2, 16);
}

void unknownEndGameBonuses1_WinnerMesCreate(void) {
    s32 mes = GMesFontMesCreate(&unknownEndGameBonuses1_WinnerMes, unknownEndGameBonuses1_WinnerText[0], 0, -1, -1);
    s32 i;

    SprPosSet(unknownEndGameBonuses1_WinnerMes.strGId[mes], 0, unknownEndGameBonuses1_WinnerTextPos[0], unknownEndGameBonuses1_WinnerTextPos[1]);
    for (i = 1; i < 17; i++) {
        SprScaleSet(unknownEndGameBonuses1_WinnerMes.strGId[mes], i, 1.0f, 2.0f);
    }
}

void unknownEndGameBonuses1_WinnerMesKill(void) {
    GMesKillAllSpr(&unknownEndGameBonuses1_WinnerMes);
}

void unknownEndGameBonuses1_FlashMain(omObjData *obj) {
    obj->scale.x += 0.4f;
    obj->scale.y += 0.4f;
    obj->scale.z += 0.4f;
    if (obj->scale.x >= 5.0f) {
        Hu3DModelKill((s16) unknownEndGameBonuses1_FlashModel);
        unknownEndGameBonuses1_FlashModel = -1;
        unknownEndGameBonuses1_FlashObj = NULL;
        omDelObj(obj);
    }
}

char *unknownEndGameBonuses1_WinnerText[] = { "YOU ARE A WINNER" };
s16 unknownEndGameBonuses1_WinnerTextPos[] = { 160, 45 };

void HuSndSePanSet(s16 arg0, u8 arg1);

// The last star. work[0]: 0 swings over the players, 1 stops over player work[1], 2 flies on, 4 waits, 5 waits at
// trans.
void unknownEndGameBonuses1_StarMain(omObjData *obj) {
    switch (obj->work[0]) {
        case 0:
        case 1:
            HuSndSePanSet(unknownEndGameBonuses1_StarSe, (s32) (sinf(obj->scale.x * 0.017453292519943295) * 32.0f) + 64 & 0xFF);
            MBModelDispOn(unknownEndGameBonuses1_StarObj[obj->mdlcnt]);
            HuVecCopyXYZ(&unknownEndGameBonuses1_StarObj[obj->mdlcnt]->coords, sinf(obj->scale.x * 0.017453292519943295) * 350.0f + obj->trans.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y, obj->trans.z);
            unknownEndGameBonuses1_StarObj[obj->mdlcnt]->rot.x = 0.0f;
            unknownEndGameBonuses1_StarObj[obj->mdlcnt]->rot.z = 1.0f;
            if (obj->work[0] == 1) {
                if ((GwPlayer[obj->work[1]].player_obj->coords.x >= sinf(obj->scale.x * 0.017453292519943295) * 350.0f + obj->trans.x && GwPlayer[obj->work[1]].player_obj->coords.x <= sinf((obj->scale.x + 5.0f) * 0.017453292519943295) * 350.0f + obj->trans.x) || (GwPlayer[obj->work[1]].player_obj->coords.x <= sinf(obj->scale.x * 0.017453292519943295) * 350.0f + obj->trans.x && GwPlayer[obj->work[1]].player_obj->coords.x >= sinf((obj->scale.x + 5.0f) * 0.017453292519943295) * 350.0f + obj->trans.x)) {
                    HuVecCopyXYZ(&unknownEndGameBonuses1_StarObj[obj->mdlcnt]->coords, GwPlayer[obj->work[1]].player_obj->coords.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y, obj->trans.z);
                    obj->work[0] = 4;
                    obj->work[2] = 1;
                    obj->scale.y = 0.0f;
                    obj->rot.y = 0.0f;
                    unknownEndGameBonuses1_FlashModel = LoadFormFile(0xA0136, 0x2B9);
                    Hu3DModelPosSet(unknownEndGameBonuses1_FlashModel, GwPlayer[obj->work[1]].player_obj->coords.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y, obj->trans.z);
                    Hu3DModelScaleSet(unknownEndGameBonuses1_FlashModel, 3.0f, 3.0f, 3.0f);
                    unknownEndGameBonuses1_FlashObj = omAddObj(-0x8000, 1, 1, -1, unknownEndGameBonuses1_FlashMain);
                    unknownEndGameBonuses1_FlashObj->model[0] = unknownEndGameBonuses1_FlashModel;
                    unknownEndGameBonuses1_FlashObj->trans.x = GwPlayer[obj->work[1]].player_obj->coords.x;
                    unknownEndGameBonuses1_FlashObj->trans.y = sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y;
                    unknownEndGameBonuses1_FlashObj->trans.z = obj->trans.z;
                    unknownEndGameBonuses1_FlashObj->rot.x = 90.0f;
                    unknownEndGameBonuses1_FlashObj->rot.y = unknownEndGameBonuses1_FlashObj->rot.z = 0.0f;
                    unknownEndGameBonuses1_FlashObj->scale.x = unknownEndGameBonuses1_FlashObj->scale.y = unknownEndGameBonuses1_FlashObj->scale.z = 1.0f;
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
            HuVecCopyXYZ(&unknownEndGameBonuses1_StarObj[obj->mdlcnt]->coords, HmfModelData[*unknownEndGameBonuses1_StarObj[obj->mdlcnt]->omObj1->model].posX + obj->trans.x, HmfModelData[*unknownEndGameBonuses1_StarObj[obj->mdlcnt]->omObj1->model].posY + obj->trans.y, HmfModelData[*unknownEndGameBonuses1_StarObj[obj->mdlcnt]->omObj1->model].posZ + obj->trans.z);
            obj->work[3]++;
            obj->work[2]--;
            if (obj->work[2] == 0) {
                obj->trans.x = HmfModelData[*unknownEndGameBonuses1_StarObj[obj->mdlcnt]->omObj1->model].posX;
                obj->trans.y = HmfModelData[*unknownEndGameBonuses1_StarObj[obj->mdlcnt]->omObj1->model].posY;
                obj->trans.z = HmfModelData[*unknownEndGameBonuses1_StarObj[obj->mdlcnt]->omObj1->model].posZ;
                obj->rot.y = 0.0f;
                obj->work[0] = 5;
            }
            break;
        case 4:
            HuVecCopyXYZ(&unknownEndGameBonuses1_StarObj[obj->mdlcnt]->coords, GwPlayer[obj->work[1]].player_obj->coords.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y + sinf(obj->rot.y * 0.017453292519943295) * 8.0f, obj->trans.z);
            obj->rot.y += 10.0f;
            if (obj->rot.y >= 360.0f) {
                obj->rot.y -= 360.0f;
            }
            break;
        case 5:
            HuVecCopyXYZ(&unknownEndGameBonuses1_StarObj[obj->mdlcnt]->coords, obj->trans.x, sinf(obj->rot.y * 0.017453292519943295) * 8.0f + obj->trans.y, obj->trans.z);
            obj->rot.y += 10.0f;
            if (obj->rot.y >= 360.0f) {
                obj->rot.y -= 360.0f;
            }
            break;
    }
}

// Makes the highest number grow and shrink.
void unknownEndGameBonuses1_NumMain(omObjData *obj) {
    f32 scale;
    s32 i;
    s32 *groups;

    scale = sinf(obj->rot.x * (M_PI / 180.0)) * 0.3f + 1.0;
    for (i = 0; i < obj->work[1]; i++) {
        groups = unknownEndGameBonuses1_NumGroup;
        SprScaleSet(groups[obj->work[0]], i, scale, scale);
    }
    obj->rot.x += 30.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Creates the digits for a number of coins.
void unknownEndGameBonuses1_CoinNumCreate(void) {
    s32 digits[3];
    Vec pos;
    Vec2f screenPos;
    void *data;
    s32 i;
    s32 j;
    s32 digitNum;
    s32 value;

    data = DataRead(0xA0129);
    unknownEndGameBonuses1_NumAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        unknownEndGameBonuses1_NumGroup[i] = SprCreate(3, 5);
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
            SprAnimSet(unknownEndGameBonuses1_NumGroup[i], j, unknownEndGameBonuses1_NumAnim, 0);
            HuSprAnmModeSet(unknownEndGameBonuses1_NumGroup[i], j, 1);
            HuSprAnmSet(unknownEndGameBonuses1_NumGroup[i], j, digits[j], 0);
            SprPrioSet(unknownEndGameBonuses1_NumGroup[i], j, 0x4790);
            SprAttrSet(unknownEndGameBonuses1_NumGroup[i], j, 0x1000);
            HuSprColorSet(unknownEndGameBonuses1_NumGroup[i], j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = GwPlayer[i].player_obj->coords.x;
                pos.y = GwPlayer[i].player_obj->coords.y + 300.0f;
                pos.z = GwPlayer[i].player_obj->coords.z;
                MBCamera3Dto2D(&pos, &screenPos);
                SprPosSet(unknownEndGameBonuses1_NumGroup[i], 0, screenPos.x - (digitNum - 1) * 7, screenPos.y);
            } else {
                SprPosSet(unknownEndGameBonuses1_NumGroup[i], j, j * 14, 0);
            }
        }
        value = GwPlayer[i].coins;
        for (j = 0; j < 4; j++) {
            if (j != i && value < GwPlayer[j].coins) {
                value = GwPlayer[j].coins;
            }
        }
        if (value == GwPlayer[i].coins) {
            unknownEndGameBonuses1_NumObj[i] = omAddObj(0x1000, 0, 0, -1, unknownEndGameBonuses1_NumMain);
            unknownEndGameBonuses1_NumObj[i]->work[0] = i;
            unknownEndGameBonuses1_NumObj[i]->work[1] = digitNum;
            unknownEndGameBonuses1_NumObj[i]->rot.x = 0.0f;
        }
    }
}

// Frees the digits for the coins.
void unknownEndGameBonuses1_CoinNumKill(void) {
    s32 i = 0;
    omObjData **objs = unknownEndGameBonuses1_NumObj;
    s32 *slots = unknownEndGameBonuses1_NumGroup;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        SprKill(slots[i]);
    }
    SprAnimKill(unknownEndGameBonuses1_NumAnim);
    HuPrcVSleep();
}

// Creates the digits for a number of stars.
void unknownEndGameBonuses1_StarNumCreate(void) {
    s32 digits[2];
    Vec pos;
    Vec2f screenPos;
    void *data;
    s32 i;
    s32 j;
    s32 digitNum;
    s32 value;

    data = DataRead(0xA0129);
    unknownEndGameBonuses1_NumAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        unknownEndGameBonuses1_NumGroup[i] = SprCreate(2, 5);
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
            SprAnimSet(unknownEndGameBonuses1_NumGroup[i], j, unknownEndGameBonuses1_NumAnim, 0);
            HuSprAnmModeSet(unknownEndGameBonuses1_NumGroup[i], j, 1);
            HuSprAnmSet(unknownEndGameBonuses1_NumGroup[i], j, digits[j], 0);
            SprPrioSet(unknownEndGameBonuses1_NumGroup[i], j, 0x4790);
            SprAttrSet(unknownEndGameBonuses1_NumGroup[i], j, 0x1000);
            HuSprColorSet(unknownEndGameBonuses1_NumGroup[i], j, 0xFF, 0xFF, 0);
            if (j == 0) {
                pos.x = GwPlayer[i].player_obj->coords.x;
                pos.y = GwPlayer[i].player_obj->coords.y + 300.0f;
                pos.z = GwPlayer[i].player_obj->coords.z;
                MBCamera3Dto2D(&pos, &screenPos);
                SprPosSet(unknownEndGameBonuses1_NumGroup[i], 0, screenPos.x - (digitNum - 1) * 7, screenPos.y);
            } else {
                SprPosSet(unknownEndGameBonuses1_NumGroup[i], j, j * 14, 0);
            }
        }
        value = GwPlayer[i].stars;
        for (j = 0; j < 4; j++) {
            if (j != i && value < GwPlayer[j].stars) {
                value = GwPlayer[j].stars;
            }
        }
        if (value == GwPlayer[i].stars) {
            unknownEndGameBonuses1_NumObj[i] = omAddObj(0x1000, 0, 0, -1, unknownEndGameBonuses1_NumMain);
            unknownEndGameBonuses1_NumObj[i]->work[0] = i;
            unknownEndGameBonuses1_NumObj[i]->work[1] = digitNum;
            unknownEndGameBonuses1_NumObj[i]->rot.x = 0.0f;
        }
    }
}

// Frees the digits for the stars.
void unknownEndGameBonuses1_StarNumKill(void) {
    s32 i = 0;
    omObjData **objs = unknownEndGameBonuses1_NumObj;
    s32 *slots = unknownEndGameBonuses1_NumGroup;

    for (; i < 4; i++) {
        if (objs[i] != NULL) {
            omDelObj(objs[i]);
            objs[i] = NULL;
        }
        SprKill(slots[i]);
    }
    SprAnimKill(unknownEndGameBonuses1_NumAnim);
    HuPrcVSleep();
}

void HuSndSePanSet(s16 arg0, u8 arg1);

// Gives a star to every marked player. boardWork[10] and on counts the bonus stars.
void unknownEndGameBonuses1_BonusStarGive(s32 count, u8 *flags) {
    s16 seIds[4] = {0x67, 0x68, 0x69, 0x67};
    s32 seCount = 0;
    s32 y;
    s32 i;
    s32 frame;
    s32 se;

    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            GwCommon.boardWork[10 + i]++;
            MBMotionShiftSetQuick(GwPlayer[i].player_obj, 7, 0);
            se = (s16)PlaySound(seIds[seCount++]);
            if (count != 1) {
                HuSndSePanSet(se, unknownEndGameBonuses1_SePanTbl[i]);
            }
            unknownEndGameBonuses1_StarTrail[i] = MBTrailCreate(unknownEndGameBonuses1_StarObj[i], 1);
            for (frame = 0, y = 800; y >= 250; y -= 15, frame++) {
                MBModelDispOn(unknownEndGameBonuses1_StarObj[i]);
                HuVecCopyXYZ(&unknownEndGameBonuses1_StarObj[i]->coords, GwPlayer[i].player_obj->coords.x, y + GwPlayer[i].player_obj->coords.y, GwPlayer[i].player_obj->coords.z - 50.0f);
                unknownEndGameBonuses1_StarObj[i]->rot.x = sinf(((y * 2 - 160) * (M_PI / 180.0)));
                unknownEndGameBonuses1_StarObj[i]->rot.z = cosf(((y * 2 - 160) * (M_PI / 180.0)));
                if (frame == 9) {
                    se = CharFXPlayPlayer(1105, i);
                    if (count != 1) {
                        HuSndSePanSet(se, unknownEndGameBonuses1_SePanTbl[i]);
                    }
                }
                HuPrcVSleep();
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            MBTrailStop(unknownEndGameBonuses1_StarTrail[i]);
            unknownEndGameBonuses1_StarTrail[i] = NULL;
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
            unknownEndGameBonuses1_StarObj[i]->xScale -= 0.1f;
            unknownEndGameBonuses1_StarObj[i]->yScale -= 0.1f;
            unknownEndGameBonuses1_StarObj[i]->zScale -= 0.1f;
            unknownEndGameBonuses1_StarObj[i]->coords.y -= 20.0f;
        }
        HuPrcVSleep();
    } while (!(unknownEndGameBonuses1_StarObj[0]->xScale <= 0.05f));
    for (i = 0; i < 4; i++) {
        MBModelDispOff(unknownEndGameBonuses1_StarObj[i]);
        HuVecCopyXYZ(&unknownEndGameBonuses1_StarObj[i]->xScale, 0.75f, 0.75f, 0.75f);
        unknownEndGameBonuses1_StarObj[i]->coords.y = 800.0f;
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
void unknownEndGameBonuses1_Main(void) {
    s32 work[4][4];
    u8 state[4];
    u8 frames[4];
    u8 flags[4];
    s32 i;
    s32 j;
    s32 k;
    s16 window;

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
            unknownEndGameBonuses1_StarTrail[i] = MBTrailCreate(unknownEndGameBonuses1_StarObj[i], 1);
        }
    }
    for (k = 200; k < 800; k += 15) {
        for (i = 0; i < 4; i++) {
            if (work[1][i] > 0) {
                MBModelDispOn(unknownEndGameBonuses1_StarObj[i]);
                HuVecCopyXYZ(&unknownEndGameBonuses1_StarObj[i]->coords, GwPlayer[i].player_obj->coords.x, k + GwPlayer[i].player_obj->coords.y, GwPlayer[i].player_obj->coords.z);
                unknownEndGameBonuses1_StarObj[i]->rot.x = sinf(k * 2 * 0.017453292519943295);
                unknownEndGameBonuses1_StarObj[i]->rot.z = cosf(k * 2 * 0.017453292519943295);
            }
        }
        HuPrcVSleep();
        if (k == 350) {
            unknownEndGameBonuses1_StarNumCreate();
        }
    }
    for (i = 0; i < 4; i++) {
        if (work[1][i] > 0) {
            MBTrailStop(unknownEndGameBonuses1_StarTrail[i]);
            unknownEndGameBonuses1_StarTrail[i] = NULL;
        }
    }
    MBPlayerButtonWait();
    unknownEndGameBonuses1_StarNumKill();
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
            Hu3DModelAttrChange(unknownEndGameBonuses1_CoinModel[i], 4, 0);
            Hu3DModelPosSet(unknownEndGameBonuses1_CoinModel[i], GwPlayer[i].player_obj->coords.x, k + GwPlayer[i].player_obj->coords.y, GwPlayer[i].player_obj->coords.z);
            Hu3DModelRotSet(unknownEndGameBonuses1_CoinModel[i], 0.0f, j, 0.0f);
            Hu3DModelScaleSet(unknownEndGameBonuses1_CoinModel[i], 0.25f - j / 1000.0f, 0.25f - j / 1000.0f, 0.25f - j / 1000.0f);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrChange(unknownEndGameBonuses1_CoinModel[i], 4, 4);
    }
    unknownEndGameBonuses1_CoinNumCreate();
    MBPlayerButtonWait();
    unknownEndGameBonuses1_CoinNumKill();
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
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses1_WinnerPos, 1, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses1_WinnerPos, 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 5, 2);
        HuPrcSleep(30);
        MBTweenTurnCreate(work[0][0], Hu3DCameraCur, 1, 0);
    }
    if (k != 4) {
        unknownEndGameBonuses1_BonusStarGive(k, flags);
    }
    if (k == 1) {
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses1_PlayerPosTbl[work[0][0]], 10, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses1_PlayerPosTbl[work[0][0]], 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 5, 2);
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
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses1_WinnerPos, 1, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses1_WinnerPos, 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 5, 2);
        HuPrcSleep(30);
        MBTweenTurnCreate(work[0][0], Hu3DCameraCur, 1, 0);
    }
    if (k != 4) {
        unknownEndGameBonuses1_BonusStarGive(k, flags);
    }
    if (k == 1) {
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses1_PlayerPosTbl[work[0][0]], 10, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses1_PlayerPosTbl[work[0][0]], 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 5, 2);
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
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses1_WinnerPos, 1, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses1_WinnerPos, 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 5, 2);
        HuPrcSleep(30);
        MBTweenTurnCreate(work[0][0], Hu3DCameraCur, 1, 0);
    }
    if (k != 4) {
        unknownEndGameBonuses1_BonusStarGive(k, flags);
    }
    if (k == 1) {
        MBTweenTurnCreate(work[0][0], &unknownEndGameBonuses1_PlayerPosTbl[work[0][0]], 10, 0);
        MBTweenMoveCreate(work[0][0], &unknownEndGameBonuses1_PlayerPosTbl[work[0][0]], 30, 0);
        MBMotionShiftSetQuick(GwPlayer[work[0][0]].player_obj, 5, 2);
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
    unknownEndGameBonuses1_AnnounceSe = PlaySound(0x479);
    unknownEndGameBonuses1_StarSe = PlaySound(0x62);
    unknownEndGameBonuses1_StarTrail[0] = MBTrailCreate(unknownEndGameBonuses1_StarObj[0], 0);
    unknownEndGameBonuses1_LastStarObj = omAddObj(0x1000, 0, 0, -1, unknownEndGameBonuses1_StarMain);
    unknownEndGameBonuses1_LastStarObj->mdlcnt = 0;
    unknownEndGameBonuses1_LastStarObj->scale.x = 0.0f;
    unknownEndGameBonuses1_LastStarObj->trans.x = 0.0f;
    unknownEndGameBonuses1_LastStarObj->trans.y = GwPlayer[0].player_obj->coords.y + 250.0f;
    unknownEndGameBonuses1_LastStarObj->trans.z = GwPlayer[0].player_obj->coords.z - 100.0f;
    unknownEndGameBonuses1_LastStarObj->work[0] = 0;
    unknownEndGameBonuses1_LastStarObj->work[3] = 0;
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
    unknownEndGameBonuses1_LastStarObj->work[0] = 1;
    unknownEndGameBonuses1_LastStarObj->work[1] = i;
    unknownEndGameBonuses1_LastStarObj->work[2] = 0;
    while (1) {
        if (unknownEndGameBonuses1_LastStarObj->work[2] != 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuAudFXStop(unknownEndGameBonuses1_AnnounceSe);
    HuAudFXStop(unknownEndGameBonuses1_StarSe);
    PlaySound(0x64);
    MBTrailStop(unknownEndGameBonuses1_StarTrail[0]);
    unknownEndGameBonuses1_StarTrail[0] = NULL;
    HuPrcSleep(10);
    PlayMusic(63);
    for (j = 0; j < 4; j++) {
        if (j == i) {
            MBMotionSet(GwPlayer[j].player_obj, 0, 0);
            MBMotionEndShiftSet(GwPlayer[j].player_obj, 3, 2);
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
    for (j = 0; j < 4; j++) {
        GwCommon.boardWork[work[3][j]] = j;
    }
    unknownEndGameBonuses1_LastStarObj->work[0] = 5;
    unknownEndGameBonuses1_LastStarObj->trans.x = HmfModelData[*unknownEndGameBonuses1_StarObj[0]->omObj1->model].posX;
    unknownEndGameBonuses1_LastStarObj->trans.y = sinf(2.0f * unknownEndGameBonuses1_LastStarObj->scale.x * 0.017453292519943295) * 20.0f + unknownEndGameBonuses1_LastStarObj->trans.y;
    unknownEndGameBonuses1_LastStarObj->trans.z = HmfModelData[*unknownEndGameBonuses1_StarObj[0]->omObj1->model].posZ;
    MBTweenTurnCreate(GwCommon.boardWork[0], &unknownEndGameBonuses1_FinalPosTbl[0], 1, 0);
    MBTweenMoveCreate(GwCommon.boardWork[0], &unknownEndGameBonuses1_FinalPosTbl[0], 30, 0);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 5, 2);
    HuPrcSleep(30);
    MBTweenTurnCreate(GwCommon.boardWork[0], Hu3DCameraCur, 1, 0);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 3, 2);
    HuPrcSleep(20);
    MBTweenTurnCreate(GwCommon.boardWork[0], &unknownEndGameBonuses1_PlayerPosTbl[GwCommon.boardWork[0]], 20, 0);
    HuPrcSleep(20);
    unknownEndGameBonuses1_StarTrail[0] = MBTrailCreate(unknownEndGameBonuses1_StarObj[0], 0);
    unknownEndGameBonuses1_LastStarObj->work[0] = 2;
    unknownEndGameBonuses1_LastStarObj->trans.x = (GwPlayer[GwCommon.boardWork[0]].player_obj->coords.x - HmfModelData[*unknownEndGameBonuses1_StarObj[0]->omObj1->model].posX) / 20.0f;
    unknownEndGameBonuses1_LastStarObj->trans.z = (GwPlayer[GwCommon.boardWork[0]].player_obj->coords.z - 100.0f - HmfModelData[*unknownEndGameBonuses1_StarObj[0]->omObj1->model].posZ) / 20.0f;
    unknownEndGameBonuses1_LastStarObj->trans.y = (300.0f - HmfModelData[*unknownEndGameBonuses1_StarObj[0]->omObj1->model].posY) / 20.0f;
    unknownEndGameBonuses1_LastStarObj->work[2] = 20;
    for (j = 0, i = 1; j < 4; j++) {
        if (j != GwCommon.boardWork[0]) {
            MBTweenTurnCreate(j, &unknownEndGameBonuses1_FinalPosTbl[i], 5, 0);
            MBTweenMoveCreate(j, &unknownEndGameBonuses1_FinalPosTbl[i++], 20, 0);
            MBMotionShiftSetQuick(GwPlayer[j].player_obj, 5, 2);
        }
    }
    HuPrcSleep(20);
    MBTrailStop(unknownEndGameBonuses1_StarTrail[0]);
    unknownEndGameBonuses1_StarTrail[0] = NULL;
    for (j = 0; j < 4; j++) {
        if (j != GwCommon.boardWork[0]) {
            MBMotionShiftSetQuick(GwPlayer[j].player_obj, 3, 2);
            MBTweenTurnCreate(j, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 10, 0);
        }
    }
    MBTweenTurnCreate(0, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 10, unknownEndGameBonuses1_NokoObj);
    MBTweenTurnCreate(GwCommon.boardWork[0], Hu3DCameraCur, 20, 0);
    HuPrcSleep(30);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 6, 0);
    while (1) {
        if (MBMotionCheck(GwPlayer[GwCommon.boardWork[0]].player_obj) & 1) {
            break;
        }
        HuPrcVSleep();
    }
    unknownEndGameBonuses1_WinnerMesCreate();
    MBPlayerButtonWait();
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void unknownEndGameBonuses1_ExitMain(void) {
    HuWinAllKill();
    omOvlGotoEx(0x40, 0, 0x1094);
}

void unknownEndGameBonuses1_ExitDelay(omObjData *obj) {
    s32 timer;

    timer = unknownEndGameBonuses1_ExitTimer + 1;
    unknownEndGameBonuses1_ExitTimer = timer;
    if (timer >= 5) {
        obj->func_ptr = unknownEndGameBonuses1_ExitMain;
    }
}

void unknownEndGameBonuses1_BackKill(void);
void unknownEndGameBonuses1_ObjKill(void);
void MBTrailPieceStop(void);

void unknownEndGameBonuses1_ExitFadeWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        unknownEndGameBonuses1_BackKill();
        unknownEndGameBonuses1_ObjKill();
        MBTrailPieceStop();
        unknownEndGameBonuses1_WinnerMesKill();
        unknownEndGameBonuses1_ExitTimer = 0;
        obj->func_ptr = unknownEndGameBonuses1_ExitDelay;
    }
}

void unknownEndGameBonuses1_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(0, 20);
        obj->func_ptr = unknownEndGameBonuses1_ExitFadeWait;
    }
}

s32 MBStarModelBigCreate(void);

// Sets up the systems of the board and loads the characters.
void unknownEndGameBonuses1_ObjInit(void) {
    Object *noko;
    s32 i;

    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, (void *) unknownEndGameBonuses1_CharMotTbl[GwPlayer[i].character]);
        HuCharFaceMotionLoad(*GwPlayer[i].player_obj->omObj1->model, GwPlayer[i].character, 0);
        GwPlayer[i].player_obj->coords.x = unknownEndGameBonuses1_PlayerPosTbl[i].x;
        GwPlayer[i].player_obj->coords.y = unknownEndGameBonuses1_PlayerPosTbl[i].y;
        GwPlayer[i].player_obj->coords.z = unknownEndGameBonuses1_PlayerPosTbl[i].z;
        GwPlayer[i].flags |= 2;
        MBVecDirGet(&GwPlayer[i].player_obj->coords, &Hu3DCameraCur->pos, &GwPlayer[i].player_obj->rot);
    }
    noko = unknownEndGameBonuses1_NokoObj = MBModelCreate(8, NULL);
    noko->coords.x = unknownEndGameBonuses1_NokoPos.x;
    noko->coords.y = unknownEndGameBonuses1_NokoPos.y;
    noko->coords.z = unknownEndGameBonuses1_NokoPos.z;
    MBVecDirGet(&noko->coords, &Hu3DCameraCur->pos, &noko->rot);
    MBFlagCreate(*unknownEndGameBonuses1_NokoObj->omObj1->model);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            unknownEndGameBonuses1_StarObj[0] = MBModelCreate(0x40, NULL);
            MBModelDispOff(unknownEndGameBonuses1_StarObj[0]);
            unknownEndGameBonuses1_CoinModel[0] = MBStarModelBigCreate();
            Hu3DModelAttrChange(unknownEndGameBonuses1_CoinModelNo[0].no, 4, 4);
        } else {
            unknownEndGameBonuses1_StarObj[i] = MBModelParamCreate(unknownEndGameBonuses1_StarObj[0]);
            MBModelDispOff(unknownEndGameBonuses1_StarObj[i]);
            unknownEndGameBonuses1_CoinModel[i] = Hu3DModelLink(unknownEndGameBonuses1_CoinModelNo[0].no);
        }
        HuVecCopyXYZ(&unknownEndGameBonuses1_StarObj[i]->coords, GwPlayer[i].player_obj->coords.x, GwPlayer[i].player_obj->coords.y + 800.0f, GwPlayer[i].player_obj->coords.z);
        HuVecCopyXYZ(&unknownEndGameBonuses1_StarObj[i]->xScale, 0.75f, 0.75f, 0.75f);
        unknownEndGameBonuses1_StarObj[i]->rot.x = 0.0f;
        unknownEndGameBonuses1_StarObj[i]->rot.z = 1.0f;
        Hu3DModelPosSet(unknownEndGameBonuses1_CoinModel[i], GwPlayer[i].player_obj->coords.x, GwPlayer[i].player_obj->coords.y + 200.0f, GwPlayer[i].player_obj->coords.z);
        Hu3DModelScaleSet(unknownEndGameBonuses1_CoinModel[i], 0.25f, 0.25f, 0.25f);
        Hu3DModelRotSet(unknownEndGameBonuses1_CoinModel[i], 0.0f, 0.0f, 0.0f);
    }
}

// Frees all models and objects.
void unknownEndGameBonuses1_ObjKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    MBCameraProcKill();
    MBModelKill(unknownEndGameBonuses1_NokoObj);
    for (i = 0; i < 4; i++) {
        MBModelKill(unknownEndGameBonuses1_StarObj[i]);
        Hu3DModelKill(unknownEndGameBonuses1_CoinModel[i]);
        if (unknownEndGameBonuses1_NumObj[i] != NULL) {
            omDelObj(unknownEndGameBonuses1_NumObj[i]);
        }
        if (unknownEndGameBonuses1_StarTrail[i] != NULL) {
            MBTrailStop(unknownEndGameBonuses1_StarTrail[i]);
        }
    }if (unknownEndGameBonuses1_LastStarObj != NULL) {
        omDelObj(unknownEndGameBonuses1_LastStarObj);
    }
    if (unknownEndGameBonuses1_FlashModel != -1) {
        Hu3DModelKill(unknownEndGameBonuses1_FlashModel);
        unknownEndGameBonuses1_FlashModel = -1;
    }
    if (unknownEndGameBonuses1_FlashObj != NULL) {
        omDelObj(unknownEndGameBonuses1_FlashObj);
        unknownEndGameBonuses1_FlashObj = NULL;
    }
    MBMotionEndShiftClose();
}

void unknownEndGameBonuses1_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(unknownEndGameBonuses1_BackNoTbl[unknownEndGameBonuses1_BoardNo]);
}

void unknownEndGameBonuses1_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
