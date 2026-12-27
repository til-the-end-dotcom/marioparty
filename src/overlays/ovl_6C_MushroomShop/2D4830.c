// Mushroom Shop, where the player buys items for coins.

#include "common.h"
#include "2D4830.h"

typedef struct { u8 cursorNo; u8 cameraNo; s32 mes; } ShopMenu;
typedef struct { u8 *list; u8 num; } MgList;
s32 mushroomShop_AllBoardHideCheck(void);
s32 mushroomShop_MgBoxHideCheck(void);
s32 mushroomShop_BoardHideCheck(void);
extern u8 mbMgCallHouse1PTbl[];
extern u8 mbMgCallHouse2vs2Tbl[];
extern u8 mbMgCallHouse1vs3Tbl[];
extern u8 mbMgCallHouse4PTbl[];

Vec3f mushroomShop_CameraPosTbl[] = {
    { 0.0f, 100.0f, 555.0f },
    { 0.0f, 105.0f, 380.0f },
    { -50.0f, 100.0f, 380.0f }
};

Vec3f mushroomShop_CameraRotTbl[] = {
    { 2.0f, 225.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 3.0f, 270.0f, 0.0f }
};

Vec mushroomShop_CursorPosTbl[] = { { -330.0f, 150.0f, 380.0f }, { 0.0f, 100.0f, 800.0f } };
ShopMenu mushroomShop_MenuTbl[] = { { 0, 0, 163 }, { 1, 1, 164 } };

// The minigames that can be in the Mini-Game Box.
MgList mushroomShop_MgListTbl[] = {
    { mbMgCallHouse1PTbl, 10 },
    { mbMgCallHouse2vs2Tbl, 5 },
    { mbMgCallHouse1vs3Tbl, 10 },
    { mbMgCallHouse4PTbl, 25 }
};

s32 mushroomShop_BoardClearFlagTbl[] = { 17, 18, 19, 20, 21, 22, 23, 24 };

ShopItem mushroomShop_ItemTbl[] = {
    { 25, 0x9002F, 0, { -540.0f, 176.0f, -310.0f, 70.0f }, 171, 133, 200, NULL },
    { 26, 0x90030, 0, { -493.0f, 176.0f, -437.0f, 70.0f }, 172, 134, 100, NULL },
    { 27, 0x90031, 0, { -350.0f, 176.0f, -580.0f, 21.0f }, 173, 135, 200, NULL },
    { 28, 0x90032, 0, { -230.0f, 176.0f, -630.0f, 21.0f }, 174, 136, 100, NULL },
    { 29, 0x90033, 0, { -103.0f, 176.0f, -680.0f, 21.0f }, 175, 137, 200, NULL },
    { 31, 0x9004E, 0, { 95.0f, 176.0f, -675.0f, 338.0f }, 177, 139, 100, NULL },
    { 34, 0x9002D, 0, { 220.0f, 177.0f, -615.0f, 338.0f }, 180, 142, 50, NULL },
    { 35, 0x90061, 0, { 350.0f, 176.0f, -570.0f, 338.0f }, 181, 143, 50, NULL },
    { 36, 0x90027, 0, { 488.0f, 176.0f, -431.0f, 290.0f }, 182, 144, 400, NULL },
    { 37, 0x90028, 0, { 535.0f, 176.0f, -331.0f, 290.0f }, 183, 145, 300, NULL },
    { 30, 0x90034, 0, { -350.0f, 335.0f, -580.0f, 21.0f }, 176, 138, 200, NULL },
    { 32, 0x90025, 0, { -230.0f, 335.0f, -630.0f, 21.0f }, 178, 140, 500, mushroomShop_AllBoardHideCheck },
    { 33, 0x90026, 0, { -102.0f, 335.0f, -680.0f, 21.0f }, 179, 141, 500, mushroomShop_AllBoardHideCheck },
    { 38, 0x90029, 0, { 95.0f, 335.0f, -675.0f, 338.0f }, 184, 146, 300, mushroomShop_MgBoxHideCheck },
    { 39, 0x9002B, 0, { 210.0f, 335.0f, -600.0f, 338.0f }, 185, 147, 980, mushroomShop_BoardHideCheck },
    { 40, 0x9002C, 0, { 350.0f, 335.0f, -570.0f, 338.0f }, 186, 148, 100, mushroomShop_AllBoardHideCheck }
};

