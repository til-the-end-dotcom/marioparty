// End of Mini-Game Stadium: Koopa Troopa names the winner. Players with the same number of coins roll dice for their
// rank first. The winner gets the Star Cup.

#include "common.h"
#include "312850.h"

omObjData *minigameStadiumResults_CupObjPtr = NULL;
// work[0] is the mode of PointerMain, work[1] the winner, work[2] is set when the winner is found.
omObjData *minigameStadiumResults_PointerObj = NULL;
s32 minigameStadiumResults_CupTrail = 0;
s32 minigameStadiumResults_FlashModel = -1;
omObjData *minigameStadiumResults_FlashObj = NULL;

Vec3f minigameStadiumResults_PlayerPosTbl[] = {
    { -190.0f, 0.0f, 2120.0f },
    { -15.0f, 0.0f, 2120.0f },
    { 160.0f, 0.0f, 2120.0f },
    { 335.0f, 0.0f, 2120.0f }
};

// Places of the winner and of the other three for the ceremony.
Vec3f minigameStadiumResults_CupPosTbl[] = {
    { 0.0f, 25.0f, 2500.0f },
    { -200.0f, 0.0f, 2200.0f },
    { 175.0f, 0.0f, 2200.0f },
    { 325.0f, 0.0f, 2200.0f }
};

Vec3f minigameStadiumResults_CupStartPos = { 0.0f, 600.0f, 2250.0f };
Vec3f minigameStadiumResults_CupPos = { 0.0f, 300.0f, 2250.0f };
Vec3f minigameStadiumResults_NokoPos = { -345.0f, 0.0f, 2040.0f };
s32 minigameStadiumResults_MarioMotTbl[] = { 8, 0x1003A, 0x10010, 0xA008B, 0x10000, 0x1003F, 0x10001, 0x10097, 0x1000F };
s32 minigameStadiumResults_LuigiMotTbl[] = { 8, 0x2003A, 0x20010, 0xA008C, 0x20000, 0x2003F, 0x20001, 0x20097, 0x2000F };
s32 minigameStadiumResults_PeachMotTbl[] = { 8, 0x6003A, 0x60010, 0xA008D, 0x60000, 0x6003F, 0x60001, 0x60097, 0x6000F };
s32 minigameStadiumResults_YoshiMotTbl[] = { 8, 0x3003A, 0x30010, 0xA008E, 0x30000, 0x3003F, 0x30001, 0x30097, 0x3000F };
s32 minigameStadiumResults_WarioMotTbl[] = { 8, 0x4003A, 0x40010, 0xA008F, 0x40000, 0x4003F, 0x40001, 0x40097, 0x4000F };
s32 minigameStadiumResults_DonkeyMotTbl[] = { 8, 0x5003A, 0x50010, 0xA0090, 0x50000, 0x5003F, 0x50001, 0x50097, 0x5000F };

s32 minigameStadiumResults_PlayerMotTbl[] = {
    (s32) minigameStadiumResults_MarioMotTbl,
    (s32) minigameStadiumResults_LuigiMotTbl,
    (s32) minigameStadiumResults_PeachMotTbl,
    (s32) minigameStadiumResults_YoshiMotTbl,
    (s32) minigameStadiumResults_WarioMotTbl,
    (s32) minigameStadiumResults_DonkeyMotTbl
};

void minigameStadiumResults_ResultMain(void);
void minigameStadiumResults_ObjInit(void);
void minigameStadiumResults_BackInit();
void minigameStadiumResults_ExitWatch(omObjData *obj);

typedef struct LocalGAMEMES {
    char unk_00[0x14];
    s16 strGId[16];
    s16 strSprId[16];
} LocalGAMEMES;

extern LocalGAMEMES minigameStadiumResults_WinnerGMes;
extern char *minigameStadiumResults_WinnerMesTbl[];
extern s16 minigameStadiumResults_WinnerMesPos[];

typedef struct CupModelObj {
/* 0x00 */ char pad_00[0x2C];
/* 0x2C */ f32 rotZ;
} CupModelObj;

