// Start of a new game on Minigame Island. A raft with two riders comes to the beach: the player chooses their own
// character and that of the partner, and Koopa Troopa explains the island.

#include "common.h"
#include "2FD940.h"

Object *minigameIslandStart_NokoModel = NULL;
Object *minigameIslandStart_RaftModel = NULL;
Object *minigameIslandStart_CharModels[] = { NULL, NULL, NULL, NULL, NULL, NULL };
// Two black figures that stand for riders who are not chosen yet.
Object *minigameIslandStart_ShadeModels[] = { NULL, NULL };
// Always 0.
s32 minigameIslandStart_UnusedModel = 0;
Object *minigameIslandStart_WaveModel1 = NULL;
Object *minigameIslandStart_WaveModel2 = NULL;
omObjData *minigameIslandStart_WaveObj = NULL;
// mdlcnt and mtncnt hold the two riders: 0 to 5 = character, 6 and 7 = black figures.
omObjData *minigameIslandStart_RiderObj = NULL;
omObjData *minigameIslandStart_SwayObj = NULL;
// Character of the player, -1 = not chosen yet.
s32 minigameIslandStart_PlayerChar = -1;
s32 minigameIslandStart_PartnerChar = -1;
Vec3f minigameIslandStart_NokoPos = { -174.0f, 0.0f, 1247.0f };
Vec3f minigameIslandStart_RaftStartPos = { 1800.0f, 0.0f, -9000.0f };
// Stops of the raft on its way to the beach.
Vec3f minigameIslandStart_RaftPos1 = { 1200.0f, 0.0f, -4000.0f };
Vec3f minigameIslandStart_RaftPos2 = { 900.0f, 0.0f, -3800.0f };
Vec3f minigameIslandStart_RaftBeachPos = { 250.0f, 0.0f, 600.0f };
// The raft goes here when the player cancels the choice of the partner.
Vec3f minigameIslandStart_RaftBackPos = { 1800.0f, 0.0f, -3800.0f };
Vec3f minigameIslandStart_PlayerLandPos = { 10.0f, 0.0f, 1291.0f };
Vec3f minigameIslandStart_PartnerLandPos = { 146.0f, 0.0f, 1353.0f };
s32 minigameIslandStart_NokoMotTbl[] = { 2, 0xA0073, 0xA0074 };
s32 minigameIslandStart_MarioMotTbl[] = { 2, 0x10005, 0x10001 };
s32 minigameIslandStart_LuigiMotTbl[] = { 2, 0x20005, 0x20001 };
s32 minigameIslandStart_PeachMotTbl[] = { 2, 0x60005, 0x60001 };
s32 minigameIslandStart_YoshiMotTbl[] = { 2, 0x30005, 0x30001 };
s32 minigameIslandStart_WarioMotTbl[] = { 2, 0x40005, 0x40001 };
s32 minigameIslandStart_DonkeyMotTbl[] = { 2, 0x50005, 0x50001 };

s32 *minigameIslandStart_CharMotTbl[] = {
    minigameIslandStart_MarioMotTbl, minigameIslandStart_LuigiMotTbl, minigameIslandStart_PeachMotTbl,
    minigameIslandStart_YoshiMotTbl, minigameIslandStart_WarioMotTbl, minigameIslandStart_DonkeyMotTbl
};

// Screen positions of the six faces.
SelPos minigameIslandStart_CharPosTbl[] = {
    { 90, 74 },
    { 160, 74 },
    { 230, 74 },
    { 90, 144 },
    { 160, 144 },
    { 230, 144 }
};

// Screen positions of the cursor for "Yes" and "No".
AnswerPos minigameIslandStart_AnswerPosTbl[] = { { 66, 206 }, { 96, 206 } };
Process *minigameIslandStart_CameraProcess = NULL;

s32 HuGetPadInserted(s16 arg0);
void MBSprSetInit(void);
void minigameIslandStart_StartMain(void);
void minigameIslandStart_ExitWatch(omObjData *obj);
void minigameIslandStart_ModelInit(void);
void minigameIslandStart_BackInit(void);

extern GAMEMES minigameIslandStart_TitleGMes;
extern omObjData *minigameIslandStart_CursorObj;
void MBCharFilmKill();
void MBSprSlotKill(s32 index);
void MBSprSetCloseAll();
void minigameIslandStart_ModelKill(void);
void minigameIslandStart_BackKill();
extern f32 minigameIslandStart_CameraFov;
extern f32 minigameIslandStart_CameraNear;
extern f32 minigameIslandStart_CameraFar;
extern Vec minigameIslandStart_CameraEye;
extern Vec minigameIslandStart_CameraAt;
extern Vec minigameIslandStart_CameraUp;
void MBBackScaleProcKill(void);

Unk_800F92C0_MinigameIslandStart *MBCharFilmCreate(s16 arg0, s16 arg1);
void MBTweenStoppedKill(void);
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);
void MBSprSlotPosSet(s32 index, s32 x, s32 y);

// Gives the first connected controller to the player, the others to the computer players, and sets up the scene.
void minigameIslandStart_OvlEntry(void) {
    s32 playerNo;
    s32 padNo;
    s32 port;

    for (padNo = 0; padNo < 4; padNo++) {
        if (HuGetPadInserted(padNo) != 0) {
            break;
        }
    }
    if (padNo == 4) {
        padNo = 0;
    }
    GwPlayer->port = padNo;
    port = 0;
    playerNo = 1;
    do {
        if (padNo != port) {
            GwPlayer[playerNo].port = port;
            playerNo++;
        }
        port++;
    } while (port < 4);
    GwPlayer->flags = 0;
    omInitObjMan(0x32, 0xA);
    minigameIslandStart_BackInit();
    minigameIslandStart_ModelInit();
    HuWinInit();
    MBSprSetInit();
    omAddPrcObj(minigameIslandStart_StartMain, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, minigameIslandStart_ExitWatch);
    PlayMusic(0x11);
    SetFadeInTypeAndTime(2, 0x10);
}