s32 MBSavePadGet(void);
void HmfAnimFrameSet(s32 player, u8 frame);
void HmfAnimFlagSet(s16 player, u8 clearBits, u8 setBits);

// Sets up the shop.
void mushroomShop_OvlEntry(void) {
    InitCameras(1);
    omInitObjMan(0x20, 4);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, &TownCameraMain), 0xA0);
    townCameraPad = 0;
    HuWinInit();
    mushroomShop_RoomInit();
    mushroomShop_ObjInit();
    mushroomShop_MainProcess = omAddPrcObj(mushroomShop_MenuMain, 0xA, 0, 0);
    GMesPreload("\x82\xA0\x83\x41\x81\x49\x00", 0);
    mushroomShop_CoinAnim = InitSprite(0xA0013);
    mushroomShop_CoinSprite = InitEspriteSlot(mushroomShop_CoinAnim, 0, 1);
    SetBasicSpriteSize(mushroomShop_CoinSprite, 0.5f, 0.5f);
    SetBasicSpritePos(mushroomShop_CoinSprite, 0x20, 0x18);
    mushroomShop_CoinLineNo = GMesFontCreate(mushroomShop_CoinGMes, "00000", 0, -1, -1);
    omAddObj(1, 0, 0, -1, &mushroomShop_CoinNumMain);
    SprPosSet(mushroomShop_CoinSprGrp[mushroomShop_CoinLineNo], 0, 0x4C, 0x18);
    SetFadeInTypeAndTime(0xFF, 8);
    TownInit();
    mushroomShop_MesWin = TownWinCreate();
    PlayMusic(6);
}

// Moves the camera to one of the views.
void mushroomShop_CameraSet(s32 no) {
    townCameraPos = &mushroomShop_CameraPosTbl[no];
    townCameraRot = &mushroomShop_CameraRotTbl[no];
}

// Shows the coins of the player as five digits.
void mushroomShop_CoinNumMain(void) {
    s32 i;
    s32 rest;
    s32 unit;

    unit = 0x2710;
    rest = GwCommon.coinNum;
    
    for (i = 1; i < 6; i++) {
        SprAnimSet(mushroomShop_CoinSprGrp[mushroomShop_CoinLineNo], i, D_800F3B74, rest / unit);
        rest = rest % unit;
        unit /= 0xA;
    }
}

s32 TownWinChoiceExec(void *arg0, s16 arg1);
void mushroomShop_BuyMain(void);

// Process of the shop: choice between the clerk and the door.
void mushroomShop_MenuMain(void) {
    Vec2f screen;
    s32 lastMes = -1;
    s32 choice = 0;
    s32 cursor;
    s32 button;

    cursor = InitEspriteSlot((s16) InitSprite(0x85), 1, 1);
    ShowBasicSprite((u16) cursor);
    espPriSet(cursor, 0xFFFF);
    while (1) {
        button = MBSavePadGet();
        HuWinPauseF = 1;
        if (button & 0x8000) {
            townCameraPad = 0;
            HuWinPauseF = 0;
            PlaySound(0xF6);
            espDispOff(cursor);
            switch (choice) {
            case 0:
                mushroomShop_BuyMain();
                break;
            case 1:
                if (TownWinChoiceExec(0xA5, mushroomShop_MesWin) != 0) {
                    Hu3DMotionAttrChange(mushroomShop_RoomObj->model[0], 1, 0);
                    HuPrcSleep(15);
                    omSysExitReq = 1;
                    while (1) {
                        HuPrcVSleep();
                    }
                }
                break;
            }
            if (omSysExitReq != 1) {
                lastMes = -1;
                ShowBasicSprite((u16) cursor);
            }
        }
        if ((button & 0x4000) && choice != 1) {
            PlaySound(0xF8);
            choice = 1;
        }
        if ((s16) HuWinStatGet(mushroomShop_MesWin) == 0) {
            if (button & 0x100) {
                choice++;
                if (choice >= 2) {
                    choice = 0;
                }
            }
            if (button & 0x200) {
                choice--;
                if (choice < 0) {
                    choice = 1;
                }
            }
        }
        if (lastMes != mushroomShop_MenuTbl[choice].mes) {
            townCameraPad = button;
            if (lastMes != -1) {
                PlaySound(0xF5);
            }
            HuWinMesClear(mushroomShop_MesWin);
            HuWinMesColSet(mushroomShop_MesWin, 7);
            LoadStringIntoWindow(mushroomShop_MesWin, mushroomShop_MenuTbl[choice].mes, -1, -1);
        }
        lastMes = mushroomShop_MenuTbl[choice].mes;
        mushroomShop_CameraSet(mushroomShop_MenuTbl[choice].cameraNo);
        Convert3DTo2D(0, &mushroomShop_CursorPosTbl[mushroomShop_MenuTbl[choice].cursorNo], &screen);
        SetBasicSpritePos((u16) cursor, screen.x - 24.0f, screen.y);
        HuPrcVSleep();
    }
}