typedef struct CupModel {
/* 0x00 */ char pad_00[0x18];
/* 0x18 */ f32 rotX;
/* 0x1C */ char pad_1C[0x4];
/* 0x20 */ f32 rotZ;
/* 0x24 */ char pad_24[0x18];
/* 0x3C */ struct CupModelObj *obj;
} CupModel;

typedef struct CupObj {
/* 0x00 */ char pad_00[0x18];
/* 0x18 */ f32 baseX;
/* 0x1C */ f32 baseY;
/* 0x20 */ f32 baseZ;
/* 0x24 */ f32 rotTime;
/* 0x28 */ f32 swayTime;
/* 0x2C */ char pad_2C[0x20];
/* 0x4C */ u8 waitTime;
} CupObj;

extern Object *minigameStadiumResults_CupModelPtr;

void MBPlayerModelCreate(s16, void *);
void MBDiceValueClear(void);
void MBDiceBlockCreate(s32);

// Sets up the scene.
void minigameStadiumResults_OvlEntry(void) {
    omInitObjMan(0x50, 0x50);
    minigameStadiumResults_BackInit();
    minigameStadiumResults_ObjInit();
    HuWinInit();
    omAddPrcObj(minigameStadiumResults_ResultMain, 0x300, 0x4000, 0);
    omAddObj(0x1000, 0, 0, -1, &minigameStadiumResults_ExitWatch);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    SetFadeInTypeAndTime(2, 0x10);
}

// Shows "YOU ARE A WINNER".
void minigameStadiumResults_WinnerMesCreate(void) {
    s32 line = GMesFontMesCreate(&minigameStadiumResults_WinnerGMes, minigameStadiumResults_WinnerMesTbl[0], 0, -1, -1);
    s32 i;

    SprPosSet(minigameStadiumResults_WinnerGMes.strGId[line], 0, minigameStadiumResults_WinnerMesPos[0], minigameStadiumResults_WinnerMesPos[1]);
    for (i = 1; i < 17; i++) {
        SprScaleSet(minigameStadiumResults_WinnerGMes.strGId[line], i, 1.0f, 2.0f);
    }
}

void minigameStadiumResults_WinnerMesKill(void) {
    GMesKillAllSpr(&minigameStadiumResults_WinnerGMes);
}

// A flash that grows and disappears where the pointer has stopped.
void minigameStadiumResults_FlashMain(omObjData *obj) {
    obj->scale.x += 0.4f;
    obj->scale.y += 0.4f;
    obj->scale.z += 0.4f;
    if (obj->scale.x >= 5.0f) {
        Hu3DModelKill((s16) minigameStadiumResults_FlashModel);
        minigameStadiumResults_FlashModel = -1;
        minigameStadiumResults_FlashObj = 0;
        omDelObj(obj);
    }
}

char *minigameStadiumResults_WinnerMesTbl[] = { "YOU ARE A WINNER" };
s16 minigameStadiumResults_WinnerMesPos[] = { 160, 45 };

void HuSndSePanSet(s16 arg0, u8 arg1);

