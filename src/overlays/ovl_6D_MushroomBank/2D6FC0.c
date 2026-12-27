// Mushroom Bank. The player switches the bought items on and off here and hears how many coins and stars there are.
// After Bowser has stolen the stars the bank is destroyed and only a letter from him is left.

#include "common.h"
#include "2D6FC0.h"

typedef struct { u8 cursorNo; u8 cameraNo; char pad_02[2]; s32 mes; } BankMenu;

Vec3f mushroomBank_CameraPosTbl[] = {
    { 0.0f, 225.0f, 550.0f },
    { 0.0f, 320.0f, -50.0f },
    { 20.0f, 225.0f, 120.0f },
    { -20.0f, 225.0f, 120.0f },
    { 0.0f, 185.0f, 570.0f },
    { 200.0f, 315.0f, 585.0f },
    { -20.0f, 135.0f, 460.0f }
};

Vec3f mushroomBank_CameraRotTbl[] = {
    { 6.0f, 180.0f, 0.0f },
    { 9.0f, 0.0f, 0.0f },
    { 6.0f, 215.0f, 0.0f },
    { 6.0f, 145.0f, 0.0f },
    { 4.0f, 180.0f, 0.0f },
    { 19.0f, 193.0f, 0.0f },
    { 0.0f, 140.0f, 0.0f }
};

Vec mushroomBank_CursorPosTbl[] = {
    { -300.0f, 200.0f, -350.0f },
    { 300.0f, 200.0f, -350.0f },
    { 0.0f, 130.0f, 480.0f },
    { 230.0f, 200.0f, 235.0f }
};

BankMenu mushroomBank_MenuTbl[] = {
    { 0, 0, { 0, 0 }, 11 },
    { 1, 0, { 0, 0 }, 12 },
    { 2, 1, { 0, 0 }, 13 },
    { 3, 5, { 0, 0 }, -1 }
};

// 0 = normal bank, 1 = Bowser was here and the letter has not been read, 2 = the letter has been read.
s32 mushroomBank_RobbedF = 0;
// Leaving the bank starts the end credits (overlay 0x63).
s32 mushroomBank_CreditsF = 0;

BankItem mushroomBank_ItemTbl[] = {
    { -1, 46, { -96.0f, 232.0f, 100.0f }, -3, 28, 149 },
    { 36, 39, { -32.0f, 232.0f, 100.0f }, -2, 29, 144 },
    { 37, 40, { 32.0f, 232.0f, 100.0f }, -1, 30, 145 },
    { 40, 44, { 96.0f, 232.0f, 100.0f }, -4, 31, 148 },
    { 29, 51, { -96.0f, 136.0f, 100.0f }, 11, 24, 137 },
    { 30, 52, { -32.0f, 136.0f, 100.0f }, 12, 25, 138 },
    { 32, 37, { 32.0f, 136.0f, 100.0f }, 14, 26, 140 },
    { 33, 38, { 96.0f, 136.0f, 100.0f }, 15, 27, 141 },
    { 25, 47, { -96.0f, 40.0f, 100.0f }, 7, 20, 133 },
    { 26, 48, { -32.0f, 40.0f, 100.0f }, 8, 21, 134 },
    { 27, 49, { 32.0f, 40.0f, 100.0f }, 9, 22, 135 },
    { 28, 50, { 96.0f, 40.0f, 100.0f }, 10, 23, 136 }
};

// Sets up the bank, normal or destroyed.
void mushroomBank_OvlEntry(void) {
    InitCameras(1);
    HmfSprInit(1);
    omInitObjMan(0x20, 4);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, TownCameraMain), 0xA0);
    townCameraPad = 0;
    HuWinInit();
    MBEffSlotInit();
    mushroomBank_DustEff = MBEffSlotCreate(0x26, 0x20);
    
    if (_CheckFlag(FLAG_STARS_STOLEN_SCENE) != 0) {
        mushroomBank_RobbedF = 1;
    }
    
    ClearBoardFeatureFlag(FLAG_STARS_STOLEN_SCENE);
    mushroomBank_RoomInit();
    mushroomBank_ObjInit();
    
    if (mushroomBank_RobbedF != 0) {
        mushroomBank_MainProcess = omAddPrcObj(mushroomBank_RobbedMain, 0xAU, 0, 0);
    } else {
        mushroomBank_MainProcess = omAddPrcObj(mushroomBank_MenuMain, 0xAU, 0, 0);
    }
    
    SetFadeInTypeAndTime(0xFF, 8);
    TownInit();
}

