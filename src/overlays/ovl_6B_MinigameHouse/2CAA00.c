// Minigame House: buy minigames, play the ones that were found, wind up the flying toy, and the pipe to Mini-Game
// Stadium.
// The game comes back here after each minigame that was started from this house.

#include "engine/esprite.h"
#include "common.h"

typedef struct { s32 unk_00; s32 unk_04; s32 unk_08; } S12;
// One choice in the house. Its index is the choice: 0 buy, 1 pipe, 2 leave, 3 flying toy, 4 play.
typedef struct { s8 cursorPosNo; s8 cameraNo; char pad_02[2]; s32 mess; } MenuItem;
// One page of the minigame book.
typedef struct { s32 mess; u8 *mgTbl; u8 start; u8 end; } PageData;
typedef struct { u8 *mgTbl; u8 num; } MgTypeData;
extern u8 mbMgCallHouse4PTbl[];
extern u8 mbMgCallHouse1vs3Tbl[];
extern u8 mbMgCallHouse2vs2Tbl[];
extern u8 mbMgCallHouse1PTbl[];

// x, y and z as the bits of floats. The index also reaches into the two tables below.
S12 minigameHouse_CameraPosTbl[] = {
    { 0, 0x42F00000, 0x43AF0000 },
    { 0, 0x42DC0000, 0x43960000 },
    { 0, 0x42DC0000, 0x43020000 },
    { 0xC1500000, 0x43200000, 0xC29A0000 },
    { 0xC20C0000, 0x42B40000, 0xC2340000 }
};

Vec3f minigameHouse_FlyCameraPos = { 0.0f, 110.0f, 130.0f };

// Goes on from CameraPosTbl: the entries from 6.
s32 minigameHouse_CameraPosTbl2[] = {
    0xC29A0000, 0x42F00000, 0x42DC0000, 0x42C80000, 0x42F00000, 0x43348000, 0x43390000, 0x43E10000,
    0xC3738000, 0xC1A40000, 0x43200000, 0xC29A0000
};

// x, y and z as the bits of floats.
S12 minigameHouse_CameraRotTbl[] = {
    { 0x40800000, 0x4334028F, 0 },
    { 0, 0, 0 },
    { 0, 0x43340000, 0 },
    { 0x42B40000, 0x43340000, 0 },
    { 0, 0x43340000, 0 },
    { 0x40800000, 0x43938000, 0 },
    { 0x41100000, 0x439D8000, 0 },
    { 0x41100000, 0x432A0000, 0 },
    { 0x42B40000, 0x432A0000, 0 },
    { 0x42B40000, 0x43340000, 0 }
};

Vec minigameHouse_CursorPosTbl[] = {
    { 0.0f, 140.0f, -170.0f },
    { -25.0f, 85.0f, -85.0f },
    { 0.0f, 140.0f, 610.0f },
    { -170.0f, 80.0f, 200.0f },
    { 185.0f, 80.0f, -243.5f }
};

MenuItem minigameHouse_MenuTbl[] = {
    { 0, 0, { 0, 0 }, 58 },
    { 4, 0, { 0, 0 }, 130 },
    { 2, 1, { 0, 0 }, 60 },
    { 3, 5, { 0, 0 }, 112 },
    { 1, 0, { 0, 0 }, 59 }
};

// 1 = play a minigame, 2 = Mini-Game Stadium, 0 = back to the map.
s32 minigameHouse_ExitMode = 0;
s32 minigameHouse_EffTime = 0;

// File of the picture for each minigame.
s32 minigameHouse_MgPictureTbl[] = {
    0xB001E, 0xB001F, 0xB0020, 0xB0021, 0xB0022, 0xB0023, 0xB0042, 0xB0025, 0xB0042, 0xB0026,
    0xB0027, 0xB0028, 0xB0029, 0xB002A, 0xB002B, 0xB002C, 0xB002D, 0xB002E, 0xB002F, 0xB0030,
    0xB0031, 0xB0032, 0xB0033, 0xB0034, 0xB0035, 0xB0036, 0xB0037, 0xB0051, 0xB0039, 0xB003A,
    0xB003B, 0xB003C, 0xB003D, 0xB003E, 0xB003F, 0xB0040, 0xB0052, 0xB0042, 0xB0043, 0xB0044,
    0xB0045, 0xB0046, 0xB0047, 0xB0048, 0xB0049, 0xB004A, 0xB004B, 0xB004C, 0xB001D, 0xB004D,
    0xB004E, 0xB004F, 0xB0050, 0xB0053, 0xB0041, 0xB0038
};

f32 minigameHouse_TexScrollPos = 0.0f;

// Price of each minigame in coins.
u16 minigameHouse_MgPriceTbl[] = {
    50, 0, 200, 150, 250, 200, 450, 300, 500, 350, 100, 100, 150, 150, 400, 200, 400, 350, 50, 400,
    50, 50, 200, 300, 450, 100, 50, 0, 400, 200, 250, 250, 200, 300, 250, 350, 0, 450, 350, 150, 250,
    50, 300, 250, 400, 400, 300, 200, 0, 300, 100, 150, 50, 0, 50, 450
};

PageData minigameHouse_PageTbl[] = {
    { 70, mbMgCallHouse4PTbl, 0, 10 },
    { 70, mbMgCallHouse4PTbl, 10, 20 },
    { 70, mbMgCallHouse4PTbl, 20, 25 },
    { 69, mbMgCallHouse1vs3Tbl, 0, 10 },
    { 68, mbMgCallHouse2vs2Tbl, 0, 5 },
    { 67, mbMgCallHouse1PTbl, 0, 10 },
    { 67, mbMgCallHouse1PTbl, 10, 13 }
};

// The minigames by type: 4 players, 1 vs. 3, 2 vs. 2, 1 player.
MgTypeData minigameHouse_MgTypeTbl[] = {
    { mbMgCallHouse4PTbl, 25 },
    { mbMgCallHouse1vs3Tbl, 10 },
    { mbMgCallHouse2vs2Tbl, 5 },
    { mbMgCallHouse1PTbl, 10 }
};

Vec minigameHouse_FigurePosTbl[] = {
    { -15.0f, 75.1f, -78.0f },
    { 1.5f, 75.1f, -73.0f },
    { 18.0f, 75.1f, -78.0f },
    { -15.0f, 75.1f, -58.0f },
    { 1.5f, 75.1f, -53.0f },
    { 18.0f, 75.1f, -58.0f }
};

Vec minigameHouse_FigureGoalTbl[] = {
    { -48.0f, 75.1f, -55.0f },
    { -40.0f, 75.1f, -55.0f },
    { -32.0f, 75.1f, -55.0f },
    { -24.0f, 75.1f, -55.0f }
};

s32 minigameHouse_FigureNum = 0;
u8 minigameHouse_Group2Vs2Tbl[][4] = { { 0, 0, 1, 1 }, { 0, 1, 0, 1 }, { 0, 1, 1, 0 } };
u8 minigameHouse_Group1Vs3Tbl[][4] = { { 0, 1, 1, 1 }, { 1, 0, 1, 1 }, { 1, 1, 0, 1 }, { 1, 1, 1, 0 } };

char *strcpy(char *dst, const char *src);
void hvqMpsInit1(void);
s32 TownMotionRead(s32 arg0);
void MBSprSetInit(void);
void GMesSprKill(GAMEMES* arg0);

extern s8 houseMgReturnF;
extern u8 houseMgResult;
extern s16 minigameHouse_MessWin;
extern Process *minigameHouse_MainProcess;
extern omObjData *minigameHouse_FigureObj[];
extern s16 minigameHouse_ArrowAnim;
extern s16 minigameHouse_ArrowSpriteR;
extern s16 minigameHouse_CursorAnim;
extern u16 minigameHouse_CursorSprite[];
extern s32 minigameHouse_PadNum;
extern GAMEMES minigameHouse_CoinMes;
extern s16 minigameHouse_CoinAnim;
extern u16 minigameHouse_CoinSprite;
extern s32 minigameHouse_EffNo;
extern u16 *minigameHouse_PictureBuf;
void minigameHouse_CoinDispMain(void);
void minigameHouse_Main(void);
void minigameHouse_FigureInit(omObjData *arg0);
void minigameHouse_StageInit(void);
void minigameHouse_ObjInit(void);

extern s16 townCameraPad;
extern u16 minigameHouse_ArrowSprite[];
extern s16 minigameHouse_CoinMesNo;
extern s16 minigameHouse_CoinMesGrpId[];
// Starts the overlay: sets up the systems and creates the objects.
void minigameHouse_OvlEntry(void) {
    s32 i;
    s32 music;

    InitCameras(1);
    omInitObjMan(32, 8);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, TownCameraMain), 0xA0);
    townCameraPad = 0;
    HuWinInit();
    MBEffSlotInit();
    minigameHouse_EffNo = MBEffSlotCreate(43, 32);
    MBEffSlotScaleSet(minigameHouse_EffNo, 1.0f, 1.0f, 1.0f);
    hvqMpsInit1();
    minigameHouse_PictureBuf = HuMemAllocTag(0x1040, 31000);
    MBSprSetInit();
    minigameHouse_StageInit();
    minigameHouse_ObjInit();
    minigameHouse_ArrowAnim = InitSprite(0x9004B);
    for (i = 0; i < 2; i++) {
        minigameHouse_ArrowSprite[i] = InitEspriteSlot(minigameHouse_ArrowAnim, 0, 1);
        espDispOff(minigameHouse_ArrowSprite[i]);
        espPriSet(minigameHouse_ArrowSprite[i], 0xFFF0);
    }
    SprAttrSet(espData[minigameHouse_ArrowSpriteR].sprGrp, 0, 1);
    minigameHouse_CursorAnim = InitSprite(0x90024);
    for (i = 0; i < 4; i++) {
        minigameHouse_CursorSprite[i] = InitEspriteSlot(minigameHouse_CursorAnim, 0, 1);
        espDispOff(minigameHouse_CursorSprite[i]);
        espPriSet(minigameHouse_CursorSprite[i], 0xFFF0);
    }
    GMesPreload("\x82\x4F\x82\x60", 0); // "０Ａ"
    minigameHouse_CoinAnim = InitSprite(0xA0013);
    minigameHouse_CoinSprite = InitEspriteSlot(minigameHouse_CoinAnim, 0, 1);
    SetBasicSpriteSize(minigameHouse_CoinSprite, 0.5f, 0.5f);
    SetBasicSpritePos(minigameHouse_CoinSprite, 32, 24);
    minigameHouse_CoinMesNo = GMesFontCreate(&minigameHouse_CoinMes, "00000", 0, -1, -1);
    omAddObj(1, 0, 0, -1, minigameHouse_CoinDispMain);
    SprPosSet(minigameHouse_CoinMesGrpId[minigameHouse_CoinMesNo], 0, 76, 24);
    for (i = 0; i < 6; i++) {
        minigameHouse_FigureObj[i] = omAddObj(1, 1, 1, -1, minigameHouse_FigureInit);
    }
    minigameHouse_MainProcess = omAddPrcObj(minigameHouse_Main, 10, 0, 0);
    SetFadeInTypeAndTime(255, 8);
    minigameHouse_PadNum = TownInit();
    if (minigameHouse_PadNum == 0) {
        minigameHouse_PadNum = 1;
    }
    if (houseMgReturnF == 0) {
        minigameHouse_MessWin = TownWinCreate();
    }
    music = 7;
    if (houseMgReturnF == 1 && !(houseMgResult & 0x80)) {
        music = 19;
    }
    PlayMusic(music);
}

extern Vec3f* townCameraPos;
extern Vec3f* townCameraRot;

void minigameHouse_CameraSet(s32 no) {
    townCameraPos = &minigameHouse_CameraPosTbl[no];
    townCameraRot = &minigameHouse_CameraRotTbl[no];
}

void minigameHouse_ArrowOn(void) {
    ShowBasicSprite(minigameHouse_ArrowSprite[0]);
    ShowBasicSprite(minigameHouse_ArrowSprite[1]);
}

void minigameHouse_ArrowOff(void) {
    espDispOff(minigameHouse_ArrowSprite[0]);
    espDispOff(minigameHouse_ArrowSprite[1]);
}

extern u32 nnRetraceCount;
// Puts the two arrows left and right of a text of that length.
void minigameHouse_ArrowPosSet(s16 letterNum, s32 x, s16 y) {
    SetBasicSpritePos(minigameHouse_ArrowSprite[0], x - ((nnRetraceCount & 0xC) >> 2) - 8, y);
    SetBasicSpritePos(minigameHouse_ArrowSprite[1], x + ((nnRetraceCount & 0xC) >> 2) + 8 + letterNum * 11, y);
}

extern s16 D_800F3B74;

void minigameHouse_CoinDispMain(void) {
    s32 divisor = 10000;
    s32 coins = GwCommon.coinNum;
    s32 i;

    for (i = 1; i < 6; i++) {
        SprAnimSet(minigameHouse_CoinMesGrpId[minigameHouse_CoinMesNo], i, D_800F3B74, coins / divisor);
        coins %= divisor;
        divisor /= 10;
    }
}

void minigameHouse_FlyMain(void);
void minigameHouse_BuyMain(void);
void minigameHouse_PlayMain(void);
s32 TownWinChoiceExec(void *arg0, s16 arg1);
u16 MBSavePadGet(void);
void minigameHouse_StadiumEnter(void);

extern void *minigameHouse_RoomObj;
// Main process: choosing what to do in the house.
void minigameHouse_Main(void) {
    Vec2f pos;
    s32 messPrev = -1;
    s32 choice = 0;
    s32 cameraPrev = 0;
    u16 cursor;
    u16 button;

    if (houseMgReturnF != 0) {
        cameraPrev = -1;
        minigameHouse_PlayMain();
        townCameraPad = 0;
        choice = 4;
        HuPrcVSleep();
    }
    cursor = InitEspriteSlot((s16) InitSprite(0x85), 1, 1);
    ShowBasicSprite(cursor);
    espPriSet(cursor, 0xFFF0);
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
                    minigameHouse_BuyMain();
                    break;
                case 1:
                    minigameHouse_StadiumEnter();
                    break;
                case 4:
                    minigameHouse_PlayMain();
                    break;
                case 3:
                    minigameHouse_FlyMain();
                    break;
                case 2:
                    if (TownWinChoiceExec(0x3D, minigameHouse_MessWin) != 0) {
                        Hu3DMotionAttrChange(((omObjData *) minigameHouse_RoomObj)->model[0], 1, 0);
                        HuPrcSleep(15);
                        omSysExitReq = 1;
                        while (1) {
                            HuPrcVSleep();
                        }
                    }
                    break;
            }
            if (omSysExitReq != 1) {
                messPrev = -1;
                cameraPrev = -1;
                ShowBasicSprite(cursor);
            }
        }
        // B goes to the exit.
        if (((button & 0x4000) != 0) & (choice != 2)) {
            PlaySound(0xF8);
            choice = 2;
        }
        if (HuWinStatGet(minigameHouse_MessWin) == 0) {
            if (button & 0x900) {
                choice++;
                if (choice == 3) {
                    // The flying toy can only be chosen when it was bought.
                    choice += _CheckFlag(0x1F) == 0;
                }
                if (choice >= 5) {
                    choice = 0;
                }
            }
            if (button & 0x600) {
                choice--;
                if (choice == 3) {
                    choice -= _CheckFlag(0x1F) == 0;
                }
                if (choice < 0) {
                    choice = 4;
                }
            }
        }
        if (messPrev != minigameHouse_MenuTbl[choice].mess) {
            if (messPrev != -1) {
                PlaySound(0xF5);
            }
            HuWinMesClear(minigameHouse_MessWin);
            HuWinMesColSet(minigameHouse_MessWin, 7);
            LoadStringIntoWindow(minigameHouse_MessWin, minigameHouse_MenuTbl[choice].mess, -1, -1);
        }
        messPrev = minigameHouse_MenuTbl[choice].mess;
        if (cameraPrev != minigameHouse_MenuTbl[choice].cameraNo) {
            minigameHouse_CameraSet(minigameHouse_MenuTbl[choice].cameraNo);
            townCameraPad = button;
        }
        cameraPrev = minigameHouse_MenuTbl[choice].cameraNo;
        Convert3DTo2D(0, &minigameHouse_CursorPosTbl[minigameHouse_MenuTbl[choice].cursorPosNo], &pos);
        SetBasicSpritePos(cursor, pos.x - 24.0f, pos.y);
        if ((minigameHouse_EffTime & 0x3F) == 0) {
            MBEffSlotStart(minigameHouse_EffNo, -35.5f, 90.0f, -60.0f, 4);
        }
        minigameHouse_EffTime++;
        HuPrcVSleep();
    }
}