// Pointer: 0 and 1 = flies to and fro (1 = stops above the winner), 2 = follows its motion, 4 and 5 = floats.
void minigameStadiumResults_PointerMain(omObjData *obj) {
    switch (obj->work[0]) {
        case 0:
        case 1:
            HuSndSePanSet(minigameStadiumResults_PointerSe, (s32) (sinf(obj->scale.x * 0.017453292519943295) * 32.0f) + 64 & 0xFF);
            MBModelDispOn(minigameStadiumResults_PointerModel);
            HuVecCopyXYZ(&minigameStadiumResults_PointerModel->coords, sinf(obj->scale.x * 0.017453292519943295) * 350.0f + obj->trans.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y, obj->trans.z);
            minigameStadiumResults_PointerModel->rot.x = 0.0f;
            minigameStadiumResults_PointerModel->rot.z = 1.0f;
            if (obj->work[0] == 1) {
                if ((GwPlayer[obj->work[1]].player_obj->coords.x >= sinf(obj->scale.x * 0.017453292519943295) * 350.0f + obj->trans.x && GwPlayer[obj->work[1]].player_obj->coords.x <= sinf((obj->scale.x + 5.0f) * 0.017453292519943295) * 350.0f + obj->trans.x) || (GwPlayer[obj->work[1]].player_obj->coords.x <= sinf(obj->scale.x * 0.017453292519943295) * 350.0f + obj->trans.x && GwPlayer[obj->work[1]].player_obj->coords.x >= sinf((obj->scale.x + 5.0f) * 0.017453292519943295) * 350.0f + obj->trans.x)) {
                    HuVecCopyXYZ(&minigameStadiumResults_PointerModel->coords, GwPlayer[obj->work[1]].player_obj->coords.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y, obj->trans.z);
                    obj->work[0] = 4;
                    obj->work[2] = 1;
                    obj->scale.y = 0.0f;
                    obj->rot.y = 0.0f;
                    minigameStadiumResults_FlashModel = LoadFormFile(0xA0136, 0x2B9);
                    Hu3DModelPosSet(minigameStadiumResults_FlashModel, GwPlayer[obj->work[1]].player_obj->coords.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y + 80.0f, obj->trans.z);
                    Hu3DModelScaleSet(minigameStadiumResults_FlashModel, 4.0f, 4.0f, 4.0f);
                    minigameStadiumResults_FlashObj = omAddObj(-0x8000, 1, 1, -1, minigameStadiumResults_FlashMain);
                    minigameStadiumResults_FlashObj->model[0] = minigameStadiumResults_FlashModel;
                    minigameStadiumResults_FlashObj->trans.x = GwPlayer[obj->work[1]].player_obj->coords.x;
                    minigameStadiumResults_FlashObj->trans.y = sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y + 80.0f;
                    minigameStadiumResults_FlashObj->trans.z = obj->trans.z;
                    minigameStadiumResults_FlashObj->rot.x = 90.0f;
                    minigameStadiumResults_FlashObj->rot.y = minigameStadiumResults_FlashObj->rot.z = 0.0f;
                    minigameStadiumResults_FlashObj->scale.x = minigameStadiumResults_FlashObj->scale.y = minigameStadiumResults_FlashObj->scale.z = 1.0f;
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
            HuVecCopyXYZ(&minigameStadiumResults_PointerModel->coords, HmfModelData[*minigameStadiumResults_PointerModel->omObj1->model].posX + obj->trans.x, HmfModelData[*minigameStadiumResults_PointerModel->omObj1->model].posY + obj->trans.y, HmfModelData[*minigameStadiumResults_PointerModel->omObj1->model].posZ + obj->trans.z);
            obj->work[3]++;
            obj->work[2]--;
            if (obj->work[2] == 0) {
                obj->trans.x = HmfModelData[*minigameStadiumResults_PointerModel->omObj1->model].posX;
                obj->trans.y = HmfModelData[*minigameStadiumResults_PointerModel->omObj1->model].posY;
                obj->trans.z = HmfModelData[*minigameStadiumResults_PointerModel->omObj1->model].posZ;
                obj->rot.y = 0.0f;
                obj->work[0] = 5;
            }
            break;
        case 4:
            HuVecCopyXYZ(&minigameStadiumResults_PointerModel->coords, GwPlayer[obj->work[1]].player_obj->coords.x, sinf(2.0f * obj->scale.x * 0.017453292519943295) * 20.0f + obj->trans.y + sinf(obj->rot.y * 0.017453292519943295) * 8.0f, obj->trans.z);
            obj->rot.y += 10.0f;
            if (obj->rot.y >= 360.0f) {
                obj->rot.y -= 360.0f;
            }
            break;
        case 5:
            HuVecCopyXYZ(&minigameStadiumResults_PointerModel->coords, obj->trans.x, sinf(obj->rot.y * 0.017453292519943295) * 8.0f + obj->trans.y, obj->trans.z);
            obj->rot.y += 10.0f;
            if (obj->rot.y >= 360.0f) {
                obj->rot.y -= 360.0f;
            }
            break;
    }
}

// Turns the Star Cup and lets it float.
void minigameStadiumResults_CupMain(CupObj *obj) {
    f32 sway;
    f32 rot;
    CupModel *model;
    CupModel *model2;

    if (obj->waitTime != 0) {
        obj->waitTime = obj->waitTime - 1;
    } else {
        HuVecCopyXYZ((u8 *) minigameStadiumResults_CupModelPtr + 0xC, obj->baseX, (sinf((obj->swayTime * 0.017453292519943295)) * 8.0f) + obj->baseY, obj->baseZ);
        sway = obj->swayTime + 5.0f;
        obj->swayTime = sway;
        if (sway >= 360.0f) {
            obj->swayTime = sway - 360.0f;
        }
    }
    model = minigameStadiumResults_CupModelPtr;
    model->obj->rotZ = -10.0f;
    model->rotX = sinf((obj->rotTime * 0.017453292519943295));
    model2 = minigameStadiumResults_CupModelPtr;
    model2->rotZ = cosf((obj->rotTime * 0.017453292519943295));
    rot = obj->rotTime + 2.0f;
    obj->rotTime = rot;
    if (rot >= 360.0f) {
        obj->rotTime = rot - 360.0f;
    }
}

void MBDiceNumberSprCreate(s32 arg0);
void MBDiceTurnOrderSet(void);
s32 MBDiceRollValueGet(s32 playerNo);
void MBPlayerButtonWait(void);
void MBTrailPieceStop(void);

// Process of the whole scene.
void minigameStadiumResults_ResultMain(void) {
    s32 wait[4];
    s32 order[4];
    s32 num[4];
    s32 rank[4];
    u8 state[4];
    u8 count[4];
    s32 i;
    s32 j;
    s32 k;

    HuPrcSleep(16);
    PlayMusic(16);
    HuPrcSleep(10);
    {
        s16 window;

        window = CreateTextWindow(30, 42, 13, 3);
        LoadStringIntoWindow(window, (void *) 0x508, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    for (j = 0; j < 4; j++) {
        num[j] = GwPlayer[j].coins;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0, k = 0; j < 4; j++) {
            if (i != j) {
                // Rank = number of players with more coins.
                k += num[i] < num[j];
            }
        }
        rank[i] = k;
    }
    for (i = 0; i < 4; i++) {
        num[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        num[rank[i]]++;
    }
    for (i = 0; i < 4; i++) {
        s16 window;

        // Only ranks that several players share need the dice.
        if (num[i] < 2) {
            continue;
        }
        window = CreateTextWindow(30, 42, 17, 4);
        for (j = 0, k = 0; j < 4; j++) {
            if (rank[j] == i) {
                HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[j].character], k++);
            }
        }
        if (k == 4) {
            LoadStringIntoWindow(window, (void *) 0x50C, -1, -1);
        } else if (k == 3) {
            HuWinInsertMesSet(window, "\xA4", 3);
            LoadStringIntoWindow(window, (void *) 0x50B, -1, -1);
        } else {
            char *none;

            HuWinInsertMesSet(window, none = "", 2);
            HuWinInsertMesSet(window, none, 3);
            LoadStringIntoWindow(window, (void *) 0x50A, -1, -1);
        }
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
        MBDiceInit();
        MBDiceValueClear();
        for (j = 0; j < 4; j++) {
            if (rank[j] == i) {
                MBDiceBlockCreate(j);
                MBDiceNumberSprCreate(j);
                state[j] = 1;
            } else {
                state[j] = 0;
            }
            count[j] = 0;
            wait[j] = (rand8() % 30) + 5;
        }
        MBDiceTurnOrderSet();
        HuPrcSleep(20);
        while (1) {
            for (j = 0; j < 4; j++) {
                wait[j]--;
                switch (state[j]) {
                    case 1:
                        if ((GwPlayer[j].flags & 1) ? wait[j] <= 0 : ContBtnTrg[GwPlayer[j].port] & 0x8000) {
                            state[j] = 2;
                            MBMotionSet(GwPlayer[j].player_obj, 2, 0);
                            MBMotionEndShiftSet(GwPlayer[j].player_obj, 3, 2);
                        }
                        break;
                    case 2:
                        count[j]++;
                        if (count[j] == 5) {
                            MBDiceBlockHit(j);
                            state[j] = 0;
                        }
                        break;
                }
            }
            for (j = 0; j < 4; j++) {
                if (state[j] != 0) {
                    break;
                }
            }
            if (j == 4) {
                break;
            }
            HuPrcVSleep();
        }
        HuPrcSleep(20);
        for (j = 0; j < 4; j++) {
            state[j] = MBDiceRollValueGet(j);
            order[j] = j;
        }
        for (k = 0; k < 4; k++) {
            for (j = k; j < 4; j++) {
                // Sorts the players by their dice.
                if (state[k] < state[j]) {
                    wait[0] = state[k];
                    state[k] = state[j];
                    state[j] = wait[0];
                    wait[0] = order[k];
                    order[k] = order[j];
                    order[j] = wait[0];
                }
            }
        }
        if (num[i] == 2 || num[i] == 4) {
            window = CreateTextWindow(30, 60, 15, 1);
            HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[order[0]].character], 0);
            rank[order[1]] = i + 1;
            if (num[i] == 4) {
                rank[order[2]] = i + 2;
                rank[order[3]] = i + 3;
            }
            LoadStringIntoWindow(window, (void *) 0x50D, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x432);
            WaitForTextConfirmation(window);
            HideTextWindow(window);
        } else {
            window = CreateTextWindow(30, 60, 16, 2);
            for (j = 0; j < 3; j++) {
                HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[order[j]].character], j);
                rank[order[j]] = i + j;
            }
            LoadStringIntoWindow(window, (void *) 0x50E, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x432);
            WaitForTextConfirmation(window);
            HideTextWindow(window);
        }
        MBDiceKillAll();
    }
    HuAudSeqFadeOut(130);
    HuPrcSleep(55);
    minigameStadiumResults_DrumSe = PlaySound(0x479);
    minigameStadiumResults_PointerSe = PlaySound(0x62);
    minigameStadiumResults_PointerObj = omAddObj(0x1000, 0, 0, -1, minigameStadiumResults_PointerMain);
    minigameStadiumResults_PointerObj->mdlcnt = 0;
    minigameStadiumResults_PointerObj->scale.x = 0.0f;
    minigameStadiumResults_PointerObj->trans.x = 0.0f;
    minigameStadiumResults_PointerObj->trans.y = GwPlayer[0].player_obj->coords.y + 200.0f;
    minigameStadiumResults_PointerObj->trans.z = GwPlayer[0].player_obj->coords.z - 100.0f;
    minigameStadiumResults_PointerObj->work[0] = 0;
    minigameStadiumResults_PointerObj->work[3] = 0;
    HuPrcSleep(60);
    {
        s16 window;

        window = CreateTextWindow(30, 30, 13, 2);
        LoadStringIntoWindow(window, (void *) 0x50F, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    for (j = 0; j < 4; j++) {
        if (rank[j] == 0) {
            break;
        }
    }
    minigameStadiumResults_PointerObj->work[0] = 1;
    minigameStadiumResults_PointerObj->work[1] = j;
    minigameStadiumResults_PointerObj->work[2] = 0;
    while (1) {
        if (minigameStadiumResults_PointerObj->work[2] != 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuAudFXStop(minigameStadiumResults_DrumSe);
    HuAudFXStop(minigameStadiumResults_PointerSe);
    PlaySound(0x64);
    HuPrcSleep(10);
    PlayMusic(63);
    for (i = 0; i < 4; i++) {
        if (i == j) {
            MBMotionSet(GwPlayer[i].player_obj, 0, 0);
            MBMotionEndShiftSet(GwPlayer[i].player_obj, 3, 2);
        } else {
            MBMotionSet(GwPlayer[i].player_obj, 1, 0);
        }
    }
    HuPrcSleep(145);
    PlayMusic(64);
    HuPrcSleep(15);
    {
        s16 window;

        window = CreateTextWindow(30, 60, 7, 1);
        HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[j].character], 0);
        LoadStringIntoWindow(window, (void *) 0x510, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    minigameStadiumResults_PointerObj->work[0] = 2;
    minigameStadiumResults_PointerObj->work[2] = 60;
    minigameStadiumResults_PointerObj->trans.x = 0.0f;
    minigameStadiumResults_PointerObj->trans.y = 10.0f;
    minigameStadiumResults_PointerObj->trans.z = 0.0f;
    HuPrcSleep(60);
    omDelObj(minigameStadiumResults_PointerObj);
    for (i = 0; i < 4; i++) {
        GwCommon.boardWork[rank[i]] = i;
        GwCommon.boardWork[i + 10] = 0;
    }
    {
        s16 window;

        window = CreateTextWindow(30, 42, 12, 2);
        HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[j].character], 0);
        LoadStringIntoWindow(window, (void *) 0x511, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        WaitForTextConfirmation(window);
        HideTextWindow(window);
    }
    MBModelDispOn(minigameStadiumResults_CupModelPtr);
    minigameStadiumResults_CupTrail = MBTrailCreate(minigameStadiumResults_CupModelPtr, 1);
    MBTweenMoveCreate(0, &minigameStadiumResults_CupPos, 120, minigameStadiumResults_CupModelPtr);
    minigameStadiumResults_CupObjPtr = omAddObj(0x1000, 0, 0, -1, minigameStadiumResults_CupMain);
    minigameStadiumResults_CupObjPtr->trans.x = minigameStadiumResults_CupPos.x;
    minigameStadiumResults_CupObjPtr->trans.y = minigameStadiumResults_CupPos.y;
    minigameStadiumResults_CupObjPtr->trans.z = minigameStadiumResults_CupPos.z;
    minigameStadiumResults_CupObjPtr->rot.y = 0.0f;
    minigameStadiumResults_CupObjPtr->rot.x = 0.0f;
    minigameStadiumResults_CupObjPtr->work[0] = 120;
    HuPrcSleep(90);
    MBTweenTurnCreate(GwCommon.boardWork[0], &minigameStadiumResults_CupPosTbl[0], 1, NULL);
    MBTweenMoveCreate(GwCommon.boardWork[0], &minigameStadiumResults_CupPosTbl[0], 30, NULL);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 5, 2);
    HuPrcSleep(30);
    MBTweenTurnCreate(GwCommon.boardWork[0], &Hu3DCameraCur->pos, 1, NULL);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 3, 2);
    HuPrcSleep(20);
    for (i = 0, j = 1; i < 4; i++) {
        if (i != GwCommon.boardWork[0]) {
            MBTweenTurnCreate(i, &minigameStadiumResults_CupPosTbl[j], 5, NULL);
            MBTweenMoveCreate(i, &minigameStadiumResults_CupPosTbl[j++], 20, NULL);
            MBMotionShiftSetQuick(GwPlayer[i].player_obj, 5, 2);
        }
    }
    HuPrcSleep(20);
    for (i = 0; i < 4; i++) {
        if (i != GwCommon.boardWork[0]) {
            MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
            MBTweenTurnCreate(i, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 10, NULL);
        }
    }
    MBTweenTurnCreate(0, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 10, minigameStadiumResults_NokoModel);
    MBTweenTurnCreate(GwCommon.boardWork[0], &Hu3DCameraCur->pos, 20, NULL);
    HuPrcSleep(30);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 6, 0);
    {
        s32 delays[6] = { 45, 25, 30, 45, 45, 30 };

        HuPrcSleep(delays[GwPlayer[GwCommon.boardWork[0]].character]);
    }
    CharFXPlay(0x458, GwPlayer[GwCommon.boardWork[0]].character);
    MBModelMotionWait(GwPlayer[GwCommon.boardWork[0]].player_obj);
    minigameStadiumResults_WinnerMesCreate();
    MBPlayerButtonWait();
    omSysExitReq = 1;
    HuPrcSleep(15);
    if (minigameStadiumResults_CupTrail != NULL) {
        MBTrailStop(minigameStadiumResults_CupTrail);
        MBTrailPieceStop();
        minigameStadiumResults_CupTrail = NULL;
    }
    while (1) {
        HuPrcVSleep();
    }
}