// Waits until the player leaves, then fades out.
void mushroomShop_ExitWatch(omObjData* obj) {
    if (omSysExitReq != 0) {
        HuAudSeqFadeOut(0x1E);
        WipeColorSet(0xFF, 0xFF, 0xFF);
        InitFadeOut(0, 4);
        obj->func_ptr = &mushroomShop_ExitMain;
    }
}

// Frees everything and goes on when the fade is over.
void mushroomShop_ExitMain(void) {
    if (WipeStatGet() == 0) {
        HuWinAllKill();
        MBSaveGwCommonWrite();
        omOvlReturnEx(1);
    }
}

void mushroomShop_RoomObjInit(omObjData* obj) {
    obj->model[0] = ModelRead(0x90051, 0x2B9);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    obj->func_ptr = &mushroomShop_ExitWatch;
}

void mushroomShop_RoomInit(void) {
    CRot.x = 0.0f;
    CRot.y = 180.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 130.0f;
    Center.z = 800.0f;
    mushroomShop_CameraSet(0);
    Hu3DBGColorSet(0xFF, 0xFF, 0xFF);
    mushroomShop_RoomObj = omAddObj(1, 1, 0, -1, &mushroomShop_RoomObjInit);
}

s16 GWMgBuyCheck(s16 arg0);

// Picks a random minigame the player does not have yet for the Mini-Game Box. Returns 0 if there is none.
u8 mushroomShop_MgBoxMgGet(void) {
    s32 count = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < mushroomShop_MgListTbl[i].num; j++) {
            if (GWMgBuyCheck(mushroomShop_MgListTbl[i].list[j] - 1) == 0) {
                count++;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    count = (rand8() & 0xFF) % count;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < mushroomShop_MgListTbl[i].num; j++) {
            if (GWMgBuyCheck(mushroomShop_MgListTbl[i].list[j] - 1) == 0) {
                if (count == 0) {
                    return mushroomShop_MgListTbl[i].list[j] - 1;
                }
                count--;
            }
        }
    }
    return 0;
}

typedef struct { u8 *unk_00; u8 unk_04; char pad_05[3]; } MgListUnused;

// The Mini-Game Box is for sale once the player has 30 minigames.
s32 mushroomShop_MgBoxHideCheck(void) {
    s32 count = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < mushroomShop_MgListTbl[i].num; j++) {
            count += (s16) GWMgBuyCheck(mushroomShop_MgListTbl[i].list[j] - 1) != 0;
        }
    }
    return count < 30;
}

// For items that are for sale once all eight boards are cleared.
s32 mushroomShop_AllBoardHideCheck(void) {
    s32 i;
    
    for (i = 0; i < 8; i++) {
        if (_CheckFlag(mushroomShop_BoardClearFlagTbl[i]) == 0) {
            return 1;
        }  
    }

    return 0;
}

// For Bowser's Magma Mountain, which is for sale once the first six boards are cleared.
s32 mushroomShop_BoardHideCheck(void) {
    s32 i;
    
    for (i = 0; i < 6; i++) {
        if (_CheckFlag(mushroomShop_BoardClearFlagTbl[i]) == 0) {
            return 1;
        }  
    }
    return 0;
}

// TRUE if the item is for sale and not owned yet.
s32 mushroomShop_ItemSaleCheck(s32 itemNo) {
    if (mushroomShop_ItemTbl[itemNo].hideCheck != NULL && mushroomShop_ItemTbl[itemNo].hideCheck() ) {
        return 0;
    }
    return _CheckFlag(mushroomShop_ItemTbl[itemNo].ownFlag) == 0;
}

// Puts the items on the shelves and hides those that are not for sale.
void mushroomShop_ClerkObjMain(omObjData *obj) {
    s32 i;

    for (i = 0; i < 16; i++) {
        Hu3DModelPosSet(obj->model[i + 1], mushroomShop_ItemTbl[i].pos.x, mushroomShop_ItemTbl[i].pos.y, mushroomShop_ItemTbl[i].pos.z);
        Hu3DModelRotSet(obj->model[i + 1], 0.0f, mushroomShop_ItemTbl[i].pos.w, 0.0f);
        if (mushroomShop_ItemSaleCheck(i) != 0) {
            Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
        } else {
            Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
        }
    }
}