void minigameHouse_ExitMain(void);
void minigameHouse_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0 || minigameHouse_ExitMode != 0) {
        HuAudSeqFadeOut(0x1E);
        if (minigameHouse_ExitMode == 2) {
            WipeColorSet(0, 0, 0);
        } else {
            WipeColorSet(0xFF, 0xFF, 0xFF);
        }
        InitFadeOut(0, 4);
        obj->func_ptr = minigameHouse_ExitMain;
    }
}

void MBSprSetCloseAll(void);

// Saves the game, then goes to the minigame instructions, to Mini-Game Stadium or back to the map.
void minigameHouse_ExitMain(void) {
    if (WipeStatGet() == 0) {
        MBSprSetCloseAll();
        HuWinAllKill();
        ClearBoardFeatureFlag(FLAG_HOUSE);
        MBSaveGwCommonWrite();
        switch (minigameHouse_ExitMode) {
        case 1:
            SetBoardFeatureFlag(FLAG_HOUSE);
            omOvlCallEx(0x6F, 0, 0x94);
            return;
        case 2:
            ClearBoardFeatureFlag(FLAG_HOUSE_RESULT);
            GwSystem.curBoardIndex = 9;
            omOvlCallEx(0x6A, 3, 0x91);
            return;
        default:
            ClearBoardFeatureFlag(FLAG_HOUSE_RESULT);
            omOvlReturnEx(1);
            break;
        }
    }
}

// Asks, then the view turns and falls down the pipe.
void minigameHouse_StadiumEnter(void) {
    Vec center;
    Vec rot;
    s32 i;

    minigameHouse_CameraSet(7);
    if (TownWinChoiceExec(0x83, minigameHouse_MessWin) != 0) {
        minigameHouse_CameraSet(8);
        HuPrcSleep(30);
        HuWinKill(minigameHouse_MessWin);
        rot.x = CRot.x;
        rot.y = CRot.y;
        rot.z = CRot.z;
        center.x = Center.x;
        center.y = Center.y;
        center.z = Center.z;
        PlaySound(0);
        for (i = 0; i < 40; i++) {
            center.y -= 10.0f;
            rot.y += 5.0f;
            townCameraPos = &center;
            townCameraRot = &rot;
            HuPrcVSleep();
        }
        minigameHouse_ExitMode = 2;
        while (1) {
            HuPrcVSleep();
        }
    }
}

extern u16 *minigameHouse_PictureImage;
void hvqMpsDecode1(void* code, u16* outbuf, u32 outbufWidth, u16* workbuf);

void minigameHouse_TvPictureSet(s16 mgNo) {
    void *data = DataRead(minigameHouse_MgPictureTbl[mgNo]);

    hvqMpsDecode1(data, minigameHouse_PictureImage, 160, minigameHouse_PictureBuf);
    DataClose(data);
}

void HuGfxLoadTile(Gfx** arg0, s32 timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);