// Moves the camera to one of the views.
void mushroomBank_CameraSet(s32 no) {
    townCameraPos = &mushroomBank_CameraPosTbl[no];
    townCameraRot = &mushroomBank_CameraRotTbl[no];
}

// Shows a string of up to six digits with sprites. Characters below "0" become an empty picture.
void mushroomBank_NumSprSet(u16* sprites, s8* str, s16 anim) {
    s32 bank;
    s32 i;

    for (i = 0; i < 6; i++) {
        bank = str[i] - 0x30;
        if (bank < 0) {
            bank = 0xA;
        }
        
        sprites[i] = InitEspriteSlot(anim, bank, 1);
        ShowBasicSprite(sprites[i]);
        espPriSet(sprites[i], 0xFFFF);
    }
}

s32 TownWinChoiceExec(void *arg0, s16 arg1);
s32 MBSavePadGet(void);
void mushroomBank_ItemMain(void);
void mushroomBank_MoneyMain(void);

extern s16 mushroomBank_MesWin;
// Process of the normal bank: choice between the two clerks and the door.
void mushroomBank_MenuMain(void) {
    Vec3f pos;
    Vec2f screen;
    s8 str[8];
    u16 sprites[2][6];
    s32 lastChoice = -1;
    s32 choice = 0;
    s32 lastCamera = 0;
    s32 delay = 0;
    s32 button;
    s32 i;
    s32 j;
    s16 numAnim;
    u16 cursor;

    PlayMusic(4);
    mushroomBank_MesWin = TownWinCreate();
    numAnim = InitSprite(0x9003F);
    // The stars are stolen: show 0.
    if (_CheckFlag(FLAG_STARS_STOLEN) != 0 && _CheckFlag(FLAG_MAGMA_CLEAR) != 0 && _CheckFlag(FLAG_ETERNAL_CLEAR) == 0) {
        sprintf(str, " ;  0 ");
    } else {
        sprintf(str, " ;%3d ", GwCommon.starNum);
    }
    mushroomBank_NumSprSet(sprites[0], str, numAnim);
    sprintf(str, "<%5d", GwCommon.coinNum);
    mushroomBank_NumSprSet(sprites[1], str, numAnim);
    pos.x = 0.0f;
    pos.y = 350.0f;
    pos.z = -480.0f;
    cursor = InitEspriteSlot((s16) InitSprite(133), 1, 1);
    ShowBasicSprite(cursor);
    espPriSet(cursor, 0xFFFF);
    while (1) {
        button = MBSavePadGet();
        HuWinPauseF = 1;
        if (button & 0x8000) {
            townCameraPad = 0;
            HuWinPauseF = 0;
            PlaySound(0xF6);
            espDispOff(cursor);
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 6; j++) {
                    espDispOff(sprites[i][j]);
                }
            }
            switch (choice) {
                case 0:
                    mushroomBank_ItemMain();
                    break;
                case 1:
                    mushroomBank_MoneyMain();
                    break;
                case 2:
                    if (TownWinChoiceExec(14, mushroomBank_MesWin) != 0) {
                        Hu3DMotionAttrChange(mushroomBank_RoomObj->model[0], 1, 0);
                        HuPrcSleep(20);
                        omSysExitReq = 1;
                        while (1) {
                            HuPrcVSleep();
                        }
                    }
                    break;
            }
            if (omSysExitReq != 1) {
                lastChoice = -1;
                lastCamera = -1;
                ShowBasicSprite(cursor);
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < 6; j++) {
                        ShowBasicSprite(sprites[i][j]);
                    }
                }
            }
        }
        if ((button & 0x4000) && choice != 2) {
            PlaySound(0xF8);
            choice = 2;
        }
        if (delay == 0) {
            if (button & 0x100) {
                choice++;
                if (choice >= 3) {
                    choice = 0;
                }
            }
            if (button & 0x200) {
                choice--;
                if (choice < 0) {
                    choice = 2;
                }
            }
        } else {
            delay--;
        }
        // The numbers hang on the back wall: hide them when the camera looks away.
        if (CRot.y < 175.0f || CRot.y > 185.0f) {
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 6; j++) {
                    espDispOff(sprites[i][j]);
                }
            }
        } else {
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 6; j++) {
                    ShowBasicSprite(sprites[i][j]);
                }
            }
        }
        if (lastChoice != choice) {
            if (lastChoice != -1) {
                PlaySound(0xF5);
            }
            HuWinMesClear(mushroomBank_MesWin);
            LoadStringIntoWindow(mushroomBank_MesWin, mushroomBank_MenuTbl[choice].mes, -1, -1);
            if (choice == 2 || lastChoice == 2) {
                delay = 12;
            }
        }
        lastChoice = choice;
        if (lastCamera != mushroomBank_MenuTbl[choice].cameraNo) {
            mushroomBank_CameraSet(mushroomBank_MenuTbl[choice].cameraNo);
            townCameraPad = button;
        }
        lastCamera = mushroomBank_MenuTbl[choice].cameraNo;
        Convert3DTo2D(0, &mushroomBank_CursorPosTbl[mushroomBank_MenuTbl[choice].cursorNo], &screen);
        SetBasicSpritePos(cursor, screen.x - 24.0f, screen.y);
        Convert3DTo2D(0, &pos, &screen);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 6; j++) {
                SetBasicSpritePos(sprites[i][j], j * 15 + screen.x - 37.0f, i * 24 + screen.y);
            }
        }
        HuPrcVSleep();
    }
}