// Only the controller of the first player can use the window.
void minigameIslandStart_WinPadSet(s16 win) {
    s16 padMask = 1 << GwPlayer[0].port;
    HuWinPadMaskSet(win, padMask);
}

// Moves the raft and its riders up and down with the waves.
void minigameIslandStart_SwayMain(omObjData *obj) {
    Object *models[8] = {
        minigameIslandStart_CharModels[0], minigameIslandStart_CharModels[1], minigameIslandStart_CharModels[2], minigameIslandStart_CharModels[3],
        minigameIslandStart_CharModels[4], minigameIslandStart_CharModels[5], minigameIslandStart_ShadeModels[0], minigameIslandStart_ShadeModels[1],
    };

    minigameIslandStart_RaftModel->height = sinf(obj->trans.x * 0.017453292519943295) * 10.0f;
    obj->trans.x += 5.0f;
    if (obj->trans.x >= 360.0f) {
        obj->trans.x -= 360.0f;
    }
    if (minigameIslandStart_RiderObj != NULL) {
        models[minigameIslandStart_RiderObj->mdlcnt]->height = minigameIslandStart_RaftModel->height;
        models[minigameIslandStart_RiderObj->mtncnt]->height = minigameIslandStart_RaftModel->height;
    }
}

// Turns the two water rings, one in each direction.
void minigameIslandStart_WaveMain(omObjData *obj) {
    minigameIslandStart_WaveModel1->rot.x = sinf(obj->trans.x * 0.017453292519943295);
    minigameIslandStart_WaveModel1->rot.z = cosf(obj->trans.x * 0.017453292519943295);
    minigameIslandStart_WaveModel2->rot.x = sinf(obj->trans.y * 0.017453292519943295);
    minigameIslandStart_WaveModel2->rot.z = cosf(obj->trans.y * 0.017453292519943295);
    obj->trans.x += 1.0f;
    obj->trans.y -= 1.0f;
    if (obj->trans.x >= 360.0f) {
        obj->trans.x -= 360.0f;
    }
    if (obj->trans.y <= -360.0f) {
        obj->trans.y += 360.0f;
    }
}

// Keeps the two riders on the raft, one at the front and one at the back.
void minigameIslandStart_RiderMain(omObjData *obj) {
    Object *riders[2];
    Object *models[8] = { minigameIslandStart_CharModels[0], minigameIslandStart_CharModels[1], minigameIslandStart_CharModels[2], minigameIslandStart_CharModels[3], minigameIslandStart_CharModels[4], minigameIslandStart_CharModels[5], minigameIslandStart_ShadeModels[0], minigameIslandStart_ShadeModels[1] };
    f32 angle;
    s32 i;

    riders[0] = models[obj->mdlcnt];
    riders[1] = models[obj->mtncnt];
    for (i = 0; i < 2; i++) {
        riders[i]->rot.x = minigameIslandStart_RaftModel->rot.x;
        riders[i]->rot.y = minigameIslandStart_RaftModel->rot.y;
        riders[i]->rot.z = minigameIslandStart_RaftModel->rot.z;
    }
    angle = MBVecAngleGet(&minigameIslandStart_RaftModel->rot);
    riders[0]->coords.x = minigameIslandStart_RaftModel->coords.x + sinf(angle * 0.017453292519943295) * 100.0f;
    riders[0]->coords.y = minigameIslandStart_RaftModel->coords.y;
    riders[0]->coords.z = minigameIslandStart_RaftModel->coords.z + cosf(angle * 0.017453292519943295) * 100.0f;
    riders[1]->coords.x = minigameIslandStart_RaftModel->coords.x + sinf((angle + 180.0f) * 0.017453292519943295) * 100.0f;
    riders[1]->coords.y = minigameIslandStart_RaftModel->coords.y;
    riders[1]->coords.z = minigameIslandStart_RaftModel->coords.z + cosf((angle + 180.0f) * 0.017453292519943295) * 100.0f;
}

// Lets the cursor swing to the left and right.
void minigameIslandStart_CursorMain(omObjData *obj) {
    f32 angle;

    angle = obj->trans.x + 20.0f;
    obj->trans.x = angle;
    if (angle > 360.0f) {
        obj->trans.x = 0.0f;
    }
    minigameIslandStart_CursorOfs.x += sindf(obj->trans.x) * 0.75f;
}

// Creates one of the faces. The character that the player has already taken is half transparent.
void minigameIslandStart_FaceCreate(s32 charNo) {
    if (charNo == minigameIslandStart_PlayerChar) {
        minigameIslandStart_FaceSprites[charNo] = MBCharFilmCreate(charNo, 0x80);
        HuSprAlphaSet(minigameIslandStart_FaceSprites[charNo]->unk_18->spriteGroup, 0, 0x40);
    } else {
        minigameIslandStart_FaceSprites[charNo] = MBCharFilmCreate(charNo, 0);
    }
    minigameIslandStart_FaceSprites[charNo]->unk_00 |= 2;
    minigameIslandStart_FaceSprites[charNo]->unk_08 = minigameIslandStart_CharPosTbl[charNo].x;
    minigameIslandStart_FaceSprites[charNo]->unk_0A = minigameIslandStart_CharPosTbl[charNo].y;
    minigameIslandStart_FaceSprites[charNo]->unk_06 = 0x10;
}