// Builds a display list that shows the picture of a minigame on the screen of the television.
void minigameHouse_TvInit(s16 modelId, s16 mgNo) {
    Gfx *gfx;
    void *data;
    s16 width;
    s16 height;
    HmfData *hmf;
    HmfObjData *mesh;
    Vtx *vtx;
    s16 objNo;
    Vtx *vtxStart;
    s16 i;
    s16 j;
    s16 index;
    f32 minX;
    f32 minY;
    f32 maxX;
    f32 maxY;
    f32 sizeX;
    f32 sizeY;
    f32 left;
    f32 top;
    f32 x;
    f32 y;

    data = DataRead(minigameHouse_MgPictureTbl[mgNo]);
    width = 160;
    height = 128;
    minigameHouse_PictureImage = HuMemAllocTag(0xA000, 31000);
    hvqMpsDecode1(data, minigameHouse_PictureImage, 160, minigameHouse_PictureBuf);
    DataClose(data);
    hmf = HmfModelData[modelId].hmf;
    objNo = 0;
    mesh = &hmf->objs[objNo];
    vtx = HuMemAllocTag(0x500, 31000);
    hmf->dispList[objNo] = gfx = HuMemAllocTag(0x1000, 31000);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
    gSPClearGeometryMode(gfx++, G_LIGHTING);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    maxX = maxY = -100000.0f;
    minX = minY = 100000.0f;
    for (i = 0; i < (s16) mesh->faceNum; i++) {
        for (j = 0; j < mesh->faces[i].vtxNum; j++) {
            index = mesh->faces[i].vtxNo[j];
            if (hmf->srcVtx[index].x < minX) {
                minX = hmf->srcVtx[index].x;
            }
            if (hmf->srcVtx[index].x > maxX) {
                maxX = hmf->srcVtx[index].x;
            }
            if (hmf->srcVtx[index].y < minY) {
                minY = hmf->srcVtx[index].y;
            }
            if (hmf->srcVtx[index].y > maxY) {
                maxY = hmf->srcVtx[index].y;
            }
        }
    }
    sizeX = maxX - minX;
    sizeY = maxY - minY;
    left = minX;
    top = minY;
    for (i = 0; i < (s16) mesh->faceNum; i++) {
        vtxStart = vtx;
        maxX = maxY = -100000.0f;
        minX = minY = 100000.0f;
        for (j = 0; j < mesh->faces[i].vtxNum; j++) {
            index = mesh->faces[i].vtxNo[j];
            x = vtx->n.ob[0] = hmf->srcVtx[index].x;
            y = vtx->n.ob[1] = hmf->srcVtx[index].y;
            vtx->n.ob[2] = hmf->srcVtx[index].z;
            if (x < minX) {
                minX = x;
            }
            if (x > maxX) {
                maxX = x;
            }
            if (y < minY) {
                minY = y;
            }
            if (y > maxY) {
                maxY = y;
            }
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
            x = width * ((x - left) / sizeX);
            y = height * ((-y - top) / sizeY);
            vtx->n.tc[0] = x * 32.0f;
            vtx->n.tc[1] = y * 32.0f;
            vtx->n.a = 255;
            vtx++;
        }
        minX = (minX - left) / sizeX * width;
        maxX = (maxX - left) / sizeX * width;
        minY = height - (minY - top) / sizeY * height;
        maxY = height - (maxY - top) / sizeY * height;
        y = maxY;
        maxY = minY;
        minY = y;
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        HuGfxLoadTile(&gfx, minigameHouse_PictureImage, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, height, (u32) minX, (u32) minY, (u32) maxX, (u32) maxY, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPVertex(gfx++, vtxStart, mesh->faces[i].vtxNum, 0);
        if (mesh->faces[i].vtxNum == 3) {
            gSP1Triangle(gfx++, 0, 1, 2, 0);
        } else {
            gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
        }
    }
    gSPEndDisplayList(gfx++);
}

typedef struct {
    /* 0x00 */ s16 room;
    /* 0x02 */ u16 room2;
} RoomModel;

void minigameHouse_RoomInit(omObjData *obj) {
    ((RoomModel *) obj->model)->room = ModelRead(0x90045, 0x2D9);
    Hu3DMotionAttrChange(((RoomModel *) obj->model)->room, 1, 1);
    ((RoomModel *) obj->model)->room2 = ModelRead(0x90043, 0x202B9);
    Hu3DModelPosSet((s16) ((RoomModel *) obj->model)->room2, -17.0f, 0.0f, 0.0f);
    Hu3DMotionAttrChange((s16) ((RoomModel *) obj->model)->room2, 1, 1);
    obj->func_ptr = minigameHouse_ExitWatch;
}

// Sets up the camera and the background color.
void minigameHouse_StageInit(void) {
    CRot.x = 0.0f;
    CRot.y = 180.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 110.0f;
    Center.z = 700.0f;
    gCameraList->near = 10.0f;
    if (houseMgReturnF != 0) {
        minigameHouse_CameraSet(4);
    } else {
        minigameHouse_CameraSet(0);
    }
    Hu3DBGColorSet(0xFF, 0xFF, 0xFF);
    minigameHouse_RoomObj = omAddObj(0x2710, 2, 0, -1, minigameHouse_RoomInit);
}

typedef struct { char pad_00[0x11]; s8 choice; } BookWin;
// Minigame number + 1 of each line on the page, 0 = not found yet.
extern u8 minigameHouse_PageMgTbl[];
void Hu3DModelObjTexScrollSet(s16 arg0, f32 arg1, f32 arg2, u16 arg3, u16 arg4, char* arg5, u8 arg6);

// Turns the television to the camera and shows the minigame that is chosen on the page.
void minigameHouse_TvMain(omObjData *obj) {
    BookWin *window;
    f32 angle;

    Hu3DModelObjTexScrollSet(obj->model[0], minigameHouse_TexScrollPos, 0.0f, 0x40, 0x40, "36t_002", 0);
    minigameHouse_TexScrollPos += 0.5f;
    if (minigameHouse_TexScrollPos > 64.0f) {
        minigameHouse_TexScrollPos -= 64.0f;
    }
    angle = atan2df(obj->trans.y + 20.0f - Center.y, obj->trans.z - Center.z);
    Hu3DModelRotSet(obj->model[1], 180.0f - angle, 0.0f, 0.0f);
    window = obj->data;
    if (window != NULL) {
        if ((s8) obj->work[0] != window->choice) {
            if (minigameHouse_PageMgTbl[window->choice] != 0) {
                Hu3DModelAttrChange(obj->model[1], 4, 0);
                minigameHouse_TvPictureSet(minigameHouse_PageMgTbl[window->choice] - 1);
            } else {
                Hu3DModelAttrChange(obj->model[1], 4, 4);
            }
        }
        obj->work[0] = window->choice;
    }
}

// Now and then the model stretches, either once or twice.
void minigameHouse_StretchMain(omObjData *obj) {

    obj->work[0]++;
    if (obj->work[0] > 90) {
        obj->work[0] = 0;
        obj->work[1] = 12;
        obj->work[2] = rand8() & 1;
    }
    if (obj->work[1] != 0) {
        obj->work[1]--;
        if (obj->work[2] != 0) {
            if (obj->work[1] < 6) {
                obj->scale.y = obj->work[1] * 0.02f + 1.0f;
            } else {
                obj->scale.y = (12 - obj->work[1]) * 0.02f + 1.0f;
            }
        } else {
            u8 step = obj->work[1] % 6;

            if (step < 3) {
                obj->scale.y = step * 0.04f + 1.0f;
            } else {
                obj->scale.y = (6 - step) * 0.04f + 1.0f;
            }
        }
    } else {
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    }
}

extern omObjData *minigameHouse_NokoObj;
// The page of the book that turns.
extern omObjData *minigameHouse_PageObj;
extern omObjData *minigameHouse_TvObj;
// The flying toy.
extern omObjData *minigameHouse_FlyObj;

// Loads the models of the house.
void minigameHouse_ObjInit(void) {
    omObjData *obj;

    minigameHouse_NokoObj = obj = omAddObj(1, 1, 3, -1, NULL);
    obj->model[0] = LoadFormFile(0x90048, 0x202B9);
    obj->motion[0] = Hu3DModelMotionGet(obj->model[0]);
    obj->motion[1] = TownMotionRead(0x90049);
    obj->motion[2] = TownMotionRead(0x9004A);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -180.0f;
    minigameHouse_PageObj = obj = omAddObj(1, 1, 0, -1, NULL);
    obj->model[0] = ModelRead(0x90044, 0x20299);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->trans.x = 35.5f;
    obj->trans.y = 75.5f;
    obj->trans.z = -77.5f;
    minigameHouse_TvObj = obj = omAddObj(1, 2, 0, -1, minigameHouse_TvMain);
    obj->model[0] = ModelRead(0x90046, 0x2B9);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->trans.x = -35.5f;
    obj->trans.y = 68.0f;
    obj->trans.z = -85.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
    omSetStatBit(obj, 0xA0);
    obj->data = NULL;
    obj->work[0] = 0xFF;
    obj->model[1] = LoadFormFile(0x90010, 0x2C9);
    Hu3DModelScaleSet(obj->model[1], 0.06f, 0.06f, 0.06f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 20.0f, obj->trans.z);
    if (GwSystem.mgNo > 0) {
        minigameHouse_TvInit(obj->model[1], GwSystem.mgNo);
    } else {
        minigameHouse_TvInit(obj->model[1], 0);
    }
    if (houseMgReturnF == 0) {
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
    obj = omAddObj(1, 1, 0, -1, minigameHouse_StretchMain);
    obj->model[0] = LoadFormFile(0x90050, 0x202B9);
    obj->work[0] = obj->work[1] = 0;
    if (_CheckFlag(31) != 0) {
        minigameHouse_FlyObj = obj = omAddObj(1, 1, 2, -1, NULL);
        obj->model[0] = ModelRead(0x9004E, 0x2A9);
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
        obj->motion[0] = Hu3DModelMotionGet(obj->model[0]);
        obj->motion[1] = TownMotionRead(0x9004F);
        obj->trans.x = -170.0f;
        obj->trans.y = 73.0f;
        obj->trans.z = 200.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.3f;
        obj->rot.x = 0.0f;
        obj->rot.y = 90.0f;
        obj->rot.z = 0.0f;
    }
}

extern s16 minigameHouse_TimeAnim;

void minigameHouse_TimeAnimInit(void) {
    void *data;

    data = DataRead(0x87);
    minigameHouse_TimeAnim = SprAnimRead(data);
    DataClose(data);
}

extern s16 minigameHouse_TimeSprGrp;

// Creates the digits of a time, such as a record.
s16 minigameHouse_TimeSprCreate(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = minigameHouse_TimeSprGrp = SprCreate(7, 5);
    SprAnimSet(grp, 0, minigameHouse_TimeAnim, 0);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, 0x8000);
    SprPosSet(grp, 0, x - 16, y);
    SprPrioSet(grp, 0, 1);
    pos = 4;
    for (i = 1; i < 7; i++) {
        SprPrioSet(grp, i, 1);
        SprAnimSet(grp, i, minigameHouse_TimeAnim, 0);
        SprPosSet(grp, i, pos, 0);
        SprAttrReset(grp, i, 0xFFFF);
        SprAttrSet(grp, i, 0x8000);
        if (i == 3) {
            pos += 8;
        } else {
            pos += 12;
        }
        HuSprParentSet(grp, i, 0);
    }
    SprAttrReset(grp, 2, 0x8000);
    return grp;
}

void minigameHouse_TimeSprKill(void) {
    SprKill(minigameHouse_TimeSprGrp);
    SprAnimKill(minigameHouse_TimeAnim);
}

// Shows a time in frames as minutes, seconds and hundredths.
void minigameHouse_TimeDisp(s16 time) {
    s16 seconds;

    SprAttrReset(minigameHouse_TimeSprGrp, 0, 0x8000);
    HuSprAnmSet(minigameHouse_TimeSprGrp, 0, time / 1800, 0);
    HuSprAnmModeSet(minigameHouse_TimeSprGrp, 0, 1);
    time %= 1800;
    SprAttrReset(minigameHouse_TimeSprGrp, 1, 0x8000);
    HuSprAnmSet(minigameHouse_TimeSprGrp, 1, 10, 0);
    HuSprAnmModeSet(minigameHouse_TimeSprGrp, 1, 1);
    SprAttrReset(minigameHouse_TimeSprGrp, 2, 0x8000);
    HuSprAnmSet(minigameHouse_TimeSprGrp, 2, time / 300, 0);
    HuSprAnmModeSet(minigameHouse_TimeSprGrp, 2, 1);
    time %= 300;
    seconds = time / 30;
    SprAttrReset(minigameHouse_TimeSprGrp, 3, 0x8000);
    HuSprAnmSet(minigameHouse_TimeSprGrp, 3, seconds, 0);
    HuSprAnmModeSet(minigameHouse_TimeSprGrp, 3, 1);
    time = time * 100 / 30 - seconds * 100;
    SprAttrReset(minigameHouse_TimeSprGrp, 4, 0x8000);
    HuSprAnmSet(minigameHouse_TimeSprGrp, 4, 11, 0);
    HuSprAnmModeSet(minigameHouse_TimeSprGrp, 4, 1);
    SprAttrReset(minigameHouse_TimeSprGrp, 5, 0x8000);
    HuSprAnmSet(minigameHouse_TimeSprGrp, 5, time / 10, 0);
    HuSprAnmModeSet(minigameHouse_TimeSprGrp, 5, 1);
    time %= 10;
    SprAttrReset(minigameHouse_TimeSprGrp, 6, 0x8000);
    HuSprAnmSet(minigameHouse_TimeSprGrp, 6, time, 0);
    HuSprAnmModeSet(minigameHouse_TimeSprGrp, 6, 1);
}

extern s8 ContStkY[];
void GWMgRecordSet(s16 index, u16 value);
void TownMusVolFade(s8 arg0, u16 arg1);
s16 MgStickRotateGet(s16 index, s16 limit, s8 x, s8 y);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
f32 TownAngleDiffGet(f32 a, f32 b);
void HuAudFXPitchSet(s16 channel, s16 pitch);
void HuAudFXVolSet(s16 index, s8 val);
void espKill(u16 spriteId);
void Hu3DMotionSet(s16 modelId, s16 motion);
int abs(int);
TextWindow* HuWinPtrGet(s16 arg0);

// The flying toy: wind it up with the Control Stick for 10 seconds, then it flies. The longest flight is saved.
void minigameHouse_FlyMain(void) {
    Vec3f rot;
    char text[8];
    char bonus[8];
    s32 time;
    s32 power;
    s32 port;
    s16 window;
    s32 soundTime;
    s16 direction;
    s16 sound = -1;
    s16 sprite;
    s16 image;
    s16 numberSprite;
    s16 numberImage;
    s8 volume;
    s16 pitch;
    TextWindow *textWindow;
    f32 lastAngle;
    f32 angle;
    f32 sway;
    f32 tilt;
    f32 height;
    f32 spin;
    f32 yaw;
    f32 x;
    f32 y;
    f32 z;

    minigameHouse_CameraSet(6);
    window = HuWinCreate(200, 76, 96, 90, 0, 0);
    HuWinMesSpeedSet(window, 0);
    // Record 4 is the longest flight in frames. Four frames are one turn of the stick.
    time = power = GWMgRecordGet(4);
    time %= 30;
    sprintf(text, "0\\%02d[%02d", power / 30, time * 100 / 30);
    HuWinInsertMesSet(window, text, 0);
    time = power - 10;
    if (time < 0) {
        time = 0;
    }
    sprintf(bonus, "%2d", time / 4);
    HuWinInsertMesSet(window, bonus, 1);
    LoadStringIntoWindow(window, (void *) 115, -1, -1);
    if (TownWinChoiceExec(113, minigameHouse_MessWin) == 0) {
        HuWinKill(window);
        return;
    }
    HuWinKill(window);
    TownMusVolFade(90, 18);
    HuWinMesClear(minigameHouse_MessWin);
    LoadStringIntoWindow(minigameHouse_MessWin, (void *) 114, -1, -1);
    for (time = 0; time < 10; time++) {
        minigameHouse_FlyObj->rot.x += 2.0f;
        HuPrcVSleep();
    }
    while (HuWinStatGet(minigameHouse_MessWin) != 0) {
        HuPrcVSleep();
    }
    GMesCreate(0);
    while (GMesStatAllGet() != 0) {
        HuPrcVSleep();
    }
    GMesCreate(8, 10, 128, 32);
    power = 0;
    port = GwPlayer[0].port;
    while ((direction = MgStickRotateGet(port, 1, ContStkX[port], ContStkY[port])) == 0) {
        HuPrcVSleep();
    }
    lastAngle = atan2df(ContStkY[port], ContStkX[port]);
    if (abs(direction) == 1) {
        direction *= 2;
    }
    Hu3DMotionAttrChange(minigameHouse_FlyObj->model[0], 2, 2);
    soundTime = 0;
    HuAudFXVolSetAll(127);
    // Winding up: every half turn gives power. The toy must be turned in one direction.
    for (time = 0; time < 300; time++) {
        window = MgStickRotateGet(port, 8, ContStkX[port], ContStkY[port]);
        angle = atan2df(ContStkY[port], ContStkX[port]);
        if (abs(window) == 2) {
            if (direction == window) {
                power += 4;
                omVibrate(0, 5, 0, 5);
                soundTime = 16;
                sound = PlaySound(40);
                Hu3DMotionAttrChange(minigameHouse_FlyObj->model[0], 1, 2);
            }
            direction = window;
        }
        minigameHouse_FlyObj->trans.y = (power & 1) * 0.5f + 73.0f;
        if (--soundTime < 0) {
            Hu3DMotionAttrChange(minigameHouse_FlyObj->model[0], 1, 1);
            if (sound != -1) {
                HuAudFXStop(sound);
                sound = -1;
            }
        }
        GMesTimerValueSet(10 - time / 30);
        HuPrcVSleep();
    }
    if (direction > 0) {
        angle = angle - lastAngle;
    } else {
        angle = lastAngle - angle;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    angle /= 90.0f;
    power += (s32) angle;
    if (sound != -1) {
        HuAudFXStop(sound);
    }
    Hu3DMotionAttrChange(minigameHouse_FlyObj->model[0], 1, 1);
    GMesTimerValueSet(0);
    GMesTimerEnd();
    HuWinKill(minigameHouse_MessWin);
    height = minigameHouse_FlyObj->scale.x;
    for (time = 0; time < 10; time++) {
        minigameHouse_FlyObj->rot.x -= 2.0f;
        if (time < 5) {
            height += 0.025f;
        } else {
            height -= 0.025f;
        }
        minigameHouse_FlyObj->scale.x = minigameHouse_FlyObj->scale.y = minigameHouse_FlyObj->scale.z = height;
        HuPrcVSleep();
    }
    for (time = 0; time < 8; time++) {
        if (time < 4) {
            height += 0.015f;
        } else {
            height -= 0.015f;
        }
        minigameHouse_FlyObj->scale.x = minigameHouse_FlyObj->scale.y = minigameHouse_FlyObj->scale.z = height;
        HuPrcVSleep();
    }
    for (time = 0; time < 6; time++) {
        if (time < 3) {
            height += 0.01f;
        } else {
            height -= 0.01f;
        }
        minigameHouse_FlyObj->scale.x = minigameHouse_FlyObj->scale.y = minigameHouse_FlyObj->scale.z = height;
        HuPrcVSleep();
    }
    minigameHouse_FlyObj->scale.x = minigameHouse_FlyObj->scale.y = minigameHouse_FlyObj->scale.z = 0.3f;
    minigameHouse_TimeAnimInit();
    minigameHouse_TimeSprCreate(240, 32);
    minigameHouse_TimeDisp(0);
    for (time = 0; time < 20; time++) {
        minigameHouse_FlyObj->trans.y = (time & 1) * 0.5f + 73.0f;
        HuPrcVSleep();
    }
    sound = PlaySound(41);
    Hu3DMotionShiftSet(minigameHouse_FlyObj->model[0], minigameHouse_FlyObj->motion[1], 0, 10, 2);
    sway = -8.0f;
    tilt = 10.0f;
    height = 0.0f;
    angle = 295.0f;
    // In the air.
    for (time = 0; time < power + 11; time++) {
        if (time & 0x10) {
            sway -= 1.0f;
        } else {
            sway += 1.0f;
        }
        tilt -= 0.6f;
        if (tilt < 10.0f) {
            tilt = 48.4f;
        }
        yaw = angle + 90.0f + sway / 2.0f;
        minigameHouse_FlyObj->rot.x += (tilt - minigameHouse_FlyObj->rot.x) / 10.0f;
        minigameHouse_FlyObj->rot.y += TownAngleDiffGet(yaw, minigameHouse_FlyObj->rot.y) / 10.0f;
        minigameHouse_FlyObj->rot.z += (sway - minigameHouse_FlyObj->rot.z) / 10.0f;
        height += 0.3f;
        if (height > 19.2f) {
            height = 0.0f;
        }
        HuAudFXPitchSet(sound, (s32) (height * 31.25f) - 600);
        x = sindf(angle) * (sway + 100.0f);
        y = height + 73.0f;
        z = cosdf(angle) * (sway + 100.0f) + 130.0f;
        minigameHouse_FlyObj->trans.x += (x - minigameHouse_FlyObj->trans.x) / 12.0f;
        minigameHouse_FlyObj->trans.y += (y - minigameHouse_FlyObj->trans.y) / 5.0f;
        minigameHouse_FlyObj->trans.z += (z - minigameHouse_FlyObj->trans.z) / 12.0f;
        angle += 1.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        rot.x = 0.0f;
        rot.y = angle + 8.0f;
        rot.z = 0.0f;
        townCameraPos = &minigameHouse_FlyCameraPos;
        townCameraRot = &rot;
        minigameHouse_TimeDisp(time);
        HuPrcVSleep();
    }
    Hu3DMotionAttrChange(minigameHouse_FlyObj->model[0], 2, 1);
    height = 0.0f;
    spin = 0.0f;
    volume = 127;
    pitch = 0;
    // Falling down.
    while (1) {
        time++;
        if (time & 0x10) {
            sway -= 1.0f;
        } else {
            sway += 1.0f;
        }
        height -= 1.0f;
        spin += 8.0f;
        minigameHouse_FlyObj->rot.x += (0.0f - minigameHouse_FlyObj->rot.x) / 15.0f;
        minigameHouse_FlyObj->rot.y = angle + 90.0f + spin + sway;
        minigameHouse_FlyObj->rot.z += (0.0f - minigameHouse_FlyObj->rot.z) / 15.0f;
        minigameHouse_FlyObj->trans.y = height + minigameHouse_FlyObj->trans.y;
        if (minigameHouse_FlyObj->trans.y < 5.0f) {
            break;
        }
        x = sindf(angle) * (sway + 100.0f);
        z = cosdf(angle) * (sway + 100.0f) + 130.0f;
        minigameHouse_FlyObj->trans.x += (x - minigameHouse_FlyObj->trans.x) / 12.0f;
        minigameHouse_FlyObj->trans.z += (z - minigameHouse_FlyObj->trans.z) / 12.0f;
        angle += 1.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        rot.x = -atan2df(minigameHouse_FlyObj->trans.y + 15.0f - minigameHouse_FlyCameraPos.y, sway + 100.0f);
        townCameraPos = &minigameHouse_FlyCameraPos;
        townCameraRot = &rot;
        volume -= 10;
        if (volume < 0) {
            volume = 0;
        }
        pitch -= 62;
        if (pitch < -800) {
            pitch = -800;
        }
        HuAudFXVolSet(sound, volume);
        HuAudFXPitchSet(sound, pitch);
        HuPrcVSleep();
    }
    minigameHouse_FlyObj->trans.y = 5.0f;
    HuAudFXStop(sound);
    PlaySound(42);
    for (time = 0; time < 20; time++) {
        minigameHouse_FlyObj->rot.x -= 5.0f;
        minigameHouse_FlyObj->rot.y += 4.0f;
        HuPrcVSleep();
    }
    for (time = 0; time < 10; time++) {
        if (time & 1) {
            minigameHouse_FlyObj->rot.x += 1.0f;
        } else {
            minigameHouse_FlyObj->rot.x -= 1.0f;
        }
        HuPrcVSleep();
    }
    minigameHouse_TimeSprKill();
    sprite = ((s16 (*)(s32)) InitSprite)(0x9004C);
    image = ((s16 (*)(s32, s16, s16)) InitEspriteSlot)(sprite, 0, 1);
    espPriSet(image, 0xFFF0);
    numberSprite = ((s16 (*)(s32)) InitSprite)(0x9004D);
    numberImage = ((s16 (*)(s32, s16, s16)) InitEspriteSlot)(numberSprite, 0, 1);
    espPriSet(numberImage, 0xFFF0);
    HuSprColorSet(espData[numberImage].sprGrp, 0, 255, 211, 79);
    PlaySound(43);
    for (time = 0; time < 100; time += 10) {
        SetBasicSpritePos((u16) image, time / 5 + 140, 110 - time * 35 / 100);
        SetBasicSpriteSize(image, time / 100.0f, time / 100.0f);
        SetBasicSpritePos((u16) numberImage, time / 5 + 140, 110 - time * 35 / 100);
        SetBasicSpriteSize(numberImage, time / 100.0f, time / 100.0f);
        HuPrcVSleep();
    }
    SetBasicSpriteSize(image, 1.0f, 1.0f);
    SetBasicSpriteSize(numberImage, 1.0f, 1.0f);
    window = HuWinCreate(78, 50, 162, 48, 0, 0);
    HuWinMesSpeedSet(window, 0);
    HuWinMesPalFirstSet(window, 160, 160, 160);
    textWindow = HuWinPtrGet(window);
    HuSprColorSet(textWindow->sprGrp, 8, 32, 14, 113);
    SprAttrSet(textWindow->sprGrp, 0, 0x8000);
    time = (power + 10) % 30;
    sprintf(text, "0\\%02d[%02d", (power + 10) / 30, time * 100 / 30);
    HuWinInsertMesSet(window, text, 0);
    LoadStringIntoWindow(window, (void *) 116, -1, -1);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    time = GWMgRecordGet(4);
    if (time < power + 10) {
        GWMgRecordSet(4, power + 10);
        HuWinMesClear(window);
        LoadStringIntoWindow(window, (void *) 118, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
    }
    HuWinMesClear(window);
    sprintf(text, "%d", power / 4);
    HuWinInsertMesSet(window, text, 0);
    LoadStringIntoWindow(window, (void *) 117, -1, -1);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    HuWinMesClear(window);
    if (power < 8) {
        LoadStringIntoWindow(window, (void *) 119, -1, -1);
    } else if (power < 84) {
        LoadStringIntoWindow(window, (void *) 120, -1, -1);
    } else if (power < 144) {
        LoadStringIntoWindow(window, (void *) 121, -1, -1);
    } else if (power < 180) {
        LoadStringIntoWindow(window, (void *) 122, -1, -1);
    } else if (power < 200) {
        LoadStringIntoWindow(window, (void *) 123, -1, -1);
    } else if (power < 216) {
        LoadStringIntoWindow(window, (void *) 124, -1, -1);
    } else if (power < 232) {
        LoadStringIntoWindow(window, (void *) 125, -1, -1);
    } else if (power < 244) {
        LoadStringIntoWindow(window, (void *) 126, -1, -1);
    } else if (power < 252) {
        LoadStringIntoWindow(window, (void *) 127, -1, -1);
    } else if (power < 260) {
        LoadStringIntoWindow(window, (void *) 128, -1, -1);
    } else {
        LoadStringIntoWindow(window, (void *) 129, -1, -1);
    }
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    HuWinKill(window);
    for (time = 100; time > 0; time -= 10) {
        SetBasicSpritePos((u16) image, time / 5 + 140, 110 - time * 35 / 100);
        SetBasicSpriteSize(image, time / 100.0f, time / 100.0f);
        SetBasicSpritePos((u16) numberImage, time / 5 + 140, 110 - time * 35 / 100);
        SetBasicSpriteSize(numberImage, time / 100.0f, time / 100.0f);
        HuPrcVSleep();
    }
    espKill(image);
    SprAnimKill(sprite);
    espKill(numberImage);
    SprAnimKill(numberSprite);
    WipeColorSet(0, 0, 0);
    InitFadeOut(1, 20);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    minigameHouse_FlyObj->trans.x = -170.0f;
    minigameHouse_FlyObj->trans.y = 73.0f;
    minigameHouse_FlyObj->trans.z = 200.0f;
    minigameHouse_FlyObj->rot.x = 0.0f;
    minigameHouse_FlyObj->rot.y = 90.0f;
    minigameHouse_FlyObj->rot.z = 0.0f;
    minigameHouse_MessWin = TownWinCreate();
    Hu3DMotionSet(minigameHouse_FlyObj->model[0], minigameHouse_FlyObj->motion[0]);
    Hu3DMotionAttrChange(minigameHouse_FlyObj->model[0], 1, 1);
    minigameHouse_CameraSet(5);
    ClearBoardFeatureFlag(FLAG_HOUSE);
    MBSaveGwCommonWrite();
    HuPrcSleep(20);
    TownMusVolFade(127, 18);
    SetFadeInTypeAndTime(255, 10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
}

extern char minigameHouse_MgNameBuf[];
s16 HuWinStrLen(u8 *arg0);
s16 GWMgUnlockCheck(s16);
s16 GWMgBuyCheck(s16 arg0);

// 0 = buying, other = choosing minigames to play.
extern u16 minigameHouse_PlayF;
// Name of a minigame for the book, and its price when buying. Question marks for minigames that were not found yet.
char *minigameHouse_MgNameGet(s32 mgNo) {
    char *text = HuStrRead(mgNo + 805);
    char *ptr = text;
    s32 width = HuWinStrLen(text);
    s32 length;
    s32 i;
    u32 price;

    if (GWMgUnlockCheck(mgNo) || GWMgBuyCheck(mgNo)) {
        for (length = 0; *ptr != 0; ptr++) {
            if (*ptr != '\n') {
                minigameHouse_MgNameBuf[length++] = *ptr;
            }
        }
        width = (131 - HuWinMesWidthGet(text, 0)) / 12;
    } else {
        for (length = 0; length < width; length++) {
            minigameHouse_MgNameBuf[length] = 0xC3;
        }
        width = (131 - width * 6) / 12;
    }
    HuStrFree(text);
    if (minigameHouse_PlayF == 0 && !GWMgBuyCheck(mgNo)) {
        price = minigameHouse_MgPriceTbl[mgNo];
        if (width < 0) {
            width = 0;
        }
        for (i = 0; i < width; i++) {
            minigameHouse_MgNameBuf[length++] = 14;
        }
        if (GWMgUnlockCheck(mgNo)) {
            sprintf(&minigameHouse_MgNameBuf[length], "%4d", (u16) price);
        } else {
            width = (price < 10) ? 1 : (price < 100) ? 2 : 3;
            for (i = 0; i < 4 - width; i++) {
                minigameHouse_MgNameBuf[length++] = ' ';
            }
            for (i = 0; i < width; i++) {
                minigameHouse_MgNameBuf[length++] = 0xC3;
            }
            minigameHouse_MgNameBuf[length] = 0;
        }
    } else {
        minigameHouse_MgNameBuf[length] = 0;
    }
    return minigameHouse_MgNameBuf;
}

extern char minigameHouse_PageNameBuf[][30];

// Makes the text of a page. Returns the number of minigames on it that are known.
s32 minigameHouse_PageMesMake(s16 window, s32 page, char *dst) {
    char lines[88];
    s32 count = 0;
    s32 known = 0;
    s32 i;
    s32 len;
    void *title;
    char *name;
    char *text;

    for (i = minigameHouse_PageTbl[page].start; i < minigameHouse_PageTbl[page].end; i++, count++) {
        minigameHouse_PageMgTbl[count] = minigameHouse_PageTbl[page].mgTbl[i];
        text = minigameHouse_MgNameGet(minigameHouse_PageMgTbl[count] - 1);
        name = minigameHouse_PageNameBuf[count];
        strcpy(name, text);
        if (name[0] != -0x3D) {
            known++;
        } else {
            minigameHouse_PageMgTbl[count] = 0;
        }
        HuWinInsertMesSet(window, minigameHouse_PageNameBuf[count], count);
    }
    for (i = count; i < 10; i++) {
        minigameHouse_PageMgTbl[i] = 0;
    }
    len = 0;
    for (i = 0; i < count; i++) {
        lines[len++] = 10;
        if (minigameHouse_PageMgTbl[i] != 0) {
            if ((s16) GWMgBuyCheck(minigameHouse_PageMgTbl[i] - 1) != 0) {
                lines[len++] = 5;
                // A mark in front of the minigames that were bought.
                lines[len++] = 0x3B;
                lines[len++] = 14;
                lines[len++] = 8;
            } else {
                lines[len++] = 14;
                lines[len++] = 8;
            }
        } else {
            lines[len++] = 14;
            lines[len++] = 7;
        }
        lines[len++] = 12;
        lines[len++] = i + 0x11;
        lines[len++] = 13;
    }
    lines[len++] = 8;
    lines[len] = 0;
    title = (void *) HuStrRead(minigameHouse_PageTbl[page].mess);
    sprintf(dst, "\x08%s\n%s", title, lines);
    HuStrFree(title);
    return known;
}

extern s16 minigameHouse_BookWin;

// Creates the window for the text of a page.
void minigameHouse_BookWinCreate(void) {
    TextWindow *windowPtr;
    s16 grpId;
    s16 window;

    window = HuWinCreate(0x82, 0x20, 0xD9, 0xB0, 0, 0);
    minigameHouse_BookWin = window;
    HuWinPadMaskSet(window, (s32) (0x10000 << GwPlayer[0].port) >> 0x10);
    HuWinPriSet(minigameHouse_BookWin, -1);
    windowPtr = HuWinPtrGet(minigameHouse_BookWin);
    windowPtr->charTime = 0;
    windowPtr->speed = 0;
    windowPtr->spaceX = 0;
    grpId = windowPtr->sprGrp;
    SprAttrSet(grpId, 0, 0x8000);
    HuSprColorSet(grpId, 8, 0, 0, 0);
    HuSprColorSet(grpId, 7, 0, 0, 0);
}

void HuWinChoiceDisable(s32 arg0, s16 arg1);

// Locks the lines that can not be chosen.
void minigameHouse_PageChoiceSet(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (minigameHouse_PageMgTbl[i] == 0 || (minigameHouse_PlayF == 0 && ((s16) GWMgBuyCheck(minigameHouse_PageMgTbl[i] - 1) != 0 || (s32) GwCommon.coinNum < minigameHouse_MgPriceTbl[minigameHouse_PageMgTbl[i] - 1]))) {
            HuWinChoiceDisable(minigameHouse_BookWin, i);
        }
    }
}

// Fades in the page and the board.
void minigameHouse_PageFadeIn(omObjData *boardObj) {
    TextWindow *window = HuWinPtrGet(minigameHouse_BookWin);
    s32 i;

    SprPosSet(window->sprGrp, 0, window->x, window->y);
    for (i = 0; i < 0x100; i += 0x20) {
        minigameHouse_PageObj->rot.z = 270.0f - i * 90.0f / 256.0f;
        HuSprAlphaSet(window->sprGrp, 5, i);
        HuSprAlphaSet(window->sprGrp, 8, i / 2);
        HuSprAlphaSet(window->sprGrp, 7, i / 4);
        if (boardObj != NULL) {
            Hu3DModelTPLvlSet(boardObj->model[0], i * 90 / 256);
        }
        HuPrcVSleep();
    }
    minigameHouse_PageObj->rot.z = 180.0f;
    HuSprAlphaSet(window->sprGrp, 5, 0xFF);
    HuSprAlphaSet(window->sprGrp, 8, 0x7F);
    HuSprAlphaSet(window->sprGrp, 7, 0x3F);
    if (boardObj != NULL) {
        Hu3DModelTPLvlSet(boardObj->model[0], 90);
    }
}

// Fades out the page and the board.
void minigameHouse_PageFadeOut(omObjData *boardObj) {
    TextWindow *window = HuWinPtrGet(minigameHouse_BookWin);
    s32 i;

    for (i = 0; i < 0x100; i += 0x20) {
        minigameHouse_PageObj->rot.z = i * 90.0f / 256.0f + 180.0f;
        HuSprAlphaSet(window->sprGrp, 5, 0xFF - i);
        HuSprAlphaSet(window->sprGrp, 8, (0xFF - i) / 2);
        HuSprAlphaSet(window->sprGrp, 7, (0xFF - i) / 4);
        if (boardObj != NULL) {
            Hu3DModelTPLvlSet(boardObj->model[0], (0xFF - i) * 90 / 256);
        }
        HuPrcVSleep();
    }
    minigameHouse_PageObj->rot.z = 270.0f;
    SprPosSet(window->sprGrp, 0, 320, window->y);
    HuSprAlphaSet(window->sprGrp, 5, 0);
    HuSprAlphaSet(window->sprGrp, 8, 0);
    HuSprAlphaSet(window->sprGrp, 7, 0);
    if (boardObj != NULL) {
        Hu3DModelTPLvlSet(boardObj->model[0], 0);
    }
    HuWinMesClear(minigameHouse_BookWin);
    HuPrcVSleep();
}

// Shows a text on the next page.
void minigameHouse_PageNext(void *mess) {
    s32 angle;

    LoadStringIntoWindow(minigameHouse_BookWin, mess, -1, -1);
    Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 0);
    PlaySound(0x27);
    for (angle = 0; angle < 0x100; angle += 0x20) {
        minigameHouse_PageObj->rot.z = 360.0f - angle * 90.0f / 256.0f;
        HuPrcVSleep();
    }
    while (HuWinStatGet(minigameHouse_BookWin) != 0) {
        HuPrcVSleep();
    }
    minigameHouse_PageFadeIn(NULL);
    Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
}

extern s8 houseMgPlayType;

// First page for the chosen type of minigame.
s32 minigameHouse_PageFirstGet(void) {
    if (minigameHouse_PlayF == 0) {
        return 0;
    }
    switch (houseMgPlayType) {
        case 0:
            return 0;
        case 1:
            return 3;
        case 2:
            return 4;
        default:
            return 5;
    }
}

// Turning pages and choosing a minigame. Returns its number + 1, or 0 for back.
s32 minigameHouse_MgSelect(s32 *page) {
    char text[104];
    s16 window;
    s32 first = minigameHouse_PageFirstGet();
    s32 last;
    s32 pagePrev;
    s32 angle;
    s32 choice;
    u16 button;

    last = 5;
    if (minigameHouse_PlayF != 0) {
        switch (houseMgPlayType) {
            case 0:
                last = 2;
                break;
            case 3:
                last = 6;
                break;
            default:
                last = first;
                break;
        }
    }
    pagePrev = *page;
    while (1) {
        minigameHouse_ArrowOn();
        Hu3DModelAttrChange(minigameHouse_TvObj->model[1], 4, 4);
        button = MBSavePadGet();
        if (button & 0x8000) {
            minigameHouse_ArrowOff();
            PlaySound(0xF6);
            if (minigameHouse_PlayF != 0) {
                window = HuWinCreate(0x18, 0x94, 0x81, 0x30, 0, 0);
                HuWinMesSpeedSet(window, 0);
                LoadStringIntoWindow(window, (void *) 0x68, -1, -1);
                while (HuWinStatGet(window) != 0) {
                    HuPrcVSleep();
                }
            }
            minigameHouse_PageChoiceSet();
            minigameHouse_TvObj->data = HuWinPtrGet(minigameHouse_BookWin);
            minigameHouse_TvObj->work[0] = 0xFF;
            choice = HuWinChoiceWait(minigameHouse_BookWin, 0, 0);
            if (minigameHouse_PlayF != 0) {
                HuWinKill(window);
            }
            minigameHouse_TvObj->data = NULL;
            if (choice != -1) {
                minigameHouse_TvPictureSet(minigameHouse_PageMgTbl[choice] - 1);
                return minigameHouse_PageMgTbl[choice];
            }
        }
        if (button & 0x4000) {
            break;
        }
        if (button & 0x100) {
            if (++*page > last) {
                *page = last;
            }
        }
        if (button & 0x200) {
            if (--*page < first) {
                *page = first;
            }
        }
        if (minigameHouse_PlayF == 0) {
            minigameHouse_ArrowPosSet(0, 0x82, 0x1C);
        } else {
            minigameHouse_ArrowPosSet(0, 0x98, 0x1C);
        }
        if (*page == first) {
            espDispOff(minigameHouse_ArrowSprite[0]);
        }
        if (*page == last) {
            espDispOff(minigameHouse_ArrowSprite[1]);
        }
        if (pagePrev != *page) {
            minigameHouse_ArrowOff();
            minigameHouse_PageMesMake(minigameHouse_BookWin, *page, text);
            if (button & 0x100) {
                minigameHouse_PageFadeOut(NULL);
                minigameHouse_PageNext(text);
            } else {
                Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 0);
                PlaySound(0x27);
                minigameHouse_PageFadeOut(NULL);
                LoadStringIntoWindow(minigameHouse_BookWin, text, -1, -1);
                for (angle = 0x20; angle < 0x100; angle += 0x20) {
                    minigameHouse_PageObj->rot.z = angle * 90.0f / 256.0f + 270.0f;
                    HuPrcVSleep();
                }
                Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
                while (HuWinStatGet(minigameHouse_BookWin) != 0) {
                    HuPrcVSleep();
                }
                minigameHouse_PageFadeIn(NULL);
            }
        }
        pagePrev = *page;
        HuPrcVSleep();
    }
    minigameHouse_ArrowOff();
    PlaySound(0xF8);
    return 0;
}

typedef struct { u16 attr; char pad_02[4]; s16 prio; s16 posX; s16 posY; } FaceSprite;
extern FaceSprite *minigameHouse_WinnerFace[];
void * MBCharFilmCreate(s32, s32);

// The players with the most coins, and a face for each. 0 when all four are equal.
s32 minigameHouse_WinnerGet(s16 *charNo, s16 y) {
    s32 i;
    s32 max;
    s32 count;

    for (i = 0, max = 0; i < 4; i++) {
        if (max < GwPlayer[i].coins) {
            max = GwPlayer[i].coins;
        }
    }
    for (i = 0, count = 0; i < 4; i++) {
        if (max == GwPlayer[i].coins) {
            charNo[count++] = GwPlayer[i].character;
        }
    }
    if (count >= 4) {
        count = 0;
    }
    for (i = 0; i < count; i++) {
        minigameHouse_WinnerFace[i] = MBCharFilmCreate(charNo[i], 0);
        minigameHouse_WinnerFace[i]->posX = (i * 2 - count) * 40 + 200;
        minigameHouse_WinnerFace[i]->posY = y;
        minigameHouse_WinnerFace[i]->attr |= 2;
        minigameHouse_WinnerFace[i]->prio = 0x6000;
    }
    return count;
}

typedef struct { u8 *mgTbl; u8 num; char pad_05[3]; } MgTypeData2;

// 1 when too few minigames of this type were bought to let the game choose.
s32 minigameHouse_MgNumCheck(s32 type) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < minigameHouse_MgTypeTbl[type].num; i++) {
        count += (s16) GWMgBuyCheck(minigameHouse_MgTypeTbl[type].mgTbl[i] - 1) != 0;
    }
    if (type == 0 || type == 3) {
        if (count >= 5) {
            return 0;
        }
    } else {
        if (count >= 3) {
            return 0;
        }
    }
    return 1;
}