s32 HuSndSeStateGet(s16 arg0);
void GWBoardRecordFlagSet(s16 index, u16 param_2);

// Process of the destroyed bank: the letter from Bowser and the door.
void mushroomBank_RobbedMain(void) {
    Vec2f pos;
    s32 message = -1;
    s32 choice = 3;
    s32 place;
    u16 cursor;
    s32 button;
    s16 sound;

    cursor = InitEspriteSlot((s16) InitSprite(0x85), 1, 1);
    ShowBasicSprite(cursor);
    espPriSet(cursor, 0xFFFF);
    while (1) {
        button = MBSavePadGet();
        HuWinPauseF = 1;
        if (button & 0x8000) {
            HuWinPauseF = 0;
            PlaySound(0xF6);
            espDispOff(cursor);
            switch (choice) {
                case 3:
                    if (mushroomBank_RobbedF == 1) {
                        HuAudSeqFadeOut(0x1E);
                    }
                    mushroomBank_MesWin = TownWinCreate();
                    mushroomBank_CameraSet(6);
                    LoadStringIntoWindow(mushroomBank_MesWin, 0x22, -1, -1);
                    while (HuWinStatGet(mushroomBank_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    GWBoardRecordFlagSet(7, 0x8000);
                    if (mushroomBank_RobbedF == 1) {
                        PlayMusic(0x38);
                        HuPrcSleep(0x69);
                        sound = PlaySound(0xE6);
                        while (HuSndSeStateGet(sound) != 0) {
                            HuPrcVSleep();
                        }
                        PlayMusic(0x2F);
                    } else {
                        while (1) {
                            button = MBSavePadGet();
                            if (button & 0x8000) {
                                break;
                            }
                            HuPrcVSleep();
                        }
                        PlaySound(0x46);
                    }
                    mushroomBank_RobbedF = 2;
                    break;
                case 2:
                    if (TownWinChoiceExec(0xE, mushroomBank_MesWin) != 0) {
                        Hu3DMotionAttrChange(mushroomBank_RoomObj->model[0], 1, 0);
                        HuPrcSleep(20);
                        omSysExitReq = 1;
                        while (1) {
                            HuPrcVSleep();
                        }
                    }
                    break;
            }
            HuWinKill(mushroomBank_MesWin);
            if (omSysExitReq != 1) {
                message = -1;
                ShowBasicSprite(cursor);
            }
        }
        if (mushroomBank_RobbedF == 2) {
            if (((button & 0x4000) != 0) & (choice != 1)) {
                PlaySound(0xF8);
                choice = 2;
            }
            if (button & 0x100) {
                PlaySound(0xF5);
                choice++;
                if (choice >= 4) {
                    choice = 2;
                }
            }
            if (button & 0x200) {
                PlaySound(0xF5);
                choice--;
                if (choice < 2) {
                    choice = 3;
                }
            }
        }
        place = mushroomBank_MenuTbl[choice].cursorNo;
        mushroomBank_CameraSet(mushroomBank_MenuTbl[choice].cameraNo);
        if (message != mushroomBank_MenuTbl[choice].mes) {
            if (mushroomBank_MenuTbl[choice].mes < 0) {
                HuWinKill(mushroomBank_MesWin);
            } else {
                mushroomBank_MesWin = TownWinCreate();
                LoadStringIntoWindow(mushroomBank_MesWin, mushroomBank_MenuTbl[choice].mes, -1, -1);
            }
        }
        message = mushroomBank_MenuTbl[choice].mes;
        Convert3DTo2D(0, &mushroomBank_CursorPosTbl[place], &pos);
        SetBasicSpritePos(cursor, pos.x - 24.0f, pos.y);
        HuPrcVSleep();
    }
}

// Waits until the player leaves, then fades out.
void mushroomBank_ExitWatch(omObjData* obj) {
    if ((omSysExitReq != 0) || (mushroomBank_CreditsF != 0)) {
        if (mushroomBank_RobbedF == 0) {
            HuAudSeqFadeOut(0x1E);
        }
        WipeColorSet(255, 255, 255);
        InitFadeOut(0, 4);
        obj->func_ptr = &mushroomBank_ExitMain;
    }
}

// Frees everything and goes on when the fade is over.
void mushroomBank_ExitMain(void) {
    if (WipeStatGet() == 0) {
        HuWinAllKill();
        MBSaveGwCommonWrite();
        if (mushroomBank_CreditsF != 0) {
            omOvlCallEx(0x63, 0, 0x91);
            return;
        }
        omOvlReturnEx(1);
    }
}

// Loads the room, and the rubble if the bank is destroyed.
void mushroomBank_RoomObjInit(omObjData* obj) {
    HmfModel* roomModel;
    void* data;

    obj->model[0] = ModelRead(0x90035, 0x2A9);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    roomModel = &HmfModelData[obj->model[0]];
    data = DataRead(0x90042);
    HmfAnimCreate(roomModel->hmf, data, 0, "41tt000o_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    obj->func_ptr = &mushroomBank_ExitWatch;
    if (mushroomBank_RobbedF != 0) {
        obj->model[1] = ModelRead(0x9003A, 0x2B9);
        Hu3DModelPosSet(obj->model[1], 0.0f, 1.0f, 0.0f);
        obj->model[2] = ModelRead(0x90039, 0x2B9);
        Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, -100.0f);
        Hu3DModelRotSet(obj->model[2], 10.0f, 0.0f, 4.0f);
        obj->model[3] = ModelRead(0x90037, 0x2B9);
        Hu3DModelPosSet(obj->model[3], 150.0f, 0.0f, 220.0f);
        obj->model[4] = ModelRead(0x90038, 0x2B9);
        Hu3DModelPosSet(obj->model[4], -50.0f, 0.0f, 230.0f);
        obj->model[5] = ModelRead(0x9003B, 0x2B9);
        Hu3DModelPosSet(obj->model[5], -70.0f, 0.0f, 200.0f);
        Hu3DModelRotSet(obj->model[5], 0.0f, 90.0f, 0.0f);
        obj->model[6] = ModelRead(0x9003B, 0x2B9);
        Hu3DModelPosSet(obj->model[6], -280.0f, 0.0f, 30.0f);
    }
}

void mushroomBank_RoomInit(void) {
    CRot.x = 0.0f;
    CRot.y = 180.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 225.0f;
    Center.z = 480.0f;
    mushroomBank_CameraSet(0);
    Hu3DBGColorSet(255, 255, 255);
    mushroomBank_RoomObj = omAddObj(1, 7, 0, -1, &mushroomBank_RoomObjInit);
}

// Switches an item on.
void mushroomBank_ItemUseSet(s32 useNo) {
    if (useNo < 0) {
        if (useNo >= -3) {
            GwCommon.boardItem = useNo + 3;
        }
    } else {
        SetBoardFeatureFlag(useNo);
    }
}

// Switches an item off.
void mushroomBank_ItemUseReset(s32 useNo) {
    if (useNo >= 0) {
        ClearBoardFeatureFlag(useNo);
    }
}

s32 GWItemUseCheck(s32 arg0);

// Keeps the items on the shelf. Items that are not owned are hidden, items in use are half transparent.
void mushroomBank_ShelfMain(omObjData *obj) {
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    for (i = 0; i < 12; i++) {
        x = obj->trans.x + mushroomBank_ItemTbl[i].pos.x;
        y = obj->trans.y + mushroomBank_ItemTbl[i].pos.y;
        z = obj->trans.z + mushroomBank_ItemTbl[i].pos.z;
        Hu3DModelPosSet(obj->model[i + 1], x, y, z);
        if (GWItemHaveCheck(mushroomBank_ItemTbl[i].ownFlag) == 0 || mushroomBank_RobbedF != 0) {
            Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
        } else if (GWItemUseCheck(mushroomBank_ItemTbl[i].useNo) != 0) {
            Hu3DModelTPLvlSet(obj->model[i + 1], 200);
        } else {
            Hu3DModelTPLvlSet(obj->model[i + 1], 0);
        }
    }
}

extern omObjData *mushroomBank_MoneyClerkObj;
extern omObjData *mushroomBank_ItemClerkObj;
extern omObjData *mushroomBank_ShelfObj;
s32 TownMotionRead(s32 arg0);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

// Creates the shelf with its items and the two clerks.
void mushroomBank_ObjInit(void) {
    omObjData *obj;
    HmfModel *clerkModel;
    void *animData;
    s32 model;
    s32 i;

    obj = omAddObj(1, 13, 0, -1, mushroomBank_ShelfMain);
    mushroomBank_ShelfObj = obj;
    obj->model[0] = LoadFormFile(0x90036, 0x2D9);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    if (mushroomBank_RobbedF != 0) {
        Hu3DMotionTimeSet(obj->model[0], Hu3DModelMotionMaxTimeGet(obj->model[0]));
    }
    if (mushroomBank_RobbedF != 0) {
        obj->trans.x = 0.0f;
        obj->trans.y = 0.0f;
        obj->trans.z = -100.0f;
    } else {
        obj->trans.x = 0.0f;
        obj->trans.y = 400.0f;
        obj->trans.z = 0.0f;
    }
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    if (mushroomBank_RobbedF != 0) {
        obj->rot.x = 10.0f;
        obj->rot.y = 0.0f;
        obj->rot.z = 4.0f;
    } else {
        obj->rot.x = 0.0f;
        obj->rot.y = 0.0f;
        obj->rot.z = 0.0f;
    }
    for (i = 0; i < 12; i++) {
        model = obj->model[i + 1] = LoadFormFile(mushroomBank_ItemTbl[i].file | 0x90000, 0x2A9);
        Hu3DModelScaleSet(model, 0.6f, 0.6f, 0.6f);
        if (GWItemHaveCheck(mushroomBank_ItemTbl[i].ownFlag) == 0 || mushroomBank_RobbedF != 0) {
            Hu3DModelAttrChange(model, 4, 4);
        }
        if (i != 3) {
            Hu3DModelColorChangeInit(model);
        }
    }
    obj = omAddObj(1, 1, 3, -1, NULL);
    mushroomBank_ItemClerkObj = obj;
    obj->model[0] = LoadFormFile(0x9003C, 0x2A9);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->motion[0] = Hu3DModelMotionGet(obj->model[0]);
    obj->motion[1] = TownMotionRead(0x9003D);
    obj->motion[2] = TownMotionRead(0x9003E);
    clerkModel = &HmfModelData[obj->model[0]];
    animData = DataRead(0x90041);
    HmfAnimCreate(clerkModel->hmf, animData, 0, "coin_DEF");
    DataClose(animData);
    Hu3DModelRemakeStatic(obj->model[0]);
    obj->trans.x = -290.0f;
    obj->trans.y = 50.0f;
    obj->trans.z = -340.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.5f;
    obj->rot.x = 0.0f;
    obj->rot.y = 37.0f;
    obj->rot.z = 0.0f;
    obj = omAddObj(1, 1, 3, -1, NULL);
    mushroomBank_MoneyClerkObj = obj;
    obj->model[0] = LoadFormFile(0x9003C, 0x2B9);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->motion[0] = Hu3DModelMotionGet(obj->model[0]);
    obj->motion[1] = TownMotionRead(0x9003D);
    obj->motion[2] = TownMotionRead(0x9003E);
    obj->trans.x = 290.0f;
    obj->trans.y = 50.0f;
    obj->trans.z = -340.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.5f;
    obj->rot.x = 0.0f;
    obj->rot.y = 323.0f;
    obj->rot.z = 0.0f;
}

s32 mushroomBank_ItemOwnCheck(s32 itemNo) {
    BankItem* item = &mushroomBank_ItemTbl[itemNo];
    return GWItemHaveCheck(item->ownFlag);
}

void TownMotionWait(s16 arg0);
void espKill(u16 spriteId);
void Hu3DMotionSet(s16 modelId, s16 motion);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);

// Left clerk: the shelf comes down and the player takes items or gives them back.
void mushroomBank_ItemMain(void) {
    Vec pos;
    Vec target;
    Vec eye;
    Vec2f screen;
    s16 window;
    s16 cursorAnim;
    s16 usedMarkAnim;
    s32 cursor;
    s32 usedMark;
    s32 pad;
    s32 first;
    s32 i;
    f32 angle;
    f32 x;
    s32 lastItem = -1;
    s32 itemNo = 0;
    s32 mes;

    mushroomBank_CameraSet(2);
    Hu3DMotionShiftSet(mushroomBank_ItemClerkObj->model[0], mushroomBank_MoneyClerkObj->motion[1], 0, 10, 2);
    if (_CheckFlag(FLAG_STARS_STOLEN) != 0 && _CheckFlag(FLAG_MAGMA_CLEAR) != 0 && _CheckFlag(FLAG_ETERNAL_CLEAR) == 0) {
        mes = 42;
    } else {
        mes = 15;
    }
    if (TownWinChoiceExec(mes, mushroomBank_MesWin) == 0) {
        Hu3DMotionShiftSet(mushroomBank_ItemClerkObj->model[0], mushroomBank_MoneyClerkObj->motion[0], 0, 10, 2);
        return;
    }
    HuWinKill(mushroomBank_MesWin);
    Hu3DMotionShiftSet(mushroomBank_ItemClerkObj->model[0], mushroomBank_ItemClerkObj->motion[2], 0, 5, 1);
    HuPrcSleep(5);
    Hu3DMotionSet(mushroomBank_ItemClerkObj->model[0], mushroomBank_ItemClerkObj->motion[2]);
    TownMotionWait(mushroomBank_ItemClerkObj->model[0]);
    Hu3DMotionShiftSet(mushroomBank_ItemClerkObj->model[0], mushroomBank_ItemClerkObj->motion[0], 0, 20, 2);
    mushroomBank_CameraSet(4);
    HuPrcSleep(30);
    for (i = 0; i < 10; i++) {
        mushroomBank_ShelfObj->trans.y -= 40.0f;
        HuPrcVSleep();
    }
    PlaySound(25);
    omVibrate(0, 10, 0, 10);
    MBEffSlotScaleSet(mushroomBank_DustEff, 3.0f, 3.0f, 3.0f);
    for (i = 0; i < 32; i++) {
        angle = i * 11.25;
        x = sindf(angle) * 280.0f;
        MBEffSlotStart(mushroomBank_DustEff, x, -70.0f, cosdf(angle) * 280.0f, 4);
    }
    HuPrcSleep(10);
    Hu3DMotionAttrChange(mushroomBank_ShelfObj->model[0], 5, 0);
    PlaySound(18);
    HuPrcSleep(10);
    PlaySound(20);
    TownMotionWait(mushroomBank_ShelfObj->model[0]);
    cursorAnim = ((s16 (*)(s32)) InitSprite)(133);
    cursor = InitEspriteSlot(cursorAnim, 1, 1);
    espPriSet(cursor, 0xFFFF);
    usedMarkAnim = ((s16 (*)(s32)) InitSprite)(0x90040);
    usedMark = InitEspriteSlot(usedMarkAnim, 0, 1);
    espPriSet(usedMark, 0xFFFF);
    window = HuWinCreate(110, 32, 100, 20, 0, 0);
    HuWinMesSpeedSet(window, 0);
    mushroomBank_MesWin = TownWinCreate();
    ShowBasicSprite((u16) cursor);
    espDispOff(usedMark);
    while (1) {
        pad = MBSavePadGet();
        if (pad & 0x4000) {
            break;
        }
        if (pad & 0x100) {
            i = itemNo;
            while (1) {
                itemNo++;
                if (itemNo == 4 || itemNo == 8 || itemNo == 12) {
                    itemNo = i;
                    break;
                }
                if (mushroomBank_ItemOwnCheck(itemNo) != 0) {
                    break;
                }
            }
        }
        if (pad & 0x200) {
            i = itemNo;
            while (1) {
                itemNo--;
                if (itemNo == 7 || itemNo == 3 || itemNo == -1) {
                    itemNo = i;
                    break;
                }
                if (mushroomBank_ItemOwnCheck(itemNo) != 0) {
                    break;
                }
            }
        }
        if ((pad & 0x400) && itemNo < 8) {
            i = itemNo;
            itemNo = i + 4;
            // Enters the loop at its test, and "Done" leaves it without putting sel back. The loop for the other direction below is the same.
            goto upDoneCheck;
            do {
                first = itemNo;
                while (mushroomBank_ItemOwnCheck(itemNo) == 0) {
                    itemNo++;
                    if (itemNo == 8) {
                        itemNo = 4;
                    }
                    if (itemNo == 12) {
                        itemNo = 8;
                    }
                    if (first == itemNo) {
                        break;
                    }
                }
                if (mushroomBank_ItemOwnCheck(itemNo) != 0) {
                    goto upDone;
                }
                itemNo += 4;
    upDoneCheck:;
            } while (itemNo < 12);
            itemNo = i;
        }
    upDone:
        if ((pad & 0x800) && itemNo >= 4) {
            i = itemNo;
            itemNo = i - 4;
            goto downDoneCheck;
            do {
                first = itemNo;
                while (mushroomBank_ItemOwnCheck(itemNo) == 0) {
                    itemNo--;
                    // The Records of the end credits: choosing it plays them.
                    if (itemNo == 3) {
                        itemNo = 7;
                    }
                    if (itemNo == -1) {
                        itemNo = 3;
                    }
                    if (first == itemNo) {
                        break;
                    }
                }
                if (mushroomBank_ItemOwnCheck(itemNo) != 0) {
                    goto downDone;
                }
                itemNo -= 4;
    downDoneCheck:;
            } while (itemNo >= 0);
            itemNo = i;
        }
    downDone:
        if (pad & 0x8000) {
            if (GWItemUseCheck(mushroomBank_ItemTbl[itemNo].useNo) != 0) {
                PlaySound(248);
                mushroomBank_ItemUseReset(mushroomBank_ItemTbl[itemNo].useNo);
                lastItem = -1;
            } else {
                PlaySound(246);
                espDispOff(cursor);
                target.x = mushroomBank_ShelfObj->trans.x + mushroomBank_ItemTbl[itemNo].pos.x;
                target.y = mushroomBank_ShelfObj->trans.y + mushroomBank_ItemTbl[itemNo].pos.y + 35.0f;
                target.z = mushroomBank_ShelfObj->trans.z + mushroomBank_ItemTbl[itemNo].pos.z + 170.0f;
                townCameraPos = (Vec3f *) &target;
                townCameraRot = &mushroomBank_CameraRotTbl[4];
                HuWinMesColSet(mushroomBank_MesWin, 7);
                if (itemNo == 3) {
                    if (TownWinChoiceExec(32, mushroomBank_MesWin) != 0) {
                        mushroomBank_CreditsF = 1;
                        while (1) {
                            HuPrcVSleep();
                        }
                    }
                } else if (TownWinChoiceExec(18, mushroomBank_MesWin) != 0) {
                    mushroomBank_ItemUseSet(mushroomBank_ItemTbl[itemNo].useNo);
                }
                ShowBasicSprite((u16) cursor);
                lastItem = -1;
            }
        }
        if (lastItem != itemNo) {
            if (lastItem != -1) {
                PlaySound(245);
            }
            HuWinKill(mushroomBank_MesWin);
            mushroomBank_MesWin = TownWinCreate();
            LoadStringIntoWindow(mushroomBank_MesWin, (void *) mushroomBank_ItemTbl[itemNo].explainMes, -1, -1);
            HuWinMesClear(window);
            LoadStringIntoWindow(window, (void *) mushroomBank_ItemTbl[itemNo].nameMes, -1, -1);
        }
        lastItem = itemNo;
        pos.x = mushroomBank_ShelfObj->trans.x + mushroomBank_ItemTbl[itemNo].pos.x;
        pos.y = mushroomBank_ShelfObj->trans.y + mushroomBank_ItemTbl[itemNo].pos.y;
        pos.z = mushroomBank_ShelfObj->trans.z + mushroomBank_ItemTbl[itemNo].pos.z;
        Convert3DTo2D(0, (Vec3f *) &pos, &screen);
        SetBasicSpritePos((u16) cursor, screen.x - 24.0f, screen.y - 8.0f);
        SetBasicSpritePos((u16) usedMark, screen.x - 38.0f, screen.y - 24.0f);
        if (GWItemUseCheck(mushroomBank_ItemTbl[itemNo].useNo) != 0) {
            ShowBasicSprite((u16) usedMark);
        } else {
            espDispOff(usedMark);
        }
        eye.x = mushroomBank_CameraRotTbl[4].x + itemNo / 4 * 5.0f - 5.0f;
        eye.y = mushroomBank_CameraRotTbl[4].y;
        eye.z = mushroomBank_CameraRotTbl[4].z;
        townCameraPos = &mushroomBank_CameraPosTbl[4];
        townCameraRot = (Vec3f *) &eye;
        HuPrcVSleep();
    }
    mushroomBank_CameraSet(4);
    PlaySound(248);
    HuWinKill(window);
    HuWinKill(mushroomBank_MesWin);
    espKill(cursor);
    SprAnimKill(usedMarkAnim);
    espKill(usedMark);
    SprAnimKill(cursorAnim);
    Hu3DMotionAttrChange(mushroomBank_ShelfObj->model[0], 4, 4);
    HuPrcSleep(10);
    PlaySound(22);
    HuPrcSleep(10);
    PlaySound(23);
    HuPrcSleep(20);
    for (i = 0; i < 20; i++) {
        mushroomBank_ShelfObj->trans.y += 20.0f;
        HuPrcVSleep();
    }
    mushroomBank_MesWin = TownWinCreate();
    mushroomBank_CameraSet(0);
}

// Right clerk: tells the number of coins and stars.
void mushroomBank_MoneyMain(void) {
    char coins[8];
    char stars[8];
    char restStars[8];

    mushroomBank_CameraSet(3);
    Hu3DMotionShiftSet(mushroomBank_MoneyClerkObj->model[0], mushroomBank_MoneyClerkObj->motion[1], 0, 10, 2);
    HuWinMesClear(mushroomBank_MesWin);
    sprintf(coins, "%d", GwCommon.coinNum);
    HuWinInsertMesSet(mushroomBank_MesWin, coins, 0);
    sprintf(stars, "%d", GwCommon.starNum);
    HuWinInsertMesSet(mushroomBank_MesWin, stars, 1);
    sprintf(restStars, "%d", 100 - GwCommon.starNum);
    HuWinInsertMesSet(mushroomBank_MesWin, restStars, 2);
    if (GwCommon.starNum >= 100) {
        if (_CheckFlag(FLAG_STARS_STOLEN) != 0 && _CheckFlag(FLAG_MAGMA_CLEAR) != 0) {
            if (_CheckFlag(FLAG_ETERNAL_CLEAR) != 0) {
                LoadStringIntoWindow(mushroomBank_MesWin, (void *) 0x28, -1, -1);
            } else {
                sprintf(stars, "0");
                HuWinInsertMesSet(mushroomBank_MesWin, stars, 1);
                LoadStringIntoWindow(mushroomBank_MesWin, (void *) 0x29, -1, -1);
            }
        } else {
            LoadStringIntoWindow(mushroomBank_MesWin, (void *) 0x2B, -1, -1);
        }
    } else {
        if (GwCommon.starNum <= 20) {
            HuWinInsertMesSet(mushroomBank_MesWin, (void *) 0x23, 3);
        } else if (GwCommon.starNum <= 40) {
            HuWinInsertMesSet(mushroomBank_MesWin, (void *) 0x24, 3);
        } else if (GwCommon.starNum <= 60) {
            HuWinInsertMesSet(mushroomBank_MesWin, (void *) 0x25, 3);
        } else if (GwCommon.starNum <= 80) {
            HuWinInsertMesSet(mushroomBank_MesWin, (void *) 0x26, 3);
        } else {
            HuWinInsertMesSet(mushroomBank_MesWin, (void *) 0x27, 3);
        }
        LoadStringIntoWindow(mushroomBank_MesWin, (void *) 0x13, -1, -1);
    }
    while ((s16) HuWinStatGet(mushroomBank_MesWin) != 0) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(mushroomBank_MoneyClerkObj->model[0], mushroomBank_MoneyClerkObj->motion[2], 0, 5, 1);
    HuPrcSleep(5);
    Hu3DMotionSet(mushroomBank_MoneyClerkObj->model[0], mushroomBank_MoneyClerkObj->motion[2]);
    TownMotionWait(mushroomBank_MoneyClerkObj->model[0]);
    Hu3DMotionShiftSet(mushroomBank_MoneyClerkObj->model[0], mushroomBank_MoneyClerkObj->motion[0], 0, 20, 2);
}