// Opens the window for the choice of a character, first for the player and then for the partner.
void minigameIslandStart_SelWinCreate(void) {
    s32 i;

    minigameIslandStart_BackWin = CreateTextWindow(0x2E, 0x14, 0x14, 0xB);
    HuWinBGTPLvlSet(minigameIslandStart_BackWin, 0xFF);
    minigameIslandStart_MesWin = CreateTextWindow(0x3C, 0xB8, 0x11, 2);
    if (minigameIslandStart_PlayerChar == -1) {
        LoadStringIntoWindow(minigameIslandStart_MesWin, (void *) 0x4BD, -1, -1);
    } else {
        LoadStringIntoWindow(minigameIslandStart_MesWin, (void *) 0x4C1, -1, -1);
    }
    HuWinMesSpeedSet(minigameIslandStart_MesWin, 0);
    if (minigameIslandStart_PlayerChar == -1) {
        GMesFontMesCreate(&minigameIslandStart_TitleGMes, "PLAYER  SELECT", 0, -1, -1);
    } else {
        GMesFontMesCreate(&minigameIslandStart_TitleGMes, "COM  SELECT", 0, -1, -1);
    }
    SprPosSet(minigameIslandStart_TitleGMes.strGId[0], 0, 0xA0, 0x1E);
    for (i = 0; i < 6; i++) {
        minigameIslandStart_FaceCreate(i);
    }
    minigameIslandStart_CursorChar = 0;
    if (minigameIslandStart_PlayerChar == 0) {
        minigameIslandStart_CursorChar = 1;
    }
    minigameIslandStart_CursorSprite = MBSprSlotCreate(0x85, 2, minigameIslandStart_CharPosTbl[minigameIslandStart_CursorChar].x - 0x22, minigameIslandStart_CharPosTbl[minigameIslandStart_CursorChar].y + 2);
    minigameIslandStart_CursorObj = omAddObj(0x1000, 0, 0, -1, minigameIslandStart_CursorMain);
    minigameIslandStart_CursorObj->trans.x = 0.0f;
}

void minigameIslandStart_SelWinKill(void) {
    s32 i;

    HuWinKill(minigameIslandStart_BackWinNo);
    HuWinKill(minigameIslandStart_MesWinNo);
    GMesKillAllSpr(&minigameIslandStart_TitleGMes);
    for (i = 0; i < 6; i++) {
        MBCharFilmKill(minigameIslandStart_FaceSprites[i]);
    }
    MBSprSlotKill(minigameIslandStart_CursorSprite);
    omDelObj(minigameIslandStart_CursorObj);
}