// Shows how many minigames were found and how many were not.
s32 minigameHouse_MgFoundMesSet(s16 window) {
    char text[2][3];
    s32 total;
    s32 missing;
    s32 count;
    s32 i;
    s32 j;

    total = 0;
    missing = 0;
    for (i = 0; i < 4; i++) {
        count = 0;
        for (j = 0; j < minigameHouse_MgTypeTbl[i].num; j++) {
            if (GWMgUnlockCheck(minigameHouse_MgTypeTbl[i].mgTbl[j] - 1) != 0 || GWMgBuyCheck(minigameHouse_MgTypeTbl[i].mgTbl[j] - 1) != 0) {
                count++;
            }
        }
        missing += minigameHouse_MgTypeTbl[i].num - count;
        total += count;
    }
    sprintf(text[0], "%02d", total);
    HuWinInsertMesSet(window, text[0], 0);
    sprintf(text[1], "%02d", missing);
    HuWinInsertMesSet(window, text[1], 1);
    LoadStringIntoWindow(window, (void *) 0x57, -1, -1);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    return total;
}

// Shows how many minigames were bought.
s32 minigameHouse_MgBoughtMesSet(s16 window) {
    char text[8];
    s32 total = 0;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        count = 0;
        for (j = 0; j < minigameHouse_MgTypeTbl[i].num; j++) {
            count += GWMgBuyCheck(minigameHouse_MgTypeTbl[i].mgTbl[j] - 1) != 0;
        }
        total += count;
    }
    sprintf(text, "%02d", total);
    HuWinInsertMesSet(window, text, 0);
    LoadStringIntoWindow(window, (void *) 0x58, -1, -1);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    return total;
}