s16 HmfAnimLink(HmfData *model, u16 player, s16 bankNo, u8 *name);
extern s16 mushroomShop_TileAnim[];

// Loads the model of an item for sale.
s16 mushroomShop_ItemModelCreate(s32 itemNo) {
    s16 model = LoadFormFile(mushroomShop_ItemTbl[itemNo].modelFile, 0x2C9);
    void *animData;
    s32 i;

    if (itemNo == 7) {
        Hu3DMotionAttrChange(model, 2, 2);
    } else {
        Hu3DMotionAttrChange(model, 1, 1);
    }
    if (itemNo == 5) {
        Hu3DModelScaleSet(model, 0.8f, 0.8f, 0.8f);
    }
    if (mushroomShop_ItemTbl[itemNo].animFile != 0) {
        animData = DataRead(mushroomShop_ItemTbl[itemNo].animFile);
        mushroomShop_TileAnim[0] = HmfAnimCreate(HmfModelData[model].hmf, animData, 0, "tile01_DEF");
        mushroomShop_TileAnim[1] = HmfAnimLink(HmfModelData[model].hmf, mushroomShop_TileAnim[0], 0, "tile02_DEF");
        mushroomShop_TileAnim[2] = HmfAnimLink(HmfModelData[model].hmf, mushroomShop_TileAnim[0], 0, "tile04_DEF");
        mushroomShop_TileAnim[3] = HmfAnimLink(HmfModelData[model].hmf, mushroomShop_TileAnim[0], 0, "tile06_DEF");
        Hu3DModelRemakeStatic(model);
        DataClose(animData);
        HmfAnimFrameSet(mushroomShop_TileAnim[1], 1);
        HmfAnimFrameSet(mushroomShop_TileAnim[2], 2);
        for (i = 0; i < 4; i++) {
            HmfAnimFlagSet(mushroomShop_TileAnim[i], 1, 1);
        }
    } else {
        for (i = 0; i < 4; i++) {
            mushroomShop_TileAnim[i] = -1;
        }
    }
    return model;
}

// model[0] is the clerk, model[1] to model[16] are the items.
extern omObjData *mushroomShop_ClerkObj;
s32 TownMotionRead(s32 arg0);

// Creates the clerk and the items.
void mushroomShop_ObjInit(void) {
    omObjData *obj;
    s32 i;

    mushroomShop_ClerkObj = obj = omAddObj(1, 17, 3, -1, mushroomShop_ClerkObjMain);
    obj->model[0] = LoadFormFile(0x90053, 0x2B9);
    obj->motion[0] = Hu3DModelMotionGet(obj->model[0]);
    obj->motion[1] = TownMotionRead(0x90054);
    obj->motion[2] = TownMotionRead(0x90055);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->trans.x = -330.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 380.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 90.0f;
    obj->rot.z = 0.0f;
    for (i = 0; i < 16; i++) {
        obj->model[i + 1] = mushroomShop_ItemModelCreate(i);
    }
}

extern s16 mushroomShop_MgNameLineNo[];
extern s16 mushroomShop_MgNameLineLen[];
extern GAMEMES mushroomShop_MgNameGMes;
extern s16 mushroomShop_MgNameSprGrp[];
extern s16 mushroomShop_MgNameSprGrp2[];
s16 HuWinStrLen(u8* arg0);

// Makes big letters of the name of a minigame, one sprite group per line. Returns the number of the last line.
s16 mushroomShop_MgNameCreate(s16 mgNo) {
    u8 *str;
    u8 *start;
    u8 *text;
    s16 lineNo;

    str = HuStrRead(mgNo + 0x325);
    start = str;
    text = start;
    for (lineNo = 0; lineNo < 16; lineNo++) {
        mushroomShop_MgNameSprGrp2[lineNo] = mushroomShop_MgNameSprGrp[lineNo] = -1;
    }
    lineNo = 0;
    while (*text != 0) {
        if (*text == '\n') {
            *text = 0;
            mushroomShop_MgNameLineNo[lineNo] = GMesFontCreate(&mushroomShop_MgNameGMes, start, 0, -1, -1);
            mushroomShop_MgNameLineLen[lineNo] = HuWinStrLen(start);
            lineNo++;
            start = text + 1;
        }
        text++;
    }
    mushroomShop_MgNameLineNo[lineNo] = GMesFontCreate(&mushroomShop_MgNameGMes, start, 0, -1, -1);
    mushroomShop_MgNameLineLen[lineNo] = HuWinStrLen(start);
    HuStrFree(str);
    return lineNo;
}