// The gotos: "retry" asks again; "keep" and "undo" are shared by the A and B buttons.
// Choice of a character. Returns 0 when it was cancelled.
s32 minigameIslandStart_SelMain(void) {
    s32 cancel;
    s32 answer;
    s32 lastChar;
    f32 x;
    f32 y;

    minigameIslandStart_CursorOfs.x = 0.0f;
    minigameIslandStart_CursorOfs.y = 0.0f;
    minigameIslandStart_CursorPos.x = minigameIslandStart_CharPosTbl[minigameIslandStart_CursorChar].x - 34;
    minigameIslandStart_CursorPos.y = minigameIslandStart_CharPosTbl[minigameIslandStart_CursorChar].y + 2;
retry:
    minigameIslandStart_CursorTarget.x = minigameIslandStart_CharPosTbl[minigameIslandStart_CursorChar].x - 34;
    minigameIslandStart_CursorTarget.y = minigameIslandStart_CharPosTbl[minigameIslandStart_CursorChar].y + 2;
    minigameIslandStart_CursorStep.x = (minigameIslandStart_CursorTarget.x - minigameIslandStart_CursorPos.x) / 5;
    minigameIslandStart_CursorStep.y = (minigameIslandStart_CursorTarget.y - minigameIslandStart_CursorPos.y) / 5;
    while (1) {
        if (minigameIslandStart_CursorPos.x != minigameIslandStart_CursorTarget.x || minigameIslandStart_CursorPos.y != minigameIslandStart_CursorTarget.y) {
            minigameIslandStart_CursorPos.x += minigameIslandStart_CursorStep.x;
            minigameIslandStart_CursorPos.y += minigameIslandStart_CursorStep.y;
        } else {
            // A button.
            if (ContBtnRep[GwPlayer[0].port] & 0x8000) {
                PlaySound(0xF6);
                cancel = 0;
                answer = 0;
                minigameIslandStart_CursorTarget.x = minigameIslandStart_AnswerPosTbl[answer].x;
                minigameIslandStart_CursorTarget.y = minigameIslandStart_AnswerPosTbl[answer].y;
                minigameIslandStart_CursorStep.x = (minigameIslandStart_CursorTarget.x - minigameIslandStart_CursorPos.x) / 5;
                minigameIslandStart_CursorStep.y = (minigameIslandStart_CursorTarget.y - minigameIslandStart_CursorPos.y) / 5;
                break;
            }
            // B button.
            if (ContBtnRep[GwPlayer[0].port] & 0x4000) {
                PlaySound(0xF8);
                cancel = 1;
                answer = 0;
                minigameIslandStart_CursorTarget.x = minigameIslandStart_AnswerPosTbl[answer].x;
                minigameIslandStart_CursorTarget.y = minigameIslandStart_AnswerPosTbl[answer].y;
                minigameIslandStart_CursorStep.x = (minigameIslandStart_CursorTarget.x - minigameIslandStart_CursorPos.x) / 5;
                minigameIslandStart_CursorStep.y = (minigameIslandStart_CursorTarget.y - minigameIslandStart_CursorPos.y) / 5;
                break;
            }
            lastChar = minigameIslandStart_CursorChar;
            if (ContBtnRep[GwPlayer[0].port] & 0x800) {
            moveUp:
                minigameIslandStart_CursorChar -= 3;
                if (minigameIslandStart_CursorChar < 0) {
                    minigameIslandStart_CursorChar += 6;
                }
                // The character of the player cannot be chosen again.
                if (minigameIslandStart_CursorChar == minigameIslandStart_PlayerChar) {
                    goto moveUp;
                }
            } else if (ContBtnRep[GwPlayer[0].port] & 0x400) {
            moveDown:
                minigameIslandStart_CursorChar += 3;
                if (minigameIslandStart_CursorChar >= 6) {
                    minigameIslandStart_CursorChar -= 6;
                }
                if (minigameIslandStart_CursorChar == minigameIslandStart_PlayerChar) {
                    goto moveDown;
                }
            }
            if (ContBtnRep[GwPlayer[0].port] & 0x200) {
            moveLeft:
                minigameIslandStart_CursorChar--;
                if (minigameIslandStart_CursorChar == 2) {
                    minigameIslandStart_CursorChar += 3;
                }
                if (minigameIslandStart_CursorChar < 0) {
                    minigameIslandStart_CursorChar += 3;
                }
                if (minigameIslandStart_CursorChar == minigameIslandStart_PlayerChar) {
                    goto moveLeft;
                }
            } else if (ContBtnRep[GwPlayer[0].port] & 0x100) {
            moveRight:
                minigameIslandStart_CursorChar++;
                if (minigameIslandStart_CursorChar == 3) {
                    minigameIslandStart_CursorChar -= 3;
                }
                if (minigameIslandStart_CursorChar >= 6) {
                    minigameIslandStart_CursorChar -= 3;
                }
                if (minigameIslandStart_CursorChar == minigameIslandStart_PlayerChar) {
                    goto moveRight;
                }
            }
            if (lastChar != minigameIslandStart_CursorChar) {
                minigameIslandStart_CursorTarget.x = minigameIslandStart_CharPosTbl[minigameIslandStart_CursorChar].x - 34;
                minigameIslandStart_CursorTarget.y = minigameIslandStart_CharPosTbl[minigameIslandStart_CursorChar].y + 2;
                minigameIslandStart_CursorStep.x = (minigameIslandStart_CursorTarget.x - minigameIslandStart_CursorPos.x) / 5;
                minigameIslandStart_CursorStep.y = (minigameIslandStart_CursorTarget.y - minigameIslandStart_CursorPos.y) / 5;
                PlaySound(0xF5);
            }
        }
        x = minigameIslandStart_CursorPos.x + minigameIslandStart_CursorOfs.x;
        y = minigameIslandStart_CursorPos.y + minigameIslandStart_CursorOfs.y;
        MBSprSlotPosSet(minigameIslandStart_CursorSprite, x, y);
        HuPrcVSleep();
    }
    if (cancel != 0) {
        if (minigameIslandStart_PlayerChar == -1) {
            HuWinMesClear(minigameIslandStart_MesWin);
            LoadStringIntoWindow(minigameIslandStart_MesWin, (void *) 0x4CB, -1, -1);
            HuWinMesSpeedSet(minigameIslandStart_MesWin, 0);
            while (1) {
                if (minigameIslandStart_CursorPos.x != minigameIslandStart_CursorTarget.x || minigameIslandStart_CursorPos.y != minigameIslandStart_CursorTarget.y) {
                    minigameIslandStart_CursorPos.x += minigameIslandStart_CursorStep.x;
                    minigameIslandStart_CursorPos.y += minigameIslandStart_CursorStep.y;
                } else {
                    if (ContBtnRep[GwPlayer[0].port] & 0x8000) {
                        PlaySound(0xF6);
                        if (answer == 0) {
                            break;
                        }
                        goto keep;
                    }
                    if (ContBtnRep[GwPlayer[0].port] & 0x4000) {
                        PlaySound(0xF8);
                    keep:
                        HuWinMesClear(minigameIslandStart_MesWin);
                        if (minigameIslandStart_PlayerChar == -1) {
                            LoadStringIntoWindow(minigameIslandStart_MesWin, (void *) 0x4BD, -1, -1);
                            goto retry;
                        }
                        LoadStringIntoWindow(minigameIslandStart_MesWin, (void *) 0x4C1, -1, -1);
                        goto retry;
                    }
                    if (ContBtnRep[GwPlayer[0].port] & 0x300) {
                        answer = (answer + 1) & 1;
                        minigameIslandStart_CursorTarget.x = minigameIslandStart_AnswerPosTbl[answer].x;
                        minigameIslandStart_CursorTarget.y = minigameIslandStart_AnswerPosTbl[answer].y;
                        minigameIslandStart_CursorStep.x = (minigameIslandStart_CursorTarget.x - minigameIslandStart_CursorPos.x) / 5;
                        minigameIslandStart_CursorStep.y = (minigameIslandStart_CursorTarget.y - minigameIslandStart_CursorPos.y) / 5;
                        PlaySound(0xF5);
                    }
                }
                x = minigameIslandStart_CursorPos.x + minigameIslandStart_CursorOfs.x;
                y = minigameIslandStart_CursorPos.y + minigameIslandStart_CursorOfs.y;
                MBSprSlotPosSet(minigameIslandStart_CursorSprite, x, y);
                HuPrcVSleep();
            }
        }
        return 0;
    } else {
        minigameIslandStart_FaceSprites[minigameIslandStart_CursorChar]->unk_00 &= ~2;
        minigameIslandStart_FaceSprites[minigameIslandStart_CursorChar]->unk_00 &= ~4;
        HuWinMesClear(minigameIslandStart_MesWin);
        LoadStringIntoWindow(minigameIslandStart_MesWin, (void *) 0x4BE, -1, -1);
        HuWinMesSpeedSet(minigameIslandStart_MesWin, 0);
        while (1) {
            if (minigameIslandStart_CursorPos.x != minigameIslandStart_CursorTarget.x || minigameIslandStart_CursorPos.y != minigameIslandStart_CursorTarget.y) {
                minigameIslandStart_CursorPos.x += minigameIslandStart_CursorStep.x;
                minigameIslandStart_CursorPos.y += minigameIslandStart_CursorStep.y;
            } else {
                if (ContBtnRep[GwPlayer[0].port] & 0x8000) {
                    PlaySound(0xF6);
                    if (answer == 0) {
                        if (minigameIslandStart_PlayerChar == -1) {
                            MBPlayerVibrateSet(0, 2);
                        }
                        break;
                    }
                    goto undo;
                }
                if (ContBtnRep[GwPlayer[0].port] & 0x4000) {
                    PlaySound(0xF8);
                undo:
                    minigameIslandStart_FaceSprites[minigameIslandStart_CursorChar]->unk_00 |= 4;
                    HuWinMesClear(minigameIslandStart_MesWin);
                    if (minigameIslandStart_PlayerChar == -1) {
                        LoadStringIntoWindow(minigameIslandStart_MesWin, (void *) 0x4BD, -1, -1);
                        goto retry;
                    }
                    LoadStringIntoWindow(minigameIslandStart_MesWin, (void *) 0x4C1, -1, -1);
                    goto retry;
                }
                if (ContBtnRep[GwPlayer[0].port] & 0x300) {
                    PlaySound(0xF5);
                    answer = (answer + 1) & 1;
                    minigameIslandStart_CursorTarget.x = minigameIslandStart_AnswerPosTbl[answer].x;
                    minigameIslandStart_CursorTarget.y = minigameIslandStart_AnswerPosTbl[answer].y;
                    minigameIslandStart_CursorStep.x = (minigameIslandStart_CursorTarget.x - minigameIslandStart_CursorPos.x) / 5;
                    minigameIslandStart_CursorStep.y = (minigameIslandStart_CursorTarget.y - minigameIslandStart_CursorPos.y) / 5;
                }
            }
            x = minigameIslandStart_CursorPos.x + minigameIslandStart_CursorOfs.x;
            y = minigameIslandStart_CursorPos.y + minigameIslandStart_CursorOfs.y;
            MBSprSlotPosSet(minigameIslandStart_CursorSprite, x, y);
            HuPrcVSleep();
        }
    }
    return 1;
}