typedef struct {
    /* 0x00 */ char pad_00[64];
    /* 0x40 */ s16 *model;
    /* 0x44 */ char pad_44[4];
    /* 0x48 */ void *motion;
} NokoWork;
typedef struct {
    /* 0x00 */ char pad_00[64];
    /* 0x40 */ void *model;
} RoomWork;
typedef struct {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ s16 jump;
} NokoMotion;
typedef struct {
    /* 0x00 */ char pad_00[2];
    /* 0x02 */ s16 room2;
} RoomModelNo;
void TownMotionWait(s16 arg0);

// Koopa Troopa plays a motion, and the second model of the room plays its animation, before the book is shown.
void minigameHouse_BookOpen(void) {
    Hu3DMotionShiftSet(*((NokoWork *) minigameHouse_NokoObj)->model, ((NokoMotion *) ((NokoWork *) minigameHouse_NokoObj)->motion)->jump, 0, 0xA, (s16) 1);
    HuPrcSleep(5);
    Hu3DMotionSet(*((NokoWork *) minigameHouse_NokoObj)->model, ((NokoMotion *) ((NokoWork *) minigameHouse_NokoObj)->motion)->jump);
    HuPrcSleep(0xC);
    PlaySound(0x25);
    Hu3DMotionAttrChange(((RoomModelNo *) ((RoomWork *) minigameHouse_RoomObj)->model)->room2, 5, 0);
    TownMotionWait(*((NokoWork *) minigameHouse_NokoObj)->model);
}

void GWMgBuySet(s16 arg0);

// Buying minigames.
void minigameHouse_BuyMain(void) {
    char text[104];
    char price[8];
    s32 page;
    TextWindow *window;
    s16 boughtWin;
    s16 foundWin;
    s32 mgNo;
    s32 mess;
    s32 i;

    minigameHouse_PlayF = 0;
    mess = 0x3E;
    minigameHouse_CameraSet(2);
    page = 0;
bookOpen:
    minigameHouse_BookWinCreate();
    foundWin = HuWinCreate(189, 37, 107, 76, 0, 0);
    window = HuWinPtrGet(foundWin);
    window->charTime = 0;
    window->speed = 0;
    SprPosSet(window->sprGrp, 0, 320, window->y);
    boughtWin = HuWinCreate(24, 37, 107, 62, 0, 0);
    window = HuWinPtrGet(boughtWin);
    window->charTime = 0;
    window->speed = 0;
    SprPosSet(window->sprGrp, 0, 320, window->y);
    minigameHouse_MgFoundMesSet(foundWin);
    minigameHouse_MgBoughtMesSet(boughtWin);
    SprPosSet(window->sprGrp, 0, window->x, window->y);
    window = HuWinPtrGet(foundWin);
    SprPosSet(window->sprGrp, 0, window->x, window->y);
    for (i = 0; i < 7; i++, page++) {
        if (page >= 7) {
            page = 0;
        }
        if (minigameHouse_PageMesMake(minigameHouse_BookWin, page, text) != 0) {
            break;
        }
    }
    Hu3DMotionShiftSet(minigameHouse_NokoObj->model[0], minigameHouse_NokoObj->motion[1], 0, 10, 2);
    if (i == 7) {
        HuWinMesClear(minigameHouse_MessWin);
        LoadStringIntoWindow(minigameHouse_MessWin, (void *) 0x3F, -1, -1);
        while (HuWinStatGet(minigameHouse_MessWin) != 0) {
            HuPrcVSleep();
        }
        page = 0;
        minigameHouse_PageMesMake(minigameHouse_BookWin, page, text);
    } else if (TownWinChoiceExec(mess, minigameHouse_MessWin) == 0) {
        Hu3DMotionShiftSet(minigameHouse_NokoObj->model[0], minigameHouse_NokoObj->motion[0], 0, 10, 2);
        Hu3DMotionAttrChange(((omObjData *) minigameHouse_RoomObj)->model[1], 0, 4);
        HuWinKill(minigameHouse_BookWin);
        HuWinKill(foundWin);
        HuWinKill(boughtWin);
        return;
    }
    if (mess != 0x42) {
        minigameHouse_BookOpen();
    }
    HuWinKill(foundWin);
    HuWinKill(boughtWin);
pageOpen:
    Hu3DMotionShiftSet(minigameHouse_NokoObj->model[0], minigameHouse_NokoObj->motion[0], 0, 10, 2);
    window = HuWinPtrGet(minigameHouse_BookWin);
    SprPosSet(window->sprGrp, 0, 320, window->y);
    HuWinKill(minigameHouse_MessWin);
    LoadStringIntoWindow(minigameHouse_BookWin, text, -1, -1);
    minigameHouse_CameraSet(3);
    HuPrcSleep(30);
    HuSprAlphaSet(window->sprGrp, 1, 0);
    minigameHouse_PageFadeIn(NULL);
    mgNo = minigameHouse_MgSelect(&page);
    if (mgNo != 0) {
        HuWinKill(minigameHouse_BookWin);
        minigameHouse_CameraSet(2);
        minigameHouse_MessWin = TownWinCreate();
        sprintf(price, "%d", minigameHouse_MgPriceTbl[mgNo - 1]);
        HuWinInsertMesSet(minigameHouse_MessWin, price, 0);
        Hu3DMotionShiftSet(minigameHouse_NokoObj->model[0], minigameHouse_NokoObj->motion[1], 0, 10, 2);
        if (TownWinChoiceExec(0x41, minigameHouse_MessWin) != 0) {
            Hu3DModelAttrChange(minigameHouse_TvObj->model[1], 4, 4);
            GwCommon.coinNum -= minigameHouse_MgPriceTbl[mgNo - 1];
            GWMgBuySet(mgNo - 1);
            mess = 0x42;
            // Starts the choice again; "loop" is the endless loop around it.
            goto bookOpen;
        }
        Hu3DModelAttrChange(minigameHouse_TvObj->model[1], 4, 4);
        minigameHouse_BookWinCreate();
        minigameHouse_PageMesMake(minigameHouse_BookWin, page, text);
        goto pageOpen;
    }
    PlaySound(0xF8);
    Hu3DMotionAttrChange(((omObjData *) minigameHouse_RoomObj)->model[1], 0, 4);
    HuWinKill(minigameHouse_BookWin);
    HuPrcVSleep();
    minigameHouse_MessWin = TownWinCreate();
}

// A character on the table. work[0] = 1 stands up, 2 moves to the place of a player.
void minigameHouse_FigureMain(omObjData *obj) {
    s32 no;

    if (obj->work[0] != 0) {
        obj->scale.z *= 1.5f;
        if (obj->scale.z > 0.08f) {
            obj->scale.z = 0.08f;
        }
        obj->trans.y += 0.5f;
        if (obj->trans.y > 78.0f) {
            obj->trans.y = 78.0f;
        }
        Hu3DMotionAttrChange(obj->model[0], 1, 2);
    } else {
        no = obj->work[1];
        obj->trans.x = minigameHouse_FigurePosTbl[no].x;
        obj->trans.y = 75.1f;
        obj->trans.z = minigameHouse_FigurePosTbl[no].z;
        obj->scale.z = 0.005f;
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
    }
    if (obj->work[0] == 2) {
        no = obj->work[2];
        obj->trans.x += (minigameHouse_FigureGoalTbl[no].x - obj->trans.x) / 10.0f;
        obj->trans.z += (minigameHouse_FigureGoalTbl[no].z - obj->trans.z) / 10.0f;
    }
}

// Loads one of the figures.
void minigameHouse_FigureInit(omObjData *obj) {
    obj->model[0] = LoadFormFile(CharFileNoTbl[minigameHouse_FigureNum].motionDir | CharFileNoTbl[minigameHouse_FigureNum].model[0], 0x202B9);
    obj->trans.x = minigameHouse_FigurePosTbl[minigameHouse_FigureNum].x;
    obj->trans.y = minigameHouse_FigurePosTbl[minigameHouse_FigureNum].y;
    obj->trans.z = minigameHouse_FigurePosTbl[minigameHouse_FigureNum].z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->scale.z = 0.005f;
    obj->scale.x = obj->scale.y = 0.08f;
    obj->rot.x = 270.0f;
    obj->rot.y = obj->rot.z = 0.0f;
    obj->work[0] = 0;
    obj->work[1] = minigameHouse_FigureNum;
    obj->func_ptr = minigameHouse_FigureMain;
    minigameHouse_FigureNum++;
}

extern s32 minigameHouse_CharSelect[];

// Checks that no other player has the same character.
s32 minigameHouse_CharFreeCheck(s32 playerNo) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == playerNo || i == -1) {
            continue;
        }
        if (minigameHouse_CharSelect[i] == minigameHouse_CharSelect[playerNo]) {
            return 0;
        }
    }
    return 1;
}

// The cursor of a player on the 2 rows of 3 characters. It jumps over the ones that are taken.
void minigameHouse_CharCursorMove(s32 port, s32 playerNo, s16 sprite) {
    Vec pos;
    Vec2f screen;
    s32 charPrev = minigameHouse_CharSelect[playerNo];
    s32 old;
    s32 i;

    if (ContDStkTrg[port] & 0x100) {
        i = 0;
        old = minigameHouse_CharSelect[playerNo];
        for (; i < 3; i++) {
            minigameHouse_CharSelect[playerNo]++;
            if (minigameHouse_CharSelect[playerNo] == 3 || minigameHouse_CharSelect[playerNo] == 6) {
                minigameHouse_CharSelect[playerNo] -= 3;
            }
            if (minigameHouse_CharFreeCheck(playerNo) != 0) {
                break;
            }
        }
        if (i == 3) {
            minigameHouse_CharSelect[playerNo] = old;
        }
    }
    if (ContDStkTrg[port] & 0x200) {
        i = 0;
        old = minigameHouse_CharSelect[playerNo];
        for (; i < 3; i++) {
            minigameHouse_CharSelect[playerNo]--;
            if (minigameHouse_CharSelect[playerNo] == 2 || minigameHouse_CharSelect[playerNo] == -1) {
                minigameHouse_CharSelect[playerNo] += 3;
            }
            if (minigameHouse_CharFreeCheck(playerNo) != 0) {
                break;
            }
        }
        if (i == 3) {
            minigameHouse_CharSelect[playerNo] = old;
        }
    }
    if (ContDStkTrg[port] & 0x400) {
        old = minigameHouse_CharSelect[playerNo];
        do {
            minigameHouse_CharSelect[playerNo] += 3;
            if (minigameHouse_CharSelect[playerNo] >= 6) {
                minigameHouse_CharSelect[playerNo] -= 6;
            }
            for (i = 0; i < 3; i++) {
                if (minigameHouse_CharFreeCheck(playerNo) != 0) {
                    break;
                }
                minigameHouse_CharSelect[playerNo]++;
                if (minigameHouse_CharSelect[playerNo] == 3 || minigameHouse_CharSelect[playerNo] == 6) {
                    minigameHouse_CharSelect[playerNo] -= 3;
                }
            }
            if (i == 3) {
                minigameHouse_CharSelect[playerNo] = old;
                break;
            }
        } while (minigameHouse_CharFreeCheck(playerNo) == 0);
    }
    if (ContDStkTrg[port] & 0x800) {
        old = minigameHouse_CharSelect[playerNo];
        do {
            minigameHouse_CharSelect[playerNo] -= 3;
            if (minigameHouse_CharSelect[playerNo] < 0) {
                minigameHouse_CharSelect[playerNo] += 6;
            }
            for (i = 0; i < 3; i++) {
                if (minigameHouse_CharFreeCheck(playerNo) != 0) {
                    break;
                }
                minigameHouse_CharSelect[playerNo]++;
                if (minigameHouse_CharSelect[playerNo] == 3 || minigameHouse_CharSelect[playerNo] == 6) {
                    minigameHouse_CharSelect[playerNo] -= 3;
                }
            }
            if (i == 3) {
                minigameHouse_CharSelect[playerNo] = old;
                break;
            }
        } while (minigameHouse_CharFreeCheck(playerNo) == 0);
    }
    if (minigameHouse_CharSelect[playerNo] != charPrev) {
        PlaySound(0xF5);
    }
    pos.x = minigameHouse_FigureObj[minigameHouse_CharSelect[playerNo]]->trans.x;
    pos.y = minigameHouse_FigureObj[minigameHouse_CharSelect[playerNo]]->trans.y;
    pos.z = minigameHouse_FigureObj[minigameHouse_CharSelect[playerNo]]->trans.z;
    Convert3DTo2D(0, &pos, &screen);
    screen.x += 10.0f;
    screen.y -= 24.0f;
    espData[sprite].x += (screen.x - espData[sprite].x) / 2.0f;
    espData[sprite].y += (screen.y - espData[sprite].y) / 2.0f;
}

void minigameHouse_CharCursorSet(s32 playerNo, s16 sprite) {
    Vec pos;
    Vec2f screen;

    pos.x = minigameHouse_FigureObj[minigameHouse_CharSelect[playerNo]]->trans.x;
    pos.y = minigameHouse_FigureObj[minigameHouse_CharSelect[playerNo]]->trans.y;
    pos.z = minigameHouse_FigureObj[minigameHouse_CharSelect[playerNo]]->trans.z;
    Convert3DTo2D(0, &pos, &screen);
    SetBasicSpritePos((u16) sprite, screen.x + 10.0f, screen.y - 24.0f);
}

s32 strlen(void *);

// Text with the numbers of players, cut off after the number of controllers.
void minigameHouse_PlayerNumMesGet(char *dst) {
    s32 len;
    char *str = HuStrRead(0x48);

    len = strlen(str);
    len -= 28;
    sprintf(dst, "%s", str);
    HuStrFree(str);
    dst[minigameHouse_PadNum * 7 + len] = 0;
}

extern u8 houseMgTeamNo;

// Sets the teams for the type of minigame.
void minigameHouse_GroupSet(void) {
    s32 i;

    switch (houseMgPlayType) {
        case 1:
            for (i = 0; i < 4; i++) {
                GwPlayer[i].group = minigameHouse_Group1Vs3Tbl[houseMgTeamNo][i];
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                GwPlayer[i].group = minigameHouse_Group2Vs2Tbl[houseMgTeamNo][i];
            }
            break;
        default:
            for (i = 0; i < 4; i++) {
                GwPlayer[i].group = i;
            }
            break;
    }
}