void minigameStadiumResults_ObjKill(void);
void minigameStadiumResults_BackKill();

// Goes on to the results scene, overlay 0x40.
void minigameStadiumResults_ExitMain(void) {
    if (WipeStatGet() == 0) {
        minigameStadiumResults_BackKill();
        minigameStadiumResults_ObjKill();
        minigameStadiumResults_WinnerMesKill();
        HuWinAllKill();
        omOvlGotoEx(0x40, 0, 0x1094);
    }
}

void minigameStadiumResults_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(0, 20);
        obj->func_ptr = minigameStadiumResults_ExitMain;
    }
}

// Sets up the systems of the board and loads the characters.
void minigameStadiumResults_ObjInit(void) {
    s32 i;

    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, (void *) minigameStadiumResults_PlayerMotTbl[GwPlayer[i].character]);
        HuCharFaceMotionLoad(*GwPlayer[i].player_obj->omObj1->model, GwPlayer[i].character, 0);
        GwPlayer[i].player_obj->coords.x = minigameStadiumResults_PlayerPosTbl[i].x;
        GwPlayer[i].player_obj->coords.y = minigameStadiumResults_PlayerPosTbl[i].y;
        GwPlayer[i].player_obj->coords.z = minigameStadiumResults_PlayerPosTbl[i].z;
        GwPlayer[i].flags |= 2;
        MBVecDirGet(&GwPlayer[i].player_obj->coords, &Hu3DCameraCur->pos, &GwPlayer[i].player_obj->rot);
    }
    minigameStadiumResults_NokoModel = MBModelCreate(0x83, NULL);
    minigameStadiumResults_NokoModel->coords.x = minigameStadiumResults_NokoPos.x;
    minigameStadiumResults_NokoModel->coords.y = minigameStadiumResults_NokoPos.y;
    minigameStadiumResults_NokoModel->coords.z = minigameStadiumResults_NokoPos.z;
    MBVecDirGet(&minigameStadiumResults_NokoModel->coords, &Hu3DCameraCur->pos, &minigameStadiumResults_NokoModel->rot);
    minigameStadiumResults_PointerModel = MBModelCreate(0x88, NULL);
    MBModelDispOff(minigameStadiumResults_PointerModel);
    HuVecCopyXYZ(&minigameStadiumResults_PointerModel->coords, minigameStadiumResults_CupStartPos.x, minigameStadiumResults_CupStartPos.y, minigameStadiumResults_CupStartPos.z);
    minigameStadiumResults_CupModelPtr = MBModelCreate(0x8B, NULL);
    MBModelDispOff(minigameStadiumResults_CupModelPtr);
    HuVecCopyXYZ(&minigameStadiumResults_CupModelPtr->coords, minigameStadiumResults_CupStartPos.x, minigameStadiumResults_CupStartPos.y, minigameStadiumResults_CupStartPos.z);
}

// Frees all models and objects.
void minigameStadiumResults_ObjKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    MBModelKill(minigameStadiumResults_NokoModel);
    MBModelKill(minigameStadiumResults_CupModelPtr);
    if (minigameStadiumResults_CupObjPtr != NULL) {
        omDelObj(minigameStadiumResults_CupObjPtr);
    }
    MBModelKill(minigameStadiumResults_PointerModel);
    if (minigameStadiumResults_CupTrail != NULL) {
        MBTrailStop(minigameStadiumResults_CupTrail);
        MBTrailPieceStop();
    }
    if (minigameStadiumResults_PointerObj != NULL) {
        omDelObj(minigameStadiumResults_PointerObj);
    }
    if (minigameStadiumResults_FlashModel != -1) {
        Hu3DModelKill((s16) minigameStadiumResults_FlashModel);
        minigameStadiumResults_FlashModel = -1;
    }
    if (minigameStadiumResults_FlashObj != 0) {
        omDelObj(minigameStadiumResults_FlashObj);
        minigameStadiumResults_FlashObj = 0;
    }
    MBMotionEndShiftClose();
}

void minigameStadiumResults_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(0x64);
}

void minigameStadiumResults_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