void sMBWinInputExec(s32 winId, s32 playerNo);
void island_OvlEnd(void);
void MBSprSlotTPLvlSet(s32 index, u8 alpha);
void MBSprSlotAttrSet(s32 index, s32 attr);
void MBSprSlotColorSet(s32 index, u8 r, u8 g, u8 b);
void islandStatus_LifeCreate(void);
void islandStatus_LifeKill(void);
void islandStatus_CoinCreate(void);
void islandStatus_CoinKill(void);

// The gotos: "restart" shows the choice again, "end" skips to the end of the scene.
// Process of the whole scene.
void minigameIslandStart_StartMain(void) {
    s32 sprites[4];
    s32 chosen;
    s32 i;

    HuPrcSleep(51);
restart:
    MBVecDirGet(&minigameIslandStart_RaftModel->coords, &minigameIslandStart_RaftPos1, &minigameIslandStart_RaftModel->rot);
    MBTweenMoveCreate(0, &minigameIslandStart_RaftPos1, 70, minigameIslandStart_RaftModel);
    MBModelDispOn(minigameIslandStart_ShadeModels[0]);
    MBModelDispOn(minigameIslandStart_ShadeModels[1]);
    minigameIslandStart_RiderObj->mdlcnt = 6;
    minigameIslandStart_RiderObj->mtncnt = 7;
    HuPrcSleep(40);
    MBTweenTurnCreate(0, &minigameIslandStart_RaftModel->coords, 30, minigameIslandStart_NokoModel);
    MBMotionShiftSetQuick(minigameIslandStart_NokoModel, 0, 2);
    HuPrcSleep(30);
    MBMotionShiftSetQuick(minigameIslandStart_NokoModel, -1, 2);
    {
        s16 window;

        window = CreateTextWindow(80, 60, 13, 2);
        LoadStringIntoWindow(window, (void *) 0x4BC, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        sMBWinInputExec(window, 0);
        HideTextWindow(window);
    }
    minigameIslandStart_SelWinCreate();
    chosen = minigameIslandStart_SelMain();
    minigameIslandStart_SelWinKill();
    if (chosen == 0) {
        MBTweenTurnCreate(0, &minigameIslandStart_RaftStartPos, 50, minigameIslandStart_RaftModel);
        HuPrcSleep(50);
        MBTweenMoveCreate(0, &minigameIslandStart_RaftStartPos, 70, minigameIslandStart_RaftModel);
        {
            s16 window;

            window = CreateTextWindow(80, 60, 11, 1);
            LoadStringIntoWindow(window, (void *) 0x4CC, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x437);
            sMBWinInputExec(window, 0);
            HideTextWindow(window);
        }
        island_OvlEnd();
        goto end;
    }
    minigameIslandStart_PlayerChar = minigameIslandStart_CursorChar;
    GwPlayer[0].character = GwQuest.charNo = minigameIslandStart_PlayerChar;
    MBModelDispOff(minigameIslandStart_ShadeModels[0]);
    MBModelDispOn(minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]);
    minigameIslandStart_RiderObj->mdlcnt = minigameIslandStart_PlayerChar;
    HuVecCopyXYZ(&minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]->coords, minigameIslandStart_ShadeModels[0]->coords.x, minigameIslandStart_ShadeModels[0]->coords.y, minigameIslandStart_ShadeModels[0]->coords.z);
    minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]->rot.x = minigameIslandStart_ShadeModels[0]->rot.x;
    minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]->rot.z = minigameIslandStart_ShadeModels[0]->rot.z;
    {
        s16 window;

        window = CreateTextWindow(80, 60, 15, 2);
        HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[minigameIslandStart_PlayerChar], 0);
        LoadStringIntoWindow(window, (void *) 0x4BF, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x437);
        sMBWinInputExec(window, 0);
        HideTextWindow(window);
    }
    MBTweenTurnCreate(0, &minigameIslandStart_RaftPos2, 15, minigameIslandStart_RaftModel);
    MBTweenMoveCreate(0, &minigameIslandStart_RaftPos2, 30, minigameIslandStart_RaftModel);
    for (i = 0; i < 30; i++) {
        MBVecDirGet(&minigameIslandStart_NokoModel->coords, &minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]->coords, &minigameIslandStart_NokoModel->rot);
        HuPrcVSleep();
    }
    {
        s16 window;

        window = CreateTextWindow(80, 60, 12, 3);
        HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[minigameIslandStart_PlayerChar], 0);
        LoadStringIntoWindow(window, (void *) 0x4C0, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x437);
        sMBWinInputExec(window, 0);
        HideTextWindow(window);
    }
    minigameIslandStart_SelWinCreate();
    chosen = minigameIslandStart_SelMain();
    minigameIslandStart_SelWinKill();
    if (chosen == 0) {
        MBTweenTurnCreate(0, &minigameIslandStart_RaftBackPos, 30, minigameIslandStart_RaftModel);
        HuPrcSleep(30);
        MBTweenMoveCreate(0, &minigameIslandStart_RaftBackPos, 20, minigameIslandStart_RaftModel);
        {
            s16 window;

            window = CreateTextWindow(80, 60, 8, 1);
            LoadStringIntoWindow(window, (void *) 0x4CD, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x437);
            sMBWinInputExec(window, 0);
            HideTextWindow(window);
        }
        MBModelDispOff(minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]);
        MBModelDispOn(minigameIslandStart_ShadeModels[0]);
        minigameIslandStart_RiderObj->mdlcnt = 6;
        minigameIslandStart_PlayerChar = -1;
        HuVecCopyXYZ(&minigameIslandStart_RaftModel->coords, minigameIslandStart_RaftStartPos.x, minigameIslandStart_RaftStartPos.y, minigameIslandStart_RaftStartPos.z);
        goto restart;
    }
    minigameIslandStart_PartnerChar = minigameIslandStart_CursorChar;
    GwPlayer[1].character = GwQuest.charNoTeam = minigameIslandStart_PartnerChar;
    MBModelDispOff(minigameIslandStart_ShadeModels[1]);
    MBModelDispOn(minigameIslandStart_CharModels[minigameIslandStart_PartnerChar]);
    minigameIslandStart_RiderObj->mtncnt = minigameIslandStart_PartnerChar;
    HuVecCopyXYZ(&minigameIslandStart_CharModels[minigameIslandStart_PartnerChar]->coords, minigameIslandStart_ShadeModels[1]->coords.x, minigameIslandStart_ShadeModels[1]->coords.y, minigameIslandStart_ShadeModels[1]->coords.z);
    minigameIslandStart_CharModels[minigameIslandStart_PartnerChar]->rot.x = minigameIslandStart_ShadeModels[1]->rot.x;
    minigameIslandStart_CharModels[minigameIslandStart_PartnerChar]->rot.z = minigameIslandStart_ShadeModels[1]->rot.z;
    {
        s16 window;

        window = CreateTextWindow(80, 60, 11, 2);
        HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[minigameIslandStart_PlayerChar], 0);
        HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[minigameIslandStart_PartnerChar], 1);
        LoadStringIntoWindow(window, (void *) 0x4C2, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        sMBWinInputExec(window, 0);
        HideTextWindow(window);
    }
    MBTweenTurnCreate(0, &minigameIslandStart_RaftBeachPos, 20, minigameIslandStart_RaftModel);
    MBTweenMoveCreate(0, &minigameIslandStart_RaftBeachPos, 60, minigameIslandStart_RaftModel);
    for (i = 0; i < 60; i++) {
        MBVecDirGet(&minigameIslandStart_NokoModel->coords, &minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]->coords, &minigameIslandStart_NokoModel->rot);
        HuPrcVSleep();
    }
    omDelObj(minigameIslandStart_RiderObj);
    minigameIslandStart_RiderObj = NULL;
    CharFXPlayPlayer(0x451, 0);
    CharFXPlayPlayer(0x451, 1);
    minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]->flags &= ~1;
    minigameIslandStart_CharModels[minigameIslandStart_PartnerChar]->flags &= ~1;
    MBModelVelYZSet(minigameIslandStart_CharModels[minigameIslandStart_PlayerChar], 40.0f, -3.0f);
    MBModelVelYZSet(minigameIslandStart_CharModels[minigameIslandStart_PartnerChar], 40.0f, -3.0f);
    MBTweenMoveCreate(0, &minigameIslandStart_PlayerLandPos, 24, minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]);
    MBTweenMoveCreate(0, &minigameIslandStart_PartnerLandPos, 24, minigameIslandStart_CharModels[minigameIslandStart_PartnerChar]);
    MBMotionShiftSetQuick(minigameIslandStart_CharModels[minigameIslandStart_PlayerChar], 0, 0);
    MBMotionShiftSetQuick(minigameIslandStart_CharModels[minigameIslandStart_PartnerChar], 0, 0);
    for (i = 0; i < 24; i++) {
        MBVecDirGet(&minigameIslandStart_NokoModel->coords, &minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]->coords, &minigameIslandStart_NokoModel->rot);
        HuPrcVSleep();
    }
    MBPlayerVibrateSet(0, 1);
    MBMotionShiftSetQuick(minigameIslandStart_CharModels[minigameIslandStart_PlayerChar], 1, 2);
    MBMotionShiftSetQuick(minigameIslandStart_CharModels[minigameIslandStart_PartnerChar], 1, 2);
    MBTweenTurnCreate(0, &minigameIslandStart_NokoModel->coords, 20, minigameIslandStart_CharModels[minigameIslandStart_PlayerChar]);
    MBTweenTurnCreate(0, &minigameIslandStart_NokoModel->coords, 20, minigameIslandStart_CharModels[minigameIslandStart_PartnerChar]);
    HuPrcSleep(20);
    MBMotionShiftSetQuick(minigameIslandStart_CharModels[minigameIslandStart_PlayerChar], -1, 2);
    MBMotionShiftSetQuick(minigameIslandStart_CharModels[minigameIslandStart_PartnerChar], -1, 2);
    {
        s16 window;

        window = CreateTextWindow(80, 60, 10, 3);
        LoadStringIntoWindow(window, (void *) 0x4C3, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x437);
        sMBWinInputExec(window, 0);
        HuWinMesClear(window);
        LoadStringIntoWindow(window, (void *) 0x4C4, -1, -1);
        HuWinMesSpeedSet(window, 0);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        minigameIslandStart_WinPadSet(window);
        chosen = HuWinChoiceWait(window, 0, 1);
        HideTextWindow(window);
    }
    if (chosen == 0) {
        {
            s16 window;

            window = CreateTextWindow(80, 60, 13, 4);
            LoadStringIntoWindow(window, (void *) 0x4C5, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x437);
            sMBWinInputExec(window, 0);
            HideTextWindow(window);
        }
        sprites[0] = MBSprSlotCreate(0xA00FC, 32, 100, 80);
        sprites[2] = MBSprSlotCreate(0xA00FD, 32, 100, 80);
        MBSprSlotTPLvlSet(sprites[2], 255);
        MBSprSlotAttrSet(sprites[2], 0x1000);
        MBSprSlotColorSet(sprites[2], 255, 211, 79);
        sprites[1] = MBSprSlotCreate(0xA00F9, 16, 100, 75);
        {
            s16 window;

            window = CreateTextWindow(80, 160, 14, 3);
            LoadStringIntoWindow(window, (void *) 0x4C6, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x437);
            sMBWinInputExec(window, 0);
            MBSprSlotKill(sprites[0]);
            MBSprSlotKill(sprites[1]);
            MBSprSlotKill(sprites[2]);
            HideTextWindow(window);
        }
        islandStatus_LifeCreate();
        {
            s16 window;

            window = CreateTextWindow(80, 160, 15, 3);
            LoadStringIntoWindow(window, (void *) 0x4C7, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x437);
            sMBWinInputExec(window, 0);
            islandStatus_LifeKill();
            HideTextWindow(window);
        }
        islandStatus_CoinCreate();
        {
            s16 window;

            window = CreateTextWindow(70, 160, 17, 4);
            LoadStringIntoWindow(window, (void *) 0x4C8, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x437);
            sMBWinInputExec(window, 0);
            islandStatus_CoinKill();
            HideTextWindow(window);
        }
        sprites[0] = MBSprSlotCreate(0xA00FC, 32, 100, 80);
        sprites[2] = MBSprSlotCreate(0xA00FD, 32, 100, 80);
        MBSprSlotTPLvlSet(sprites[2], 255);
        MBSprSlotAttrSet(sprites[2], 0x1000);
        MBSprSlotColorSet(sprites[2], 255, 211, 79);
        sprites[1] = MBSprSlotCreate(0xA00FB, 16, 100, 75);
        {
            s16 window;

            window = CreateTextWindow(80, 160, 18, 3);
            LoadStringIntoWindow(window, (void *) 0x4C9, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x437);
            sMBWinInputExec(window, 0);
            MBSprSlotKill(sprites[0]);
            MBSprSlotKill(sprites[1]);
            MBSprSlotKill(sprites[2]);
            HideTextWindow(window);
        }
    }
    {
        s16 window;

        window = CreateTextWindow(80, 60, 13, 3);
        LoadStringIntoWindow(window, (void *) 0x4CA, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x432);
        sMBWinInputExec(window, 0);
        HideTextWindow(window);
    }