typedef struct { char pad_00[0x14]; s16 grpId[4]; } IconMes;

// Puts the pictures of the players into their two groups.
void minigameHouse_GroupSprPosSet(IconMes *mes, s16 *mesNo, u16 *sprite, s32 no, s32 vs3F) {
    s32 i;
    s32 j;
    s32 line;

    if (vs3F != 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0, line = 0; j < 4; j++) {
                if (minigameHouse_Group1Vs3Tbl[no][j] == i) {
                    SetBasicSpritePos(sprite[j], i * 97 + 183, (line - i) * 40 + 120);
                    SprPosSet(mes->grpId[mesNo[j]], 0, i * 97 + 183, (line - i) * 40 + 136);
                    line++;
                }
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            for (j = 0, line = 0; j < 4; j++) {
                if (minigameHouse_Group2Vs2Tbl[no][j] == i) {
                    SetBasicSpritePos(sprite[j], i * 97 + 183, line * 40 + 96);
                    SprPosSet(mes->grpId[mesNo[j]], 0, i * 97 + 183, line * 40 + 112);
                    line++;
                }
            }
        }
    }
}

// Forming teams. Returns 0 when they are chosen, 1 for back.
s32 minigameHouse_GroupSelect(void) {
    GAMEMES mes;
    char label[8];
    u16 sprite[4];
    s16 anim[4];
    s16 mesNo[4];
    s16 backAnim;
    u16 backSprite;
    TextWindow *window;
    s32 vs3F;
    s32 choice;
    s32 no;
    s32 playerNo;
    u16 buttons;

    LoadStringIntoWindow(minigameHouse_BookWin, (void *) 74, -1, -1);
    backAnim = ((s16 (*)(s32)) InitSprite)(0xA0021);
    backSprite = InitEspriteSlot((s16) backAnim, 0, 1);
    SetBasicSpritePos(backSprite, 232, 120);
    espDispOff(backSprite);
    for (no = 0; no < 16; no++) {
        mes.strSprId[no] = mes.strGId[no] = -1;
    }
    for (no = 0; no < 4; no++) {
        sprintf(label, "%dP", no + 1);
        mesNo[no] = GMesFontCreate(&mes, label, 0, -1, -1);
        anim[no] = ((s16 (*)(s32)) InitSprite)((GwPlayer[no].character + 55) | 0xA0000);
        sprite[no] = InitEspriteSlot(anim[no], 0, 1);
        espDispOff(sprite[no]);
        SprAttrSet(mes.strGId[mesNo[no]], 1, 0x8000);
        SprAttrSet(mes.strGId[mesNo[no]], 2, 0x8000);
    }
    vs3F = houseMgPlayType != 2;
    minigameHouse_GroupSprPosSet((void *) &mes, mesNo, sprite, 0, vs3F);
    Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 0);
    PlaySound(39);
    for (no = 0; no < 256; no += 32) {
        minigameHouse_PageObj->rot.z = 360.0f - no * 90.0f / 256.0f;
        HuPrcVSleep();
    }
    window = HuWinPtrGet(minigameHouse_BookWin);
    SprPosSet(window->sprGrp, 0, window->x, window->y);
    ShowBasicSprite(backSprite);
    for (no = 0; no < 4; no++) {
        ShowBasicSprite(sprite[no]);
        SprAttrReset(mes.strGId[mesNo[no]], 1, 0x8000);
        SprAttrReset(mes.strGId[mesNo[no]], 2, 0x8000);
    }
    for (no = 0; no < 256; no += 32) {
        for (playerNo = 0; playerNo < 4; playerNo++) {
            HuSprAlphaSet(mes.strGId[mesNo[playerNo]], 1, no);
            HuSprAlphaSet(mes.strGId[mesNo[playerNo]], 2, no);
            espTPLvlSet(sprite[playerNo], no);
        }
        espTPLvlSet(backSprite, no);
        minigameHouse_PageObj->rot.z = 270.0f - no * 90.0f / 256.0f;
        HuSprAlphaSet(window->sprGrp, 8, no / 2);
        HuPrcVSleep();
    }
    minigameHouse_PageObj->rot.z = 180.0f;
    HuSprAlphaSet(window->sprGrp, 8, 127);
    Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
    choice = 0;
    while (1) {
        buttons = MBSavePadGet();
        if (buttons & 0x100) {
            PlaySound(245);
            choice++;
            if (choice > vs3F + 2) {
                choice = 0;
            }
        }
        if (buttons & 0x200) {
            PlaySound(245);
            choice--;
            if (choice < 0) {
                choice = vs3F + 2;
            }
        }
        minigameHouse_GroupSprPosSet((void *) &mes, mesNo, sprite, choice, vs3F);
        if (buttons & 0x4000) {
            break;
        }
        if (buttons & 0x8000) {
            houseMgTeamNo = choice;
            PlaySound(246);
            minigameHouse_MessWin = TownWinCreate();
            if (TownWinChoiceExec(75, minigameHouse_MessWin) != 0) {
                HuWinKill(minigameHouse_MessWin);
                for (no = 0; no < 4; no++) {
                    espKill(sprite[no]);
                    SprAnimKill(anim[no]);
                }
                GMesSprKill(&mes);
                espKill(backSprite);
                SprAnimKill(backAnim);
                HuWinMesClear(minigameHouse_BookWin);
                return 0;
            }
            HuWinKill(minigameHouse_MessWin);
        }
        HuPrcVSleep();
    }
    PlaySound(248);
    Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 0);
    PlaySound(39);
    for (no = 0; no < 256; no += 32) {
        for (playerNo = 0; playerNo < 4; playerNo++) {
            HuSprAlphaSet(mes.strGId[mesNo[playerNo]], 1, 255 - no);
            HuSprAlphaSet(mes.strGId[mesNo[playerNo]], 2, 255 - no);
            espTPLvlSet(sprite[playerNo], 255 - no);
        }
        espTPLvlSet(backSprite, 255 - no);
        minigameHouse_PageObj->rot.z = no * 90.0f / 256.0f + 180.0f;
        HuSprAlphaSet(window->sprGrp, 8, (255 - no) / 2);
        HuPrcVSleep();
    }
    minigameHouse_PageObj->rot.z = 270.0f;
    for (no = 0; no < 4; no++) {
        espKill(sprite[no]);
        SprAnimKill(anim[no]);
    }
    GMesSprKill(&mes);
    espKill(backSprite);
    SprAnimKill(backAnim);
    SprPosSet(window->sprGrp, 0, 320, window->y);
    HuSprAlphaSet(window->sprGrp, 8, 0);
    HuWinMesClear(minigameHouse_BookWin);
    HuPrcVSleep();
    return 1;
}

// Loads the board for the characters.
omObjData *minigameHouse_CharBoardCreate(void) {
    omObjData *obj;

    obj = omAddObj(1, 1, 0, -1, NULL);
    *obj->model = ModelRead(0x90044, 0x6A9);
    obj->trans.x = 36.0f;
    obj->trans.y = 75.6f;
    obj->trans.z = -77.1f;
    obj->scale.z = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.x = 1.0f;
    Hu3DModelColorChangeInit(*obj->model);
    Hu3DModelTPLvlSet(*obj->model, 0);
    return obj;
}

// Shows one of the five rules.
void minigameHouse_RuleMesSet(s16 window, s32 no) {
    switch (no) {
        case 0:
            LoadStringIntoWindow(window, (void *) ((houseMgResult & 0xF) + 0x5E), -1, -1);
            break;
        case 1:
            LoadStringIntoWindow(window, (void *) ((houseMgResult & 0x10) ? 0x63 : 0x62), -1, -1);
            break;
        default:
            LoadStringIntoWindow(window, (void *) ((houseMgResult & (8 << no)) ? 0x65 : 0x64), -1, -1);
            break;
    }
}

// Opens the page with the characters.
omObjData *minigameHouse_CharPageOpen(void) {
    omObjData *boardObj;
    s32 no;

    for (no = 0; no < 6; no++) {
        Hu3DModelAttrChange(minigameHouse_FigureObj[no]->model[0], 4, 4);
    }
    Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 0);
    PlaySound(0x27);
    minigameHouse_PageFadeOut(NULL);
    LoadStringIntoWindow(minigameHouse_BookWin, (void *) 0x49, -1, -1);
    for (no = 0x20; no < 0x100; no += 0x20) {
        minigameHouse_PageObj->rot.z = no * 90.0f / 256.0f + 270.0f;
        HuPrcVSleep();
    }
    HuWinPtrGet(minigameHouse_BookWin)->x = 130;
    for (no = 0; no < 6; no++) {
        Hu3DModelAttrChange(minigameHouse_FigureObj[no]->model[0], 4, 0);
        minigameHouse_FigureObj[no]->work[0] = 0;
    }
    boardObj = minigameHouse_CharBoardCreate();
    Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
    minigameHouse_PageFadeIn(boardObj);
    return boardObj;
}

// Koopa Troopa explains the choice that the cursor is on.
void minigameHouse_PlayerNumMesMain(omObjData *obj) {
    TextWindow *window;

    window = HuWinPtrGet(minigameHouse_BookWin);
    if (window != NULL) {
        if (window->choiceNo != (s8) obj->work[0]) {
            HuWinMesClear(minigameHouse_MessWin);
            LoadStringIntoWindow(minigameHouse_MessWin, window->choiceNo + 0x59, -1, -1);
        }
        obj->work[0] = (u8) window->choiceNo;
    }
}

typedef struct {
    char name[24];
} MgName;
extern u8 houseMgListTbl[];
extern MgName minigameHouse_ListName[];

// Takes the last minigame off the list, and gives back the coins that it cost.
void minigameHouse_ListBack(s16 window, s32 num) {
    s32 i;

    if (GWMgBuyCheck(houseMgListTbl[num] - 1) == 0) {
        GwCommon.coinNum += 10;
    }
    for (i = 0; i < num; i++) {
        sprintf(minigameHouse_ListName[i].name, "%s", minigameHouse_MgNameGet(houseMgListTbl[i] - 1));
        HuWinInsertMesSet(window, minigameHouse_ListName[i].name, i);
    }
    HuWinInsertMesSet(window, "", num);
    houseMgListTbl[num] = 0;
    HuWinInsertMesSet(window, "", num);
    HuWinMesClear(window);
    LoadStringIntoWindow(window, "\x11\n\x12\n\x13\n\x14\n\x15\n\x16\n\x17", -1, -1);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
}

// After playing a minigame that was not bought: offers to buy it.
void minigameHouse_MgBuyAsk(void) {
    char text[8];

    minigameHouse_CameraSet(2);
    minigameHouse_MessWin = TownWinCreate();
    Hu3DMotionShiftSet(minigameHouse_NokoObj->model[0], minigameHouse_NokoObj->motion[1], 0, 10, 2);
    LoadStringIntoWindow(minigameHouse_MessWin, (void *) 0x6C, -1, -1);
    while (HuWinStatGet(minigameHouse_MessWin) != 0) {
        HuPrcVSleep();
    }
    if (minigameHouse_MgPriceTbl[GwSystem.mgNo] <= (s32) GwCommon.coinNum) {
        HuWinMesClear(minigameHouse_MessWin);
        HuWinInsertMesSet(minigameHouse_MessWin, minigameHouse_MgNameGet(GwSystem.mgNo), 0);
        sprintf(text, "%d", minigameHouse_MgPriceTbl[GwSystem.mgNo]);
        HuWinInsertMesSet(minigameHouse_MessWin, text, 1);
        LoadStringIntoWindow(minigameHouse_MessWin, (void *) 0x6D, -1, -1);
        while (HuWinStatGet(minigameHouse_MessWin) != 0) {
            HuPrcVSleep();
        }
        HuWinPadMaskSet(minigameHouse_MessWin, (s16) (1 << GwPlayer[0].port));
        if (HuWinChoiceWait(minigameHouse_MessWin, 1, 0) == 0) {
            GwCommon.coinNum -= minigameHouse_MgPriceTbl[GwSystem.mgNo];
            GWMgBuySet(GwSystem.mgNo);
            HuWinMesClear(minigameHouse_MessWin);
            LoadStringIntoWindow(minigameHouse_MessWin, (void *) 0x6E, -1, -1);
        } else {
            HuWinMesClear(minigameHouse_MessWin);
            LoadStringIntoWindow(minigameHouse_MessWin, (void *) 0x6F, -1, -1);
        }
    } else {
        HuWinMesClear(minigameHouse_MessWin);
        LoadStringIntoWindow(minigameHouse_MessWin, (void *) 0x6F, -1, -1);
    }
    while (HuWinStatGet(minigameHouse_MessWin) != 0) {
        HuPrcVSleep();
    }
    HuWinKill(minigameHouse_MessWin);
}

extern u8 houseMgComLevel[];
extern u16 ContBtn[4];
void AdjustPlayerCoins(s32 index, s32 count);
s32 HuSndSeStateGet(s16 arg0);
void espImageSet(u16 spriteId, s16 image);
s32 MBCharFilmKill(FaceSprite *arg0);
void MBMgCallHisInit(void);
void MBMgCallInit(void);
void MBMgCallClose(void);
void GMesKill(s16 arg0);
void GMesMaxWaitSet(s16 arg0);