void GMesSprKill(GAMEMES *arg0);
void espKill(u16 spriteId);
void Hu3DMotionSet(s16 modelId, s16 motion);
void HmfAnimKill2(s16 win);
void GWBoardRecordFlagSet(s16 index, u16 param_2);
void GWMgBuySet(s16 arg0);
void TownMotionWait(s16 arg0);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
TextWindow *HuWinPtrGet(s16 arg0);

// Talk with the clerk: the player chooses an item, sees it on the counter and buys it.
void mushroomShop_BuyMain(void) {
    char text[8];
    Vec pos;
    Vec cameraPos;
    Vec cameraRot;
    Vec2f screen;
    s16 window;
    s16 lineNum;
    u16 cursor;
    s16 cursorAnim;
    s32 itemNo = 0;
    s32 lastItem = -1;
    s32 mes = 0xA6;
    s32 count;
    s32 button;
    s32 lastNo;
    s32 i;
    s32 j;
    s32 k;
    s32 mgNo;
    f32 angle;
    f32 speed;
    f32 scale;
    TextWindow *win;
    omObjData *item;
    omObjData *box;
    omObjData *cloud;

    mushroomShop_CameraSet(2);
    cursorAnim = ((s16 (*)(s32)) InitSprite)(0x85);
    cursor = InitEspriteSlot(cursorAnim, 1, 1);
    espDispOff(cursor);
    espPriSet(cursor, 0xFFFF);
restart:
    Hu3DMotionShiftSet(mushroomShop_ClerkObj->model[0], mushroomShop_ClerkObj->motion[1], 0, 10, 2);
    for (i = 0, count = 0; i < 16; i++) {
        count += _CheckFlag(mushroomShop_ItemTbl[i].ownFlag) == 0;
    }
    if (count == 0) {
        HuWinMesClear(mushroomShop_MesWin);
        LoadStringIntoWindow(mushroomShop_MesWin, (void *) 0xA8, -1, -1);
        while ((s16) HuWinStatGet(mushroomShop_MesWin) != 0) {
            HuPrcVSleep();
        }
        espKill(cursor);
        SprAnimKill(cursorAnim);
        Hu3DMotionShiftSet(mushroomShop_ClerkObj->model[0], mushroomShop_ClerkObj->motion[0], 0, 10, 2);
        return;
    }
    for (i = 0; i < 16; i++) {
        if (mushroomShop_ItemSaleCheck(itemNo) != 0) {
            break;
        }
        itemNo++;
        if (itemNo >= 16) {
            itemNo = 0;
        }
    }
    if (i == 16) {
        HuWinMesClear(mushroomShop_MesWin);
        LoadStringIntoWindow(mushroomShop_MesWin, (void *) 0xA7, -1, -1);
        while ((s16) HuWinStatGet(mushroomShop_MesWin) != 0) {
            HuPrcVSleep();
        }
        espKill(cursor);
        SprAnimKill(cursorAnim);
        Hu3DMotionShiftSet(mushroomShop_ClerkObj->model[0], mushroomShop_ClerkObj->motion[0], 0, 10, 2);
        return;
    }
    // Bowser's Magma Mountain is for sale: the clerk offers it first.
    if (_CheckFlag(0x27) == 0 && mushroomShop_BoardHideCheck() == 0 && mes == 0xA6) {
        HuWinMesClear(mushroomShop_MesWin);
        LoadStringIntoWindow(mushroomShop_MesWin, (void *) 0xBB, -1, -1);
        while ((s16) HuWinStatGet(mushroomShop_MesWin) != 0) {
            HuPrcVSleep();
        }
        itemNo = 14;
    }
    if (TownWinChoiceExec(mes, mushroomShop_MesWin) == 0) {
        espKill(cursor);
        SprAnimKill(cursorAnim);
        Hu3DMotionShiftSet(mushroomShop_ClerkObj->model[0], mushroomShop_ClerkObj->motion[0], 0, 10, 2);
        return;
    }
    HuPrcVSleep();
    window = HuWinCreate(110, 32, 100, 34, 0, 0);
    win = HuWinPtrGet(window);
    win->charTime = 0;
    win->speed = 0;
    lineNum = win->sprGrp;
    ShowBasicSprite(cursor);
    while (1) {
        button = MBSavePadGet();
        if (button & 0x4000) {
            break;
        }
        if (button & 0x100) {
            i = itemNo;
            itemNo++;
            while (((itemNo == 10) | (itemNo == 16)) == 0) {
                if (mushroomShop_ItemSaleCheck(itemNo) != 0) {
                    // Leaves the loop without putting the cursor back; the other direction below does the same.
                    goto right;
                }
                itemNo++;
            }
            itemNo = i;
        }
right:
        if (button & 0x200) {
            i = itemNo;
            itemNo--;
            while (((itemNo == 9) | (itemNo == -1)) == 0) {
                if (mushroomShop_ItemSaleCheck(itemNo) != 0) {
                    goto left;
                }
                itemNo--;
            }
            itemNo = i;
        }
left:
        if (((button & 0x800) != 0) & (itemNo < 10)) {
            lastNo = itemNo;
            if (itemNo == 8 || itemNo == 9) {
                itemNo = 7;
            }
            if (itemNo < 2) {
                itemNo = 2;
            }
            itemNo += 8;
            for (i = 0; i < 6; i++) {
                if (mushroomShop_ItemSaleCheck(itemNo) != 0) {
                    break;
                }
                itemNo++;
                if (itemNo >= 16) {
                    itemNo = 10;
                }
            }
            if (i == 6) {
                itemNo = lastNo;
            }
        }
        if (((button & 0x400) != 0) & (itemNo >= 10)) {
            lastNo = itemNo;
            itemNo -= 8;
            for (i = 0; i < 10; i++) {
                if (mushroomShop_ItemSaleCheck(itemNo) != 0) {
                    break;
                }
                itemNo++;
                if (itemNo >= 10) {
                    itemNo = 0;
                }
            }
            if (i == 10) {
                itemNo = lastNo;
            }
        }
        if (lastItem != itemNo) {
            if (lastItem != -1) {
                PlaySound(0xF5);
            }
            HuWinKill(mushroomShop_MesWin);
            angle = (mushroomShop_ItemTbl[itemNo].pos.w + 180.0f) * 0.017453292519943295;
            cameraPos.x = mushroomShop_ItemTbl[itemNo].pos.x - sinf(angle) * 370.0f;
            cameraPos.y = mushroomShop_ItemTbl[itemNo].pos.y + 120.0f;
            cameraPos.z = mushroomShop_ItemTbl[itemNo].pos.z - cosf(angle) * 370.0f;
            cameraRot.x = 10.0f;
            cameraRot.y = mushroomShop_ItemTbl[itemNo].pos.w + 180.0f;
            cameraRot.z = 0.0f;
            townCameraPos = &cameraPos;
            townCameraRot = &cameraRot;
            mushroomShop_MesWin = TownWinCreate();
            LoadStringIntoWindow(mushroomShop_MesWin, (void *) mushroomShop_ItemTbl[itemNo].explainMes, -1, -1);
            HuWinMesClear(window);
            HuWinInsertMesSet(window, (void *) mushroomShop_ItemTbl[itemNo].nameMes, 0);
            sprintf(text, "%5d", mushroomShop_ItemTbl[itemNo].price);
            HuWinInsertMesSet(window, text, 1);
            LoadStringIntoWindow(window, "\x11\x0A\x20\x29\x78\x12", -1, -1);
        }
        lastItem = itemNo;
        if (button & 0x8000) {
            if (mushroomShop_ItemTbl[itemNo].price > GwCommon.coinNum) {
                PlaySound(0xF9);
                HuPrcVSleep();
                continue;
            }
            PlaySound(0xF6);
            HuWinKill(mushroomShop_MesWin);
            SprPosSet(lineNum, 0, 320, win->y);
            espDispOff(cursor);
            mushroomShop_CameraSet(2);
            HuPrcSleep(50);
            item = omAddObj(1, 1, 0, -1, NULL);
            item->model[0] = mushroomShop_ItemModelCreate(itemNo);
            item->trans.x = -240.0f;
            item->trans.y = 66.0f;
            item->trans.z = 240.0f;
            if (itemNo == 5) {
                item->scale.x = item->scale.y = item->scale.z = 0.42f;
            } else {
                item->scale.x = item->scale.y = item->scale.z = 0.6f;
            }
            item->rot.x = 0.0f;
            item->rot.y = 90.0f;
            item->rot.z = 0.0f;
            speed = 320.0f;
            for (i = 0; i < 10; i++) {
                speed -= 14.0f;
                SprPosSet(lineNum, 0, speed, 24);
                item->trans.z += 10.0f;
                HuPrcVSleep();
            }
            mushroomShop_MesWin = TownWinCreate();
            sprintf(text, "%d", mushroomShop_ItemTbl[itemNo].price);
            HuWinInsertMesSet(mushroomShop_MesWin, text, 0);
            if (TownWinChoiceExec(0xA9, mushroomShop_MesWin) != 0) {
                HuWinKill(window);
                HuWinKill(mushroomShop_MesWin);
                GwCommon.coinNum -= mushroomShop_ItemTbl[itemNo].price;
                switch (mushroomShop_ItemTbl[itemNo].nameMes) {
                    // Mini-Game Box: a small ball jumps out and a cloud with the name of the new minigame appears.
                    case 0x92:
                        Hu3DMotionAttrChange(item->model[0], 1, 0);
                        HuPrcSleep(10);
                        PlaySound(9);
                        HuPrcSleep(40);
                        box = omAddObj(1, 1, 0, -1, NULL);
                        box->model[0] = LoadFormFile(0x9002A, 0x2B9);
                        Hu3DMotionAttrChange(box->model[0], 1, 1);
                        box->trans.x = item->trans.x + 10.0f;
                        box->trans.y = item->trans.y + 4.87f + 15.0f;
                        box->trans.z = item->trans.z;
                        box->rot.y = 90.0f;
                        box->scale.x = box->scale.y = box->scale.z = 0.2f;
                        PlaySound(12);
                        for (i = 0; i < 5; i++) {
                            box->trans.y -= 3.0f;
                            HuPrcVSleep();
                        }
                        speed = 3.0f;
                        for (i = 0; i < 10; i++) {
                            box->trans.x += 3.0f;
                            speed -= 0.5f;
                            box->trans.y += speed;
                            if (box->trans.y < item->trans.y + 4.87f) {
                                box->trans.y = item->trans.y + 4.87f;
                                speed -= speed * 0.6f;
                            }
                            HuPrcVSleep();
                        }
                        Hu3DMotionAttrChange(box->model[0], 1, 0);
                        cloud = omAddObj(1, 1, 0, -1, NULL);
                        cloud->model[0] = LoadFormFile(0x90006, 0x2B9);
                        Hu3DMotionAttrChange(cloud->model[0], 2, 2);
                        cloud->trans.x = box->trans.x;
                        cloud->trans.y = box->trans.y;
                        cloud->trans.z = box->trans.z;
                        cloud->rot.y = 270.0f;
                        scale = 0.05f;
                        cloud->scale.x = cloud->scale.y = cloud->scale.z = scale * 0.25f;
                        HuPrcSleep(10);
                        PlaySound(13);
                        HuPrcSleep(10);
                        mgNo = mushroomShop_MgBoxMgGet();
                        GWMgBuySet(mgNo);
                        lineNum = mushroomShop_MgNameCreate(mgNo);
                        PlaySound(17);
                        for (i = 0; i < 20; i++) {
                            cloud->scale.x = cloud->scale.y = cloud->scale.z = scale * 0.25f;
                            cloud->trans.y += 3.0f;
                            cloud->trans.z += 0.25f;
                            pos.x = cloud->trans.x;
                            pos.y = cloud->trans.y;
                            pos.z = cloud->trans.z;
                            Convert3DTo2D(0, &pos, &screen);
                            for (j = 0; j < lineNum + 1; j++) {
                                SprPosSet(mushroomShop_MgNameSprGrp[mushroomShop_MgNameLineNo[j]], 0, screen.x, (j * 16 - lineNum * 8) * scale + screen.y);
                                for (k = 0; k < mushroomShop_MgNameLineLen[j]; k++) {
                                    SprScaleSet(mushroomShop_MgNameSprGrp[mushroomShop_MgNameLineNo[j]], k + 1, scale, scale);
                                }
                            }
                            scale += 0.05f;
                            HuPrcVSleep();
                        }
                        while (!(MBSavePadGet() & 0x8000)) {
                            HuPrcVSleep();
                        }
                        PlaySound(70);
                        for (i = 0; i < 20; i++) {
                            cloud->scale.x = cloud->scale.y = cloud->scale.z = scale * 0.25f;
                            cloud->trans.y -= 3.0f;
                            cloud->trans.z -= 0.25f;
                            pos.x = cloud->trans.x;
                            pos.y = cloud->trans.y;
                            pos.z = cloud->trans.z;
                            Convert3DTo2D(0, &pos, &screen);
                            for (j = 0; j < lineNum + 1; j++) {
                                SprPosSet(mushroomShop_MgNameSprGrp[mushroomShop_MgNameLineNo[j]], 0, screen.x, (j * 16 - lineNum * 8) * scale + screen.y);
                                for (k = 0; k < mushroomShop_MgNameLineLen[j]; k++) {
                                    SprScaleSet(mushroomShop_MgNameSprGrp[mushroomShop_MgNameLineNo[j]], k + 1, scale, scale);
                                }
                            }
                            scale -= 0.05f;
                            HuPrcVSleep();
                        }
                        GMesSprKill(&mushroomShop_MgNameGMes);
                        Hu3DMotionAttrChange(box->model[0], 1, 4);
                        PlaySound(15);
                        for (i = 0; i < 12; i++) {
                            item->trans.z -= 10.0f;
                            HuPrcVSleep();
                        }
                        HuPrcSleep(30);
                        Hu3DModelKill(cloud->model[0]);
                        omDelObj(cloud);
                        speed = 6.0f;
                        for (i = 0; i < 12; i++) {
                            box->trans.x += 10.0f;
                            box->trans.y += speed;
                            box->trans.z += 3.0f;
                            speed -= 2.0f;
                            HuPrcVSleep();
                        }
                        Hu3DModelKill(box->model[0]);
                        omDelObj(box);
                        break;
                    // Bowser's Magma Mountain, a new board.
                    case 0x93:
                        GWBoardRecordFlagSet(6, 0x8000);
                    default:
                        SetBoardFeatureFlag(mushroomShop_ItemTbl[itemNo].ownFlag);
                        speed = 6.0f;
                        for (i = 0; i < 12; i++) {
                            item->trans.x += 10.0f;
                            item->trans.y += speed;
                            item->trans.z += 3.0f;
                            speed -= 2.0f;
                            HuPrcVSleep();
                        }
                        break;
                }
                omVibrate(0, 10, 0, 10);
                for (i = 0; i < 4; i++) {
                    if (mushroomShop_TileAnim[i] != -1) {
                        HmfAnimKill2(mushroomShop_TileAnim[i]);
                    }
                }
                lastItem = -1;
                Hu3DModelKill(item->model[0]);
                omDelObj(item);
                mes = 0xAA;
                Hu3DMotionShiftSet(mushroomShop_ClerkObj->model[0], mushroomShop_ClerkObj->motion[2], 0, 10, 1);
                HuPrcSleep(5);
                Hu3DMotionSet(mushroomShop_ClerkObj->model[0], mushroomShop_ClerkObj->motion[2]);
                TownMotionWait(mushroomShop_ClerkObj->model[0]);
                mushroomShop_MesWin = TownWinCreate();
                // Goes back to the start of the menu.
                goto restart;
            }
            for (i = 0; i < 11; i++) {
                item->trans.z -= 10.0f;
                HuPrcVSleep();
            }
            HuPrcSleep(10);
            SprPosSet(lineNum, 0, win->x, win->y);
            for (i = 0; i < 4; i++) {
                if (mushroomShop_TileAnim[i] != -1) {
                    HmfAnimKill2(mushroomShop_TileAnim[i]);
                }
            }
            lastItem = -1;
            Hu3DModelKill(item->model[0]);
            omDelObj(item);
            ShowBasicSprite(cursor);
        }
        pos.x = mushroomShop_ItemTbl[itemNo].pos.x;
        pos.y = mushroomShop_ItemTbl[itemNo].pos.y;
        pos.z = mushroomShop_ItemTbl[itemNo].pos.z;
        Convert3DTo2D(0, &pos, &screen);
        SetBasicSpritePos(cursor, screen.x - 32.0f, screen.y - 48.0f);
        HuPrcVSleep();
    }
    PlaySound(0xF8);
    Hu3DMotionShiftSet(mushroomShop_ClerkObj->model[0], mushroomShop_ClerkObj->motion[0], 0, 10, 2);
    HuWinKill(window);
    espKill(cursor);
    SprAnimKill(cursorAnim);
}