end:
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Leaves the overlay when the fade is done.
void minigameIslandStart_ExitMain(void) {
    if (WipeStatGet() == 0) {
        minigameIslandStart_BackKill();
        minigameIslandStart_ModelKill();
        HuWinAllKill();
        MBSprSetCloseAll();
        omOvlReturnEx(1);
    }
}

// Waits for the end of the scene, then fades out.
void minigameIslandStart_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(2, 16);
        HuAudSeqFadeOut(32);
        obj->func_ptr = minigameIslandStart_ExitMain;
    }
}

void MBSprSlotInit(void);
void MBTweenInit(void);

// Creates the characters, the raft and the water.
void minigameIslandStart_ModelInit(void) {
    s32 i;

    MBModelInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
    MBTweenInit();
    // Models that are loaded now come out black.
    Hu3DMatColScale = 0.0f;
    Hu3DAmbColScale = 0.0f;
    for (i = 0; i < 2; i++) {
        GwPlayer[0].character = 0;
        minigameIslandStart_ShadeModels[i] = MBModelCreate(0, NULL);
        MBModelDispOff(minigameIslandStart_ShadeModels[i]);
        MBModelTempAllocFree(minigameIslandStart_ShadeModels[i]);
    }
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
    for (i = 0; i < 6; i++) {
        GwPlayer[0].character = i;
        minigameIslandStart_CharModels[i] = MBModelCreate(MBPlayerModelNoGet(0), minigameIslandStart_CharMotTbl[i]);
        MBModelDispOff(minigameIslandStart_CharModels[i]);
        minigameIslandStart_CharModels[i]->flags |= 1;
        HuCharFaceMotionLoad(*minigameIslandStart_CharModels[i]->omObj1->model, i, 0x80);
    }
    HuPrcSleep(5);
    minigameIslandStart_NokoModel = MBModelCreate(0x83, minigameIslandStart_NokoMotTbl);
    HuVecCopyXYZ(&minigameIslandStart_NokoModel->coords, minigameIslandStart_NokoPos.x, minigameIslandStart_NokoPos.y, minigameIslandStart_NokoPos.z);
    minigameIslandStart_RaftModel = MBModelCreate(0x84, NULL);
    HuVecCopyXYZ(&minigameIslandStart_RaftModel->coords, minigameIslandStart_RaftStartPos.x, minigameIslandStart_RaftStartPos.y, minigameIslandStart_RaftStartPos.z);
    minigameIslandStart_RaftModel->flags |= 1;
    minigameIslandStart_WaveModel1 = MBModelCreate(0x71, NULL);
    HuVecCopyXYZ(&minigameIslandStart_WaveModel1->coords, 0.0f, -20.0f, -4000.0f);
    HuVecCopyXYZ(&minigameIslandStart_WaveModel1->xScale, 10.0f, 0.5f, 10.0f);
    minigameIslandStart_WaveModel2 = MBModelCreate(0x71, NULL);
    HuVecCopyXYZ(&minigameIslandStart_WaveModel2->coords, 250.0f, -20.0f, 600.0f);
    HuVecCopyXYZ(&minigameIslandStart_WaveModel2->xScale, 1.0f, 0.5f, 1.0f);
    Hu3DModelAttrChange(*minigameIslandStart_WaveModel1->omObj1->model, 0x80000, 0x80000);
    Hu3DModelRemakeStatic(*minigameIslandStart_WaveModel1->omObj1->model);
    Hu3DModelAttrChange(*minigameIslandStart_WaveModel2->omObj1->model, 0x80000, 0x80000);
    Hu3DModelRemakeStatic(*minigameIslandStart_WaveModel2->omObj1->model);
    minigameIslandStart_WaveObj = omAddObj(0x1000, 0, 0, -1, minigameIslandStart_WaveMain);
    minigameIslandStart_WaveObj->trans.x = 0.0f;
    minigameIslandStart_WaveObj->trans.y = 0.0f;
    minigameIslandStart_RiderObj = omAddObj(-0x8000, 0, 0, -1, minigameIslandStart_RiderMain);
    minigameIslandStart_RiderObj->mdlcnt = 6;
    minigameIslandStart_RiderObj->mtncnt = 7;
    minigameIslandStart_SwayObj = omAddObj(0x1000, 0, 0, -1, minigameIslandStart_SwayMain);
    minigameIslandStart_SwayObj->trans.x = 0.0f;
}