// Playing minigames: players, characters, computer levels, rules, type, minigames and teams. After each minigame it
// goes on here.
void minigameHouse_PlayMain(void) {
    GAMEMES font;
    char text[104];
    char label[8];
    s32 ready[4];
    s16 ruleWin[5];
    s16 value[5];
    s32 page;
    s32 playerNum;
    s32 i;
    s32 j;
    s32 count;
    s32 turns;
    s32 gmes;
    s16 listWin;
    s16 gameWin;
    s16 seNo;
    s16 buttons;
    s32 rulePrev;
    s32 level;
    TextWindow *window;
    omObjData *boardObj;
    void *mes;

    minigameHouse_PlayF = 0xFF;
    playerNum = 4;
    if (houseMgReturnF != 0) {
        for (i = 0; i < 4; i++) {
            playerNum -= GwPlayer[i].flags & 1;
        }
        if (playerNum == 0) {
            playerNum = 1;
        }
        for (i = 0; i < 4; i++) {
            if (_CheckFlag(FLAG_HOUSE_RESULT) != 0) {
                AdjustPlayerCoins(i, GwPlayer[i].coins_mg);
            }
            GwPlayer[i].coins_mg = 0;
        }
        if (GWMgBuyCheck(GwSystem.mgNo) == 0 && houseMgReturnF != 1) {
            minigameHouse_MgBuyAsk();
        }
        minigameHouse_CameraSet(4);
        HuPrcSleep(30);
        if (houseMgReturnF != 1) {
            count = minigameHouse_WinnerGet(value, 110);
            j = InitSprite(0xA0125);
            for (i = 0; i < count; i++) {
                value[i] = InitEspriteSlot((s16) j, 0, 1);
                SetBasicSpritePos((u16) value[i], (i * 2 - count) * 40 + 200, 142);
                espPriSet(value[i], 0x5000);
            }
            gameWin = HuWinCreate(112, 40, 96, 34, 0, 0);
            HuWinMesSpeedSet(gameWin, 0);
            sprintf(label, "%d", (houseMgResult & 0xF) * 2 + 1);
            HuWinInsertMesSet(gameWin, label, 0);
            sprintf(text, "%d", (houseMgResult & 0xF) * 2 + 1 - (houseMgReturnF - 2));
            HuWinInsertMesSet(gameWin, text, 1);
            LoadStringIntoWindow(gameWin, (void *) 0x67, -1, -1);
            while (HuWinStatGet(gameWin) != 0) {
                HuPrcVSleep();
            }
        }
        // This function is one long menu; each label is a page, and the jumps go to another page.
        // Coming back from a minigame of the same set.
        goto play;
    }
start:
    minigameHouse_CameraSet(2);
    Hu3DMotionShiftSet(minigameHouse_NokoObj->model[0], minigameHouse_NokoObj->motion[1], 0, 10, 2);
    HuWinMesClear(minigameHouse_MessWin);
    if (TownWinChoiceExec(105, minigameHouse_MessWin) == 0) {
        Hu3DMotionShiftSet(minigameHouse_NokoObj->model[0], minigameHouse_NokoObj->motion[0], 0, 10, 2);
        return;
    }
    minigameHouse_BookWinCreate();
    for (page = 0; page < 7; page++) {
        if (minigameHouse_PageMesMake(minigameHouse_BookWin, page, text) != 0) {
            break;
        }
    }
    if (page == 7) {
        HuWinMesClear(minigameHouse_MessWin);
        LoadStringIntoWindow(minigameHouse_MessWin, (void *) 0x3F, -1, -1);
        while (HuWinStatGet(minigameHouse_MessWin) != 0) {
            HuPrcVSleep();
        }
        HuWinKill(minigameHouse_BookWin);
        Hu3DMotionShiftSet(minigameHouse_NokoObj->model[0], minigameHouse_NokoObj->motion[0], 0, 10, 2);
        return;
    }
    minigameHouse_BookOpen();
    minigameHouse_CameraSet(3);
    window = HuWinPtrGet(minigameHouse_BookWin);
    SprPosSet(window->sprGrp, 0, 320, window->y);
    HuWinKill(minigameHouse_MessWin);
    minigameHouse_PlayerNumMesGet(text);
    LoadStringIntoWindow(minigameHouse_BookWin, text, -1, -1);
    HuPrcSleep(30);
    while (HuWinStatGet(minigameHouse_BookWin) != 0) {
        HuPrcVSleep();
    }
    HuSprAlphaSet(window->sprGrp, 1, 0);
selectPlayerNum:
    minigameHouse_PageFadeIn(NULL);
    minigameHouse_MessWin = TownWinCreate();
    boardObj = omAddObj(1, 0, 0, -1, minigameHouse_PlayerNumMesMain);
    boardObj->work[0] = 0xFF;
    for (i = 0; i < 4; i++) {
        GwPlayer[i].coins = 5;
    }
    playerNum = HuWinChoiceWait(minigameHouse_BookWin, 0, 0) + 1;
    if (playerNum == 0) {
        HuWinKill(minigameHouse_BookWin);
        omDelObj(boardObj);
        HuWinMesClear(minigameHouse_MessWin);
        Hu3DMotionAttrChange(((omObjData *) minigameHouse_RoomObj)->model[1], 0, 4);
        goto start;
    }
    omDelObj(boardObj);
    HuWinKill(minigameHouse_MessWin);
    minigameHouse_PageFadeOut(NULL);
    LoadStringIntoWindow(minigameHouse_BookWin, (void *) 0x49, -1, -1);
    Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 0);
    boardObj = minigameHouse_CharBoardCreate();
    PlaySound(39);
    for (i = 0; i < 256; i += 32) {
        if (i == 32) {
            for (i = 0; i < 6; i++) {
                Hu3DModelAttrChange(minigameHouse_FigureObj[i]->model[0], 4, 0);
            }
        }
        minigameHouse_PageObj->rot.z = 360.0f - i * 90.0f / 256.0f;
        HuPrcVSleep();
    }
    while (HuWinStatGet(minigameHouse_BookWin) != 0) {
        HuPrcVSleep();
    }
    minigameHouse_PageFadeIn(boardObj);
    Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
selectCharacters:
    for (i = 0; i < playerNum; i++) {
        espImageSet(minigameHouse_CursorSprite[i], GwPlayer[i].port);
        espDispOff(minigameHouse_CursorSprite[i]);
        GwPlayer[i].flags = 0;
        minigameHouse_CharSelect[i] = i;
    }
    for (; i < 4; i++) {
        espImageSet(minigameHouse_CursorSprite[i], GwPlayer[0].port);
        espDispOff(minigameHouse_CursorSprite[i]);
        GwPlayer[i].flags = 1;
        minigameHouse_CharSelect[i] = -1;
    }
showCursors:
    for (i = 0; i < playerNum; i++) {
        minigameHouse_CharCursorSet(i, (s16) minigameHouse_CursorSprite[i]);
        ShowBasicSprite(minigameHouse_CursorSprite[i]);
        ready[i] = 0;
    }
    while (1) {
        for (i = 0; i < playerNum; i++) {
            buttons = ContDStkTrg[GwPlayer[i].port];
            if (ready[i] != 0) {
                if (buttons & 0x4000) {
                    ShowBasicSprite(minigameHouse_CursorSprite[i]);
                    ready[i] = 0;
                    minigameHouse_FigureObj[minigameHouse_CharSelect[i]]->work[0] = 0;
                }
            } else {
                minigameHouse_CharCursorMove(GwPlayer[i].port, i, minigameHouse_CursorSprite[i]);
                if (buttons & 0x8000) {
                    PlaySound(246);
                    espDispOff(minigameHouse_CursorSprite[i]);
                    ready[i] = 1;
                    minigameHouse_FigureObj[minigameHouse_CharSelect[i]]->work[0] = 1;
                    for (j = 0, count = 0; j < playerNum; j++) {
                        count += ready[j] != 0;
                    }
                    if (count == playerNum) {
                        goto selected;
                    }
                }
                if (buttons & 0x4000) {
                    PlaySound(248);
                    for (j = 0, count = 0; j < playerNum; j++) {
                        count += ready[j] == 0;
                    }
                    if (count == playerNum) {
                        for (j = 0; j < playerNum; j++) {
                            espDispOff(minigameHouse_CursorSprite[j]);
                        }
                        Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 0);
                        PlaySound(39);
                        minigameHouse_PageFadeOut(boardObj);
                        minigameHouse_PlayerNumMesGet(text);
                        LoadStringIntoWindow(minigameHouse_BookWin, text, -1, -1);
                        for (j = 32; j < 256; j += 32) {
                            minigameHouse_PageObj->rot.z = j * 90.0f / 256.0f + 270.0f;
                            HuPrcVSleep();
                        }
                        for (i = 0; i < 6; i++) {
                            Hu3DModelAttrChange(minigameHouse_FigureObj[i]->model[0], 4, 4);
                        }
                        Hu3DModelKill(boardObj->model[0]);
                        omDelObj(boardObj);
                        Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
                        while (HuWinStatGet(minigameHouse_BookWin) != 0) {
                            HuPrcVSleep();
                        }
                        goto selectPlayerNum;
                    }
                }
            }
        }
        HuPrcVSleep();
    }
selected:
    HuWinMesClear(minigameHouse_BookWin);
    LoadStringIntoWindow(minigameHouse_BookWin, (void *) 0x47, -1, -1);
    while (HuWinStatGet(minigameHouse_BookWin) != 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < playerNum; i++) {
        minigameHouse_FigureObj[minigameHouse_CharSelect[i]]->work[0] = 2;
        minigameHouse_FigureObj[minigameHouse_CharSelect[i]]->work[2] = i;
    }
    for (i = playerNum; i < 4; i++) {
        minigameHouse_CharSelect[i] = 0;
        for (j = 0; j < 6; j++) {
            if (minigameHouse_CharFreeCheck(i) != 0) {
                break;
            }
            minigameHouse_CharSelect[i]++;
        }
        minigameHouse_CharCursorSet(i, (s16) minigameHouse_CursorSprite[i]);
        ShowBasicSprite(minigameHouse_CursorSprite[i]);
        while (1) {
            buttons = MBSavePadGet();
            minigameHouse_CharCursorMove(GwPlayer[0].port, i, minigameHouse_CursorSprite[i]);
            if (buttons & 0x8000) {
                PlaySound(246);
                minigameHouse_FigureObj[minigameHouse_CharSelect[i]]->work[0] = 1;
                espDispOff(minigameHouse_CursorSprite[i]);
                break;
            }
            if (buttons & 0x4000) {
                PlaySound(248);
                espDispOff(minigameHouse_CursorSprite[i]);
                minigameHouse_CharSelect[i] = -1;
                if (i == playerNum) {
                    for (j = 0; j < 6; j++) {
                        minigameHouse_FigureObj[j]->work[0] = 0;
                    }
                    HuWinMesClear(minigameHouse_BookWin);
                    LoadStringIntoWindow(minigameHouse_BookWin, (void *) 0x49, -1, -1);
                    while (HuWinStatGet(minigameHouse_BookWin) != 0) {
                        HuPrcVSleep();
                    }
                    goto showCursors;
                }
                minigameHouse_FigureObj[minigameHouse_CharSelect[i - 1]]->work[0] = 0;
                i -= 2;
                break;
            }
            HuPrcVSleep();
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[i].character = minigameHouse_CharSelect[i];
    }
    for (i = playerNum; i < 4; i++) {
        minigameHouse_FigureObj[minigameHouse_CharSelect[i]]->work[0] = 2;
        minigameHouse_FigureObj[minigameHouse_CharSelect[i]]->work[2] = i;
    }
    for (i = 0; i < 4; i++) {
        espDispOff(minigameHouse_CursorSprite[i]);
    }
    minigameHouse_PageFadeOut(boardObj);
    for (i = 0; i < 6; i++) {
        if (minigameHouse_FigureObj[i]->work[0] != 2) {
            Hu3DModelAttrChange(minigameHouse_FigureObj[i]->model[0], 4, 4);
        }
    }
    window = HuWinPtrGet(minigameHouse_BookWin);
    SprPosSet(window->sprGrp, 0, 320, window->y);
    Hu3DModelKill(boardObj->model[0]);
    omDelObj(boardObj);
    if (playerNum != 4) {
        sprintf(text, "\x11\n\n\x12\n\x13\n\x14");
        text[(5 - playerNum) * 2] = 0;
        HuWinInsertMesSet(minigameHouse_BookWin, (void *) 0x4C, 0);
        for (i = playerNum, j = 1; i < 4; i++, j++) {
            HuWinInsertMesSet(minigameHouse_BookWin, (void *) (GwPlayer[i].character + 77), j);
        }
        minigameHouse_PageNext(text);
selectLevels:
        for (i = playerNum, j = 0; i < 4; i++, j++) {
            ruleWin[j] = HuWinCreate(189, j * 14 + 60, 74, 20, 0, 0);
            window = HuWinPtrGet(ruleWin[j]);
            window->charTime = 0;
            window->speed = 0;
            SprPosSet(window->sprGrp, 0, 320, window->y);
            SprAttrSet(window->sprGrp, 0, 0x8000);
            HuSprColorSet(window->sprGrp, 2, 0, 109, 183);
            HuSprColorSet(window->sprGrp, 5, 30, 135, 26);
            HuSprColorSet(window->sprGrp, 3, 227, 100, 0);
            HuSprColorSet(window->sprGrp, 4, 215, 46, 66);
            level = houseMgComLevel[i];
            value[j] = level;
            LoadStringIntoWindow(ruleWin[j], (void *) (level + 83), -1, -1);
            while (HuWinStatGet(ruleWin[j]) != 0) {
                HuPrcVSleep();
            }
            HuSprAlphaSet(window->sprGrp, 1, 0);
        }
        for (i = playerNum, j = 0; i < 4; i++, j++) {
            window = HuWinPtrGet(ruleWin[j]);
            SprPosSet(window->sprGrp, 0, window->x, window->y);
        }
        count = 0;
        minigameHouse_ArrowOn();
        while (1) {
            buttons = MBSavePadGet();
            if (buttons & 0x8000) {
                PlaySound(246);
                break;
            }
            if (buttons & 0x4000) {
                PlaySound(248);
                minigameHouse_ArrowOff();
                for (j = 0, i = playerNum; i < 4; i++, j++) {
                    HuWinKill(ruleWin[j]);
                }
                boardObj = minigameHouse_CharPageOpen();
                goto selectCharacters;
            }
            if (buttons & 0x800) {
                PlaySound(245);
                if (--count < 0) {
                    count = 0;
                }
            }
            if (buttons & 0x400) {
                PlaySound(245);
                count++;
                if (count + playerNum >= 4) {
                    count = 3 - playerNum;
                }
            }
            if (buttons & 0x200) {
                if (houseMgComLevel[count + playerNum] != 0) {
                    houseMgComLevel[count + playerNum]--;
                } else {
                    houseMgComLevel[count + playerNum] = 3;
                }
            }
            if (buttons & 0x100) {
                houseMgComLevel[count + playerNum]++;
                if (houseMgComLevel[count + playerNum] >= 4) {
                    houseMgComLevel[count + playerNum] = 0;
                }
            }
            if (value[count] != houseMgComLevel[count + playerNum]) {
                PlaySound(245);
                HuWinMesClear(ruleWin[count]);
                LoadStringIntoWindow(ruleWin[count], (void *) (houseMgComLevel[count + playerNum] + 83), -1, -1);
            }
            value[count] = houseMgComLevel[count + playerNum];
            minigameHouse_ArrowPosSet(6, 193, count * 14 + 69);
            HuPrcVSleep();
        }
        minigameHouse_ArrowOff();
        for (j = 0, i = playerNum; i < 4; i++, j++) {
            GwPlayer[i].cpu_difficulty = houseMgComLevel[i];
            HuWinKill(ruleWin[j]);
        }
        minigameHouse_PageFadeOut(NULL);
    }
    minigameHouse_PageNext((void *) 0x5D);
selectRules:
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrChange(minigameHouse_FigureObj[minigameHouse_CharSelect[i]]->model[0], 4, 0);
    }
    for (i = 0; i < 5; i++) {
        ruleWin[i] = HuWinCreate(140, i * 28 + 46, 100, 20, 0, 0);
        window = HuWinPtrGet(ruleWin[i]);
        window->charTime = 0;
        window->speed = 0;
        SprPosSet(window->sprGrp, 0, 320, window->y);
        SprAttrSet(window->sprGrp, 0, 0x8000);
        HuSprColorSet(window->sprGrp, 8, 88, 56, 194);
        minigameHouse_RuleMesSet(ruleWin[i], i);
        while (HuWinStatGet(ruleWin[i]) != 0) {
            HuPrcVSleep();
        }
        HuSprAlphaSet(window->sprGrp, 1, 0);
    }
    for (i = 0; i < 5; i++) {
        window = HuWinPtrGet(ruleWin[i]);
        SprPosSet(window->sprGrp, 0, window->x, window->y);
    }
    count = 0;
    minigameHouse_ArrowOn();
    rulePrev = houseMgResult;
    while (1) {
        buttons = MBSavePadGet();
        if (buttons & 0x8000) {
            PlaySound(246);
            break;
        }
        if (buttons & 0x4000) {
            PlaySound(248);
            minigameHouse_ArrowOff();
            for (i = 0; i < 5; i++) {
                HuWinKill(ruleWin[i]);
            }
            if (playerNum == 4) {
                boardObj = minigameHouse_CharPageOpen();
                goto selectCharacters;
            }
            Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 0);
            PlaySound(39);
            minigameHouse_PageFadeOut(NULL);
            sprintf(text, "\x11\n\n\x12\n\x13\n\x14");
            text[(5 - playerNum) * 2] = 0;
            HuWinInsertMesSet(minigameHouse_BookWin, (void *) 0x4C, 0);
            for (i = playerNum, j = 1; i < 4; i++, j++) {
                HuWinInsertMesSet(minigameHouse_BookWin, (void *) (GwPlayer[i].character + 77), j);
            }
            LoadStringIntoWindow(minigameHouse_BookWin, text, -1, -1);
            for (j = 32; j < 256; j += 32) {
                minigameHouse_PageObj->rot.z = j * 90.0f / 256.0f + 270.0f;
                HuPrcVSleep();
            }
            Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
            while (HuWinStatGet(minigameHouse_BookWin) != 0) {
                HuPrcVSleep();
            }
            minigameHouse_PageFadeIn(NULL);
            goto selectLevels;
        }
        if (buttons & 0x800) {
            PlaySound(245);
            if (--count < 0) {
                count = 0;
            }
        }
        if (buttons & 0x400) {
            PlaySound(245);
            if (++count >= 5) {
                count = 4;
            }
        }
        if (buttons & 0x200) {
            if (count != 0) {
                houseMgResult ^= 8 << count;
            } else if (houseMgResult & 0xF) {
                houseMgResult--;
            } else {
                houseMgResult = (houseMgResult & 0xF0) | 3;
            }
        }
        if (buttons & 0x100) {
            if (count != 0) {
                houseMgResult ^= 8 << count;
            } else if ((houseMgResult & 0xF) < 3) {
                houseMgResult++;
            } else {
                houseMgResult &= 0xF0;
            }
        }
        if (rulePrev != houseMgResult) {
            PlaySound(245);
            HuWinMesClear(ruleWin[count]);
            minigameHouse_RuleMesSet(ruleWin[count], count);
        }
        rulePrev = houseMgResult;
        if (count == 0) {
            j = 4;
        } else if (count == 1) {
            j = 9;
        } else {
            j = 2;
        }
        minigameHouse_ArrowPosSet(j, 144, count * 28 + 55);
        HuPrcVSleep();
    }
    minigameHouse_ArrowOff();
    for (i = 0; i < 5; i++) {
        HuWinKill(ruleWin[i]);
    }
    minigameHouse_PageFadeOut(NULL);
    minigameHouse_PageNext((void *) 0x66);
selectType:
    houseMgPlayType = HuWinChoiceWait(minigameHouse_BookWin, 0, 0);
    if (houseMgPlayType < 0) {
        Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 0);
        PlaySound(39);
        minigameHouse_PageFadeOut(NULL);
        LoadStringIntoWindow(minigameHouse_BookWin, (void *) 0x5D, -1, -1);
        for (j = 32; j < 256; j += 32) {
            minigameHouse_PageObj->rot.z = j * 90.0f / 256.0f + 270.0f;
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
        while (HuWinStatGet(minigameHouse_BookWin) != 0) {
            HuPrcVSleep();
        }
        goto openRules;
    }
    // Rule bits: 0 to 3 = number of minigames, 0x10 = the game chooses them, 0x20 = instructions, 0x40 = results, 0x80
    // = no winner.
    if (houseMgResult & 0x10) {
        if (minigameHouse_MgNumCheck(houseMgPlayType) != 0) {
            PlaySound(249);
            if ((houseMgPlayType == 0) | (houseMgPlayType == 3)) {
                sprintf(text, "Will you buy\x05 5\x08 more of\nthis kind of game\xC3\xFF");
            } else {
                sprintf(text, "Will you buy\x05 3\x08 more of\nthis kind of game\xC3\xFF");
            }
            minigameHouse_MessWin = TownWinCreate();
            LoadStringIntoWindow(minigameHouse_MessWin, text, -1, -1);
            while (HuWinStatGet(minigameHouse_MessWin) != 0) {
                HuPrcVSleep();
            }
            HuWinKill(minigameHouse_MessWin);
            goto selectType;
        }
    }
    if (!(houseMgResult & 0x10)) {
        minigameHouse_PageFadeOut(NULL);
        minigameHouse_CameraSet(9);
        HuPrcSleep(10);
        HuWinPtrGet(minigameHouse_BookWin)->x = 162;
        turns = houseMgResult & 0xF;
        turns = turns * 2 + 1;
        listWin = HuWinCreate(24, 40, 129, turns * 14 + 6, 0, 0);
        HuWinMesSpeedSet(listWin, 0);
        page = minigameHouse_PageFirstGet();
        minigameHouse_PageMesMake(minigameHouse_BookWin, page, text);
        minigameHouse_PageNext(text);
        for (i = 0; i < turns; i++) {
selectGame:
            Hu3DModelAttrChange(minigameHouse_TvObj->model[1], 4, 4);
            j = minigameHouse_MgSelect(&page);
            if (j == 0) {
                if (i != 0) {
                    i--;
                    minigameHouse_ListBack(listWin, i);
                    i--;
                    continue;
                }
                HuWinKill(listWin);
                Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 0);
                PlaySound(39);
                minigameHouse_PageFadeOut(NULL);
                minigameHouse_CameraSet(3);
                HuPrcSleep(10);
                HuWinPtrGet(minigameHouse_BookWin)->x = 130;
                LoadStringIntoWindow(minigameHouse_BookWin, (void *) 0x66, -1, -1);
                for (j = 32; j < 256; j += 32) {
                    minigameHouse_PageObj->rot.z = j * 90.0f / 256.0f + 270.0f;
                    HuPrcVSleep();
                }
                Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
                while (HuWinStatGet(minigameHouse_BookWin) != 0) {
                    HuPrcVSleep();
                }
                goto openType;
            }
            window = HuWinPtrGet(minigameHouse_BookWin);
            if (GWMgBuyCheck(j - 1) == 0) {
                minigameHouse_MessWin = TownWinCreate();
                LoadStringIntoWindow(minigameHouse_MessWin, (void *) 0x6A, -1, -1);
                while (HuWinStatGet(minigameHouse_MessWin) != 0) {
                    HuPrcVSleep();
                }
                if ((s32) GwCommon.coinNum < 10) {
                    HuWinKill(minigameHouse_MessWin);
                    window->cursorStat = 0;
                    goto selectGame;
                }
                if (TownWinChoiceExec(107, minigameHouse_MessWin) != 0) {
                    HuWinKill(minigameHouse_MessWin);
                    GwCommon.coinNum -= 10;
                } else {
                    HuWinKill(minigameHouse_MessWin);
                    window->cursorStat = 0;
                    HuPrcVSleep();
                    goto selectGame;
                }
            } else if (ContBtn[GwPlayer[0].port] & 0x1000) {
                for (; i < turns - 1; i++) {
                    houseMgListTbl[i] = j;
                    sprintf(minigameHouse_ListName[i].name, "%s", minigameHouse_MgNameGet(j - 1));
                    HuWinInsertMesSet(listWin, minigameHouse_ListName[i].name, i);
                }
            }
            window->cursorStat = 0;
            houseMgListTbl[i] = j;
            sprintf(minigameHouse_ListName[i].name, "%s", minigameHouse_MgNameGet(j - 1));
            HuWinInsertMesSet(listWin, minigameHouse_ListName[i].name, i);
            HuWinMesClear(listWin);
            LoadStringIntoWindow(listWin, "\x11\n\x12\n\x13\n\x14\n\x15\n\x16\n\x17", -1, -1);
            while (HuWinStatGet(listWin) != 0) {
                HuPrcVSleep();
            }
        }
    }
    if (houseMgPlayType == 1 || houseMgPlayType == 2) {
        minigameHouse_PageFadeOut(NULL);
        if (houseMgResult & 0x10) {
            minigameHouse_CameraSet(9);
            HuPrcSleep(10);
            HuWinPtrGet(minigameHouse_BookWin)->x = 162;
        }
        if (minigameHouse_GroupSelect() != 0) {
            if (houseMgResult & 0x10) {
                LoadStringIntoWindow(minigameHouse_BookWin, (void *) 0x66, -1, -1);
                for (i = 32; i < 256; i += 32) {
                    minigameHouse_PageObj->rot.z = i * 90.0f / 256.0f + 270.0f;
                    HuPrcVSleep();
                }
                Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
                minigameHouse_CameraSet(3);
                HuPrcSleep(15);
                HuWinPtrGet(minigameHouse_BookWin)->x = 130;
openType:
                minigameHouse_PageFadeIn(NULL);
                goto selectType;
            }
            minigameHouse_PageMesMake(minigameHouse_BookWin, page, text);
            LoadStringIntoWindow(minigameHouse_BookWin, text, -1, -1);
            for (i = 32; i < 256; i += 32) {
                minigameHouse_PageObj->rot.z = i * 90.0f / 256.0f + 270.0f;
                HuPrcVSleep();
            }
            Hu3DModelAttrChange(minigameHouse_PageObj->model[0], 4, 4);
            minigameHouse_PageFadeIn(NULL);
            goto reopenList;
        }
    } else {
        for (i = 0; i < 4; i++) {
            GwPlayer[i].group = i;
        }
        minigameHouse_MessWin = TownWinCreate();
        if (TownWinChoiceExec(75, minigameHouse_MessWin) == 0) {
            HuWinKill(minigameHouse_MessWin);
            HuPrcVSleep();
            HuWinPtrGet(minigameHouse_BookWin)->cursorStat = 0;
            if (houseMgResult & 0x10) {
                goto selectType;
            }
reopenList:
            HuWinKill(listWin);
            listWin = HuWinCreate(24, 40, 129, turns * 14 + 6, 0, 0);
            HuWinMesSpeedSet(listWin, 0);
            i = turns - 1;
            minigameHouse_ListBack(listWin, i);
            goto selectGame;
        }
        HuWinKill(minigameHouse_MessWin);
    }
    HuWinKill(minigameHouse_BookWin);
    if (!(houseMgResult & 0x10)) {
        HuWinKill(listWin);
    }
    houseMgReturnF = (houseMgResult & 0xF) * 2 + 2;
    if (houseMgResult & 0x20) {
        GwSystem.minigameExplanation = 1;
    } else {
        GwSystem.minigameExplanation = 0;
    }
    if (houseMgResult & 0x40) {
        SetBoardFeatureFlag(FLAG_HOUSE_RESULT);
    } else {
        ClearBoardFeatureFlag(FLAG_HOUSE_RESULT);
    }
    MBMgCallHisInit();
    for (i = 0; i < 4; i++) {
        GwPlayer[i].stars = 0;
        GwPlayer[i].coins_mg = 0;
        GwPlayer[i].coins = 0;
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrChange(minigameHouse_FigureObj[i]->model[0], 4, 4);
        minigameHouse_FigureObj[i]->work[0] = 0;
    }
    minigameHouse_CameraSet(4);
    HuPrcSleep(30);
    gameWin = HuWinCreate(112, 40, 96, 20, 0, 0);
    HuWinMesSpeedSet(gameWin, 0);
    sprintf(label, "%d", (houseMgResult & 0xF) * 2 + 1);
    HuWinInsertMesSet(gameWin, label, 0);
    mes = HuStrRead(103);
    sprintf(text, "%s", mes);
    HuStrFree(mes);
    text[10] = 0;
    LoadStringIntoWindow(gameWin, text, -1, -1);
    while (HuWinStatGet(gameWin) != 0) {
        HuPrcVSleep();
    }
play:
    minigameHouse_GroupSet();
    // All minigames of the set were played: shows the winners.
    if (--houseMgReturnF == 0) {
        if (!(houseMgResult & 0x80)) {
            count = minigameHouse_WinnerGet(value, 80);
            switch (count) {
                case 1:
                    gmes = GMesCreate(4, value[0]);
                    break;
                case 2:
                    gmes = GMesCreate(15, value[0], value[1]);
                    break;
                case 3:
                    gmes = GMesCreate(19, value[0], value[1], value[2]);
                    break;
                default:
                    gmes = GMesCreate(17);
                    break;
            }
            for (i = 0; i < count; i++) {
                minigameHouse_WinnerFace[i]->attr &= ~2;
                seNo = PlaySound((s16) (value[i] + 1062));
                while (HuSndSeStateGet(seNo) != 0) {
                    HuPrcVSleep();
                }
            }
            if (count != 0) {
                PlaySound(1055);
            }
            GMesMaxWaitSet(120);
            while (GMesWait() != 0) {
                HuPrcVSleep();
            }
            for (i = 0; i < count; i++) {
                MBCharFilmKill(minigameHouse_WinnerFace[i]);
            }
            GMesKill(gmes);
            WipeColorSet(0, 0, 0);
            InitFadeOut(1, 20);
            HuAudSeqFadeOut(60);
            while (WipeStatGet() != 0) {
                HuPrcVSleep();
            }
            minigameHouse_CameraSet(2);
            HuPrcSleep(20);
            PlayMusic(7);
            SetFadeInTypeAndTime(255, 10);
            while (WipeStatGet() != 0) {
                HuPrcVSleep();
            }
        }
        if (GWMgBuyCheck(GwSystem.mgNo) == 0) {
            minigameHouse_MgBuyAsk();
        }
        // A hidden 1-player minigame is added.
        if (_CheckFlag(FLAG_MAZE_1_CLEAR) != 0 && _CheckFlag(FLAG_MAZE_2_CLEAR) != 0 && GWMgBuyCheck(53) == 0) {
            if (houseMgResult & 0x80) {
                minigameHouse_CameraSet(2);
                HuPrcSleep(20);
            }
            Hu3DMotionShiftSet(minigameHouse_NokoObj->model[0], minigameHouse_NokoObj->motion[1], 0, 10, 2);
            minigameHouse_MessWin = TownWinCreate();
            LoadStringIntoWindow(minigameHouse_MessWin, (void *) 0x84, -1, -1);
            while (HuWinStatGet(minigameHouse_MessWin) != 0) {
                HuPrcVSleep();
            }
            GWMgBuySet(53);
            HuWinKill(minigameHouse_MessWin);
        }
        Hu3DModelAttrChange(minigameHouse_TvObj->model[1], 4, 4);
        minigameHouse_BookOpen();
        minigameHouse_CameraSet(3);
        for (i = 0; i < 4; i++) {
            minigameHouse_CharSelect[i] = GwPlayer[i].character;
            minigameHouse_FigureObj[minigameHouse_CharSelect[i]]->work[0] = 2;
            minigameHouse_FigureObj[minigameHouse_CharSelect[i]]->work[2] = i;
        }
        minigameHouse_BookWinCreate();
        HuPrcSleep(30);
        window = HuWinPtrGet(minigameHouse_BookWin);
        SprPosSet(window->sprGrp, 0, 320, window->y);
        LoadStringIntoWindow(minigameHouse_BookWin, (void *) 0x5D, -1, -1);
        while (HuWinStatGet(minigameHouse_BookWin) != 0) {
            HuPrcVSleep();
        }
        HuSprAlphaSet(window->sprGrp, 1, 0);
openRules:
        minigameHouse_PageFadeIn(NULL);
        goto selectRules;
    }
    if (houseMgResult & 0x10) {
        MBMgCallInit();
        MBMgCallHouseCreate(houseMgPlayType);
        while (GwSystem.mgNo == -1) {
            HuPrcVSleep();
        }
        MBMgCallClose();
    } else {
        i = houseMgResult & 0xF;
        i = i * 2 + 1 - houseMgReturnF;
        GWMgNoSet(houseMgListTbl[i] - 1);
    }
    // Some minigames cost coins, so the players get enough to start with.
    switch (GwSystem.mgNo) {
        case 28:
        case 52:
            for (i = 0; i < 4; i++) {
                GwPlayer[i].coins += 5;
            }
            break;
        case 35:
            for (i = 0; i < 4; i++) {
                if (GwPlayer[i].group != 0) {
                    GwPlayer[i].coins += 45;
                } else {
                    GwPlayer[i].coins += 35;
                }
            }
            break;
        case 17:
            for (i = 0; i < 4; i++) {
                if (GwPlayer[i].group != 0) {
                    GwPlayer[i].coins += 5;
                }
            }
            break;
        case 16:
            for (i = 0; i < 4; i++) {
                if (GwPlayer[i].group == 0) {
                    GwPlayer[i].coins += 20;
                }
            }
            break;
        case 31:
        case 50:
        case 51:
            for (i = 0; i < 4; i++) {
                GwPlayer[i].coins += 15;
            }
            break;
    }
    minigameHouse_TvPictureSet(GwSystem.mgNo);
    Hu3DModelAttrChange(minigameHouse_TvObj->model[1], 4, 0);
    SprPosSet(font.strGId[GMesFontCreate(&font, "PRESS ANY BUTTON", 0, -1, -1)], 0, 160, 196);
    while (!(MBSavePadGet() & 0xD000)) {
        HuPrcVSleep();
    }
    minigameHouse_ExitMode = 1;
    while (1) {
        HuPrcVSleep();
    }
}