// Frees all models of the scene.
void minigameIslandStart_ModelKill(void) {
    s32 i;

    if (minigameIslandStart_NokoModel != NULL) {
        MBModelKill(minigameIslandStart_NokoModel);
    }
    if (minigameIslandStart_RaftModel != NULL) {
        MBModelKill(minigameIslandStart_RaftModel);
    }
    if (minigameIslandStart_UnusedModel != 0) {
        MBModelKill((void *) minigameIslandStart_UnusedModel);
    }
    if (minigameIslandStart_WaveModel1 != NULL) {
        MBModelKill(minigameIslandStart_WaveModel1);
    }
    if (minigameIslandStart_WaveModel2 != NULL) {
        MBModelKill(minigameIslandStart_WaveModel2);
    }
    if (minigameIslandStart_WaveObj != NULL) {
        omDelObj(minigameIslandStart_WaveObj);
    }
    if (minigameIslandStart_RiderObj != NULL) {
        omDelObj(minigameIslandStart_RiderObj);
    }
    if (minigameIslandStart_SwayObj != NULL) {
        omDelObj(minigameIslandStart_SwayObj);
    }
    for (i = 0; i < 6; i++) {
        if (minigameIslandStart_CharModels[i] != NULL) {
            MBModelKill(minigameIslandStart_CharModels[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        if (minigameIslandStart_ShadeModels[i] != NULL) {
            MBModelKill(minigameIslandStart_ShadeModels[i]);
        }
    }
    MBMotionEndShiftClose();
    MBSprSlotKillAll();
    MBTweenStoppedKill();
}

void minigameIslandStart_CameraMain(void) {
    while (1) {
        Hu3DCamSetPerspective(0, minigameIslandStart_CameraFov, minigameIslandStart_CameraNear, minigameIslandStart_CameraFar);
        Hu3DCamSetPositionOrientation(0, &minigameIslandStart_CameraEye, &minigameIslandStart_CameraAt, &minigameIslandStart_CameraUp);
        Hu3DCamUpdateMtx(0);
        HuPrcVSleep();
    }
}

// Sets up the camera and loads the background.
void minigameIslandStart_BackInit(void) {
    Process *cameraProcess;

    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(0x54);
    MBBackScaleProcKill();
    minigameIslandStart_CameraEye.x = 0.0f;
    minigameIslandStart_CameraEye.y = 230.0f;
    minigameIslandStart_CameraEye.z = 2500.0f;
    minigameIslandStart_CameraAt.x = 0.0f;
    minigameIslandStart_CameraAt.y = 0.0f;
    minigameIslandStart_CameraAt.z = 0.0f;
    minigameIslandStart_CameraUp.x = 0.0f;
    minigameIslandStart_CameraUp.y = 1.0f;
    minigameIslandStart_CameraUp.z = 0.0f;
    minigameIslandStart_CameraFov = 20.0f;
    minigameIslandStart_CameraNear = 80.0f;
    minigameIslandStart_CameraFar = 10000.0f;
    cameraProcess = omAddPrcObj(minigameIslandStart_CameraMain, 0x1001, 0, 0);
    minigameIslandStart_CameraProcess = cameraProcess;
    omPrcSetStatBit(cameraProcess, 0x80);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 4000.0f);
    Hu3DCamSetPositionOrientation(0, &minigameIslandStart_CameraEye, &minigameIslandStart_CameraAt, &minigameIslandStart_CameraUp);
    Hu3DCamUpdateMtx(0);
}

void minigameIslandStart_BackKill(void) {
    MBBackKill();
    MBBackClose();
    if (minigameIslandStart_CameraProcess != NULL) {
        EndProcess(minigameIslandStart_CameraProcess);
        minigameIslandStart_CameraProcess = NULL;
    }
}
