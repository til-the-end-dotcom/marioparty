// Minigame instructions: the zooming board, the television with a picture of the minigame, the title, the pages with
// the rules, and the start of the minigame.

#include "common.h"
#include "MinigameInstructions.h"

// type: 0 = one player, 1 = everybody for himself, 2 = two against two, 3 = one against three. controlMes2 is the page
// for the second side, 0 = none. readyF 0 shows "in development".
typedef struct MgInfo {
    s32 ovl;
    u8 type;
    s32 pictureFile;
    u16 controlMes;
    u16 controlMes2;
    u8 readyF;
} MgInfo;

// One entry for each minigame number.
MgInfo minigameInstructions_MgInfoTbl[] = {
    { 0, 0, 0xB001E, 922, 0, 1 },
    { 1, 0, 0xB001F, 923, 0, 1 },
    { 2, 0, 0xB0020, 924, 0, 1 },
    { 3, 1, 0xB0021, 925, 0, 1 },
    { 4, 1, 0xB0022, 926, 0, 1 },
    { 5, 0, 0xB0023, 927, 0, 1 },
    { 37, 1, 0xB0042, 964, 0, 1 },
    { 7, 1, 0xB0025, 929, 0, 1 },
    { 37, 1, 0xB0042, 964, 0, 1 },
    { 9, 3, 0xB0026, 931, 0, 1 },
    { 10, 0, 0xB0027, 932, 0, 1 },
    { 11, 1, 0xB0028, 933, 0, 1 },
    { 12, 0, 0xB0029, 934, 0, 1 },
    { 13, 1, 0xB002A, 935, 0, 1 },
    { 14, 1, 0xB002B, 936, 0, 1 },
    { 15, 0, 0xB002C, 937, 0, 1 },
    { 16, 3, 0xB002D, 938, 939, 1 },
    { 17, 3, 0xB002E, 940, 941, 1 },
    { 18, 0, 0xB002F, 942, 0, 1 },
    { 19, 1, 0xB0030, 943, 0, 1 },
    { 20, 1, 0xB0031, 944, 0, 1 },
    { 21, 3, 0xB0032, 945, 946, 1 },
    { 22, 1, 0xB0033, 947, 0, 1 },
    { 23, 1, 0xB0034, 948, 0, 1 },
    { 24, 1, 0xB0035, 949, 0, 1 },
    { 25, 0, 0xB0036, 950, 0, 1 },
    { 26, 1, 0xB0037, 951, 0, 1 },
    { 52, 0, 0xB0051, 984, 0, 1 },
    { 28, 1, 0xB0039, 953, 0, 1 },
    { 29, 2, 0xB003A, 954, 0, 1 },
    { 30, 1, 0xB003B, 955, 0, 1 },
    { 31, 3, 0xB003C, 956, 957, 1 },
    { 32, 0, 0xB003D, 958, 0, 1 },
    { 33, 1, 0xB003E, 959, 0, 1 },
    { 34, 1, 0xB003F, 960, 0, 1 },
    { 35, 3, 0xB0040, 961, 962, 1 },
    { 52, 0, 0xB0052, 984, 0, 1 },
    { 37, 1, 0xB0042, 964, 0, 1 },
    { 38, 1, 0xB0043, 965, 0, 1 },
    { 39, 2, 0xB0044, 966, 0, 1 },
    { 40, 1, 0xB0045, 967, 0, 1 },
    { 41, 0, 0xB0046, 968, 0, 1 },
    { 42, 2, 0xB0047, 969, 970, 1 },
    { 43, 1, 0xB0048, 971, 0, 1 },
    { 44, 1, 0xB0049, 972, 0, 1 },
    { 45, 1, 0xB004A, 973, 974, 1 },
    { 46, 1, 0xB004B, 975, 0, 1 },
    { 47, 2, 0xB004C, 976, 0, 1 },
    { 52, 1, 0xB001D, 977, 0, 0 },
    { 48, 2, 0xB004D, 978, 979, 1 },
    { 49, 3, 0xB004E, 980, 981, 1 },
    { 50, 3, 0xB004F, 982, 0, 1 },
    { 51, 3, 0xB0050, 983, 0, 1 },
    { 52, 0, 0xB0053, 984, 0, 1 },
    { 36, 3, 0xB0041, 985, 986, 1 },
    { 27, 1, 0xB0038, 987, 0, 1 }
};

u8 minigameInstructions_GuideReadyF = 0;

s16 HuWinSprAdd(s16 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4);
HmfNodeData *Hu3DModelObjGroupGet(s16 arg0, s8 *arg1);
void Hu3DMotionCopy(s16 modelId, s16 srcId);

void GWMgUnlockSet(s16 arg0);
void hvqMpsInit1(void);
void minigameInstructions_GameStart(void);
void minigameInstructions_ScreenMain(void);
void minigameInstructions_ActorManMain(void);
void minigameInstructions_CameraUpdate(omObjData *obj);
void minigameInstructions_GroupSet(s16 arg0);
void minigameInstructions_ComPadClear(void);
void minigameInstructions_IslandGroupSet(s16 arg0);
extern s8 omSysPauseEnableFlag;
extern s16 minigameInstructions_GameStartF;
extern s16 minigameInstructions_ExitF;
extern omObjData* minigameInstructions_MainObj;
extern s16 minigameInstructions_MesWin;
// Flag 0x45 at the start of the screen.
extern s16 minigameInstructions_BowserGameF;
extern s16 D_8010F4E2_MinigameInstructions;
extern void* minigameInstructions_PictureBuf;
extern s16 minigameInstructions_MgType;
// -1 while the screen runs, 0 after START.
extern s16 minigameInstructions_PlayF;
extern u16 minigameInstructions_MgNo;
// Player who plays a one-player minigame.
extern s16 minigameInstructions_SinglePlayer;
void minigameInstructions_MainObjInit(omObjData *arg0);
void minigameInstructions_ExitWatch(omObjData*);

// Goes straight to the minigame if explanations are switched off.
void minigameInstructions_Init(void) {
    omObjData* obj;
    s32 i;

    InitCameras(1);
    Hu3DAnimInit(1);
    HmfSprInit(0x19);
    omInitObjMan(0x32, 0x14);
    omSysObjInit();
    HuWinInit();
    omSysPauseEnableFlag = 1;
    minigameInstructions_MgNo = GwSystem.mgNo;
    minigameInstructions_MgType = minigameInstructions_MgInfoTbl[GwSystem.mgNo].type;
    if (_CheckFlag(FLAG_ISLAND) != 0) {
        minigameInstructions_IslandGroupSet((s16) minigameInstructions_MgNo);
    } else {
        minigameInstructions_GroupSet((s16) minigameInstructions_MgNo);
    }
    GWMgUnlockSet(-1);
    minigameInstructions_BowserGameF = _CheckFlag(FLAG_BOWSER_GAME);
    if (GwSystem.minigameExplanation == 1) {
        minigameInstructions_GameStart();
        return;
    }
    obj = omAddObj(0x7FDA, 0U, 0U, -1, minigameInstructions_CameraUpdate);
    omSetStatBit(obj, 0xA0);
    omAddObj(0x2710, 0U, 0U, -1, &minigameInstructions_ExitWatch);
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2000.0f;
    Center.x = Center.y = Center.z = 0.0f;
    Hu3DCamSetPerspective(0, 10.0f, 80.0f, 8000.0f);
    minigameInstructions_CameraUpdate(obj);
    HmfLightMaxSet(3);
    HmfLightColorSet(0U, 0x78U, 0x78U, 0x78U);
    HmfLightColorSet(1U, 0x40U, 0x40U, 0x60U);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2U, 0U, 0U, 0U);
    HmfLightColorSet(3U, 0U, 0U, 0U);
    minigameInstructions_MainObj = omAddObj(0x3E8, 0xAU, 0xAU, -1, &minigameInstructions_MainObjInit);
    omAddPrcObj(minigameInstructions_ScreenMain, 0x3F00U, 0x800, 0);
    omAddPrcObj(minigameInstructions_ComPadClear, 0x3F00U, 0x800, 0);
    minigameInstructions_GameStartF = 0;
    minigameInstructions_ExitF = 0;
    minigameInstructions_PlayF = -1;
    minigameInstructions_MesWin = -1;
    D_8010F4E2_MinigameInstructions = -1;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    minigameInstructions_SinglePlayer = i;
    omAddPrcObj(minigameInstructions_ActorManMain, 0x3F00, 0x800, 0);
    GMesPreload("\x82\xA0\x83\x41\x81\x49", 0); // "あア！"
    hvqMpsInit1();
    minigameInstructions_PictureBuf = HuMemAllocTag(0x1040, 0x7918);
}

void minigameInstructions_Entry1(void) {
}

void minigameInstructions_MainObjMain(void);

void minigameInstructions_MainObjInit(omObjData *obj) {
    *obj->model = -1;
    obj->func_ptr = minigameInstructions_MainObjMain;
}

// Waits until the television has filled the screen.
void minigameInstructions_MainObjMain(void) {
    if (minigameInstructions_GameStartF == 1) {
        if (minigameInstructions_MesWin != -1) {
            HuWinStyledKill(minigameInstructions_MesWin);
        }
        minigameInstructions_GameStart();
    }
}

// Calls the minigame and sets the overlay that follows it: the result scene of the island, of Mini-Game Stadium and
// Minigame House, or of the board game.
void minigameInstructions_GameStart(void) {
    HuWinAllKill();
    if (_CheckFlag(FLAG_ISLAND) != 0) {
        if (_CheckFlag(FLAG_ISLAND_GOAL) == 0) {
            omOvlCallEx(minigameInstructions_MgInfoTbl[(s16) minigameInstructions_MgNo].ovl, 0, 0x14);
            omOvlHisChg(1, 0x7D, 0, 0x92);
            return;
        }
    } else if (_CheckFlag(FLAG_STADIUM) != 0 || _CheckFlag(FLAG_HOUSE) != 0) {
        if (minigameInstructions_BowserGameF == 0 && _CheckFlag(FLAG_HOUSE_RESULT) == 0) {
            omOvlCallEx(minigameInstructions_MgInfoTbl[(s16) minigameInstructions_MgNo].ovl, 0, 0x14);
            omOvlHisChg(1, 0x7B, 0, 0x92);
            return;
        }
    } else if (minigameInstructions_BowserGameF == 0 && _CheckFlag(FLAG_HOUSE_RESULT) == 0) {
        omOvlCallEx(minigameInstructions_MgInfoTbl[(s16) minigameInstructions_MgNo].ovl, 0, 0x14);
        omOvlHisChg(1, 0x7C, 0, 0x14);
        return;
    }
    omOvlGotoEx(minigameInstructions_MgInfoTbl[(s16) minigameInstructions_MgNo].ovl, 0, 0x14);
}

extern u16 minigameInstructions_BackSpr;
// Counts the television and the guide when they have arrived.
extern s16 minigameInstructions_ReadyNum;
// Up to two lines.
extern GAMEMES minigameInstructions_TitleMes[];
void GMesMaxTimeGet(s16 arg0, s16 arg1);
void Hu3DCamScreenTo3D(s16 index, f32 arg1, Vec3f* arg2, Vec3f* arg3);
void minigameInstructions_TvMain(void);
void minigameInstructions_GuideMain(void);
void minigameInstructions_MesMain(void);
void minigameInstructions_TitleCreate(s16 arg0);
void minigameInstructions_TitleShow(void);
void minigameInstructions_StartSprMain(void);

// Zooms the board in, builds the background, the logo and the title board, and moves the title away after START.
void minigameInstructions_ScreenMain(void) {
    Vec2f screen;
    Vec pos;
    Process *process;
    f32 scale = 0.0f;
    f32 angle;
    f32 speed;
    f32 t;
    s16 model = 0;
    s16 logo;
    s16 i;
    s16 j;
    s16 frames;
    s16 alpha;

    if (minigameInstructions_BowserGameF == 0 && _CheckFlag(FLAG_ISLAND_GOAL) == 0) {
        model = LoadFormFile(0x90006, 649);
        Hu3DModelColorChangeInit(model);
        Hu3DModelDynamicFree(model);
        Hu3DModelTPLvlSet(model, 255);
        Hu3DMotionAttrChange(model, 2, 2);
        HmfModelObjAttrSet(model, 0x600, 0x200);
        SetFadeInTypeAndTime(0, 16);
        scale = 0.1f;
        Hu3DModelScaleSet(model, scale, scale, scale);
        PlaySound(56);
        frames = 0;
        do {
            HuPrcVSleep();
            frames++;
            scale += 0.2f;
            Hu3DModelScaleSet(model, scale, scale, scale);
        } while (scale < 2.0f);
        speed = 1.0f;
        angle = 0.0f;
        do {
            frames++;
            HuPrcVSleep();
            scale += 0.1f;
            angle += speed;
            speed += 1.0f;
            Hu3DModelScaleSet(model, scale, scale, scale);
            Hu3DModelRotSet(model, -angle, 0.0f, 0.0f);
        } while (angle < 180.0f);
    } else {
        frames = 37;
    }
    HuPrcSleep(38 - frames);
    PlayMusic(21);
    minigameInstructions_BackSpr = InitEspriteSlot((s16) InitSprite(0xB0002), 0, 1);
    SetBasicSpritePos(minigameInstructions_BackSpr, 160, 120);
    SetBasicSpriteSize(minigameInstructions_BackSpr, 2.0f, 2.0f);
    espAttrSet(minigameInstructions_BackSpr, 0x4008);
    logo = LoadFormFile(0xB000A, 665);
    screen.x = 160.0f;
    screen.y = 281.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(logo, pos.x, pos.y, 57.0f);
    Hu3DModelScaleSet(logo, 2.1f, 2.1f, 2.1f);
    logo = LoadFormFile(0xB000B, 665);
    screen.x = 160.0f;
    screen.y = 280.0f;
    Hu3DCamScreenTo3D(0, CZoom + -130.0f, (Vec *) &screen, &pos);
    Hu3DModelPosSet(logo, pos.x, pos.y, -130.0f);
    Hu3DModelScaleSet(logo, 2.2f, 2.2f, 2.2f);
    if (minigameInstructions_BowserGameF == 0 && _CheckFlag(FLAG_ISLAND_GOAL) == 0) {
        alpha = 255;
        do {
            HuPrcVSleep();
            scale += 0.2f;
            Hu3DModelScaleSet(model, scale, scale, scale);
            alpha -= 20;
            Hu3DModelTPLvlSet(model, alpha);
        } while (alpha > 0);
        Hu3DModelKill(model);
    } else {
        if (_CheckFlag(FLAG_ISLAND_GOAL) != 0) {
            SetFadeInTypeAndTime(0, 16);
        } else {
            SetFadeInTypeAndTime(3, 16);
        }
    }
    model = LoadFormFile(0xB0004, 649);
    Hu3DMotionAttrChange(model, 2, 2);
    Hu3DModelScaleSet(model, 0.0f, 0.0f, 0.0f);
    omAddPrcObj(minigameInstructions_TvMain, 0x3F00, 0x800, 0);
    omAddPrcObj(minigameInstructions_GuideMain, 0x3F00, 0x800, 0);
    omAddPrcObj(minigameInstructions_MesMain, 0x3F00, 0x800, 0);
    process = omAddPrcObj(minigameInstructions_StartSprMain, 0x3F00, 0x800, 0);
    process->user_data = HuMemAllocTag(20, 31000);
    minigameInstructions_TitleCreate(minigameInstructions_MgNo);
    HuPrcVSleep();
    minigameInstructions_ReadyNum = 0;
    for (i = 0; i < 16; i++) {
        HuPrcVSleep();
        screen.x = 80.0f;
        screen.y = 55.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        t = i / 15.0f;
        pos.x = t * pos.x;
        pos.y = t * pos.y;
        Hu3DModelPosSet(model, pos.x, pos.y, 0.0f);
        t *= 0.3f;
        Hu3DModelScaleSet(model, t, t, t);
    }
    while (minigameInstructions_ReadyNum < 2) {
        HuPrcVSleep();
    }
    angle = 0.0f;
    do {
        HuPrcVSleep();
        angle += 18.0f;
        Hu3DModelRotSet(model, 0.0f, angle, 0.0f);
    } while (angle <= 180.0);
    HuPrcSleep(4);
    minigameInstructions_TitleShow();
    if (minigameInstructions_MgInfoTbl[(s16) minigameInstructions_MgNo].readyF == 0) {
        GMesMaxTimeGet(GMesCreate(6, "\x82\xA9\x82\xA2\x82\xCD\x82\xC2\x82\xBF\x82\xE3\x82\xA4", 160, 120, 2.0, 2.0, 0), 32000); // "かいはつちゅう"
    }
    do {
        HuPrcVSleep();
    } while (minigameInstructions_PlayF != 0);
    screen.x = 90.0f;
    screen.y = 50.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        for (j = 0; j < 2; j++) {
            if (minigameInstructions_TitleMes[j].step != -1) {
                minigameInstructions_TitleMes[j].x -= 0.4f;
                minigameInstructions_TitleMes[j].y -= 1.6f;
                SprPosSet(minigameInstructions_TitleMes[j].strGId[minigameInstructions_TitleMes[j].step], 0, minigameInstructions_TitleMes[j].x, minigameInstructions_TitleMes[j].y);
            }
        }
        screen.x -= 0.4f;
        screen.y -= 1.6f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(model, pos.x, pos.y, 0.0f);
    }
    while (1) {
        HuPrcVSleep();
    }
}

void minigameInstructions_TvPictureSet(s16 arg0, s16 arg1);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);

// The television. After START it flies towards the viewer and the screen turns white.
void minigameInstructions_TvMain(void) {
    Vec2f screen;
    Vec pos;
    s16 i;
    s16 player;
    s16 model = LoadFormFile(0xB0008, 0x289);
    f32 t;
    f32 z;
    f32 x;
    f32 y;

    Hu3DModelScaleSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DMotionAttrChange(model, 2, 2);
    minigameInstructions_TvPictureSet(model, minigameInstructions_MgNo);
    HuPrcSleep(13);
    for (i = 0; i < 16; i++) {
        HuPrcVSleep();
        Hu3DModelTPLvlSet(model, 0xFF);
        screen.x = 290.0f;
        screen.y = 54.0f;
        Hu3DCamScreenTo3D(0, CZoom - 300.0f, &screen, &pos);
        t = i / 15.0f;
        pos.x = t * pos.x;
        pos.y = t * pos.y;
        Hu3DModelPosSet(model, pos.x, pos.y, -300.0f);
        z = t * 0.8f;
        Hu3DModelScaleSet(model, z, z, z);
    }
    minigameInstructions_ReadyNum++;
    while (minigameInstructions_ReadyNum < 2) {
        HuPrcVSleep();
    }
    for (i = 0; i < 11; i++) {
        HuPrcVSleep();
        x = i / 10.0f * -10.0f;
        y = i / 10.0f * 149.0f;
        Hu3DModelRotSet(model, x, y, 0.0f);
    }
    do {
        HuPrcVSleep();
    } while (minigameInstructions_PlayF != 0);
    if (minigameInstructions_MgType == 0) {
        omVibrate(minigameInstructions_SinglePlayer, 10, 0, 10);
    } else {
        for (player = 0; player < 4; player++) {
            omVibrate(player, 10, 0, 10);
        }
    }
    z = -300.0f;
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
        x = (30.0f - i) / 40.0f * -10.0f;
        y = i / 30.0f * 31.0f + 149.0f;
        Hu3DModelRotSet(model, x, y, 0.0f);
        screen.x = i / 30.0f * -130.0f + 290.0f;
        screen.y = i / 30.0f * 66.0f + 54.0f;
        Hu3DCamScreenTo3D(0, CZoom - 300.0f, &screen, &pos);
        z += 20.0f;
        Hu3DModelPosSet(model, pos.x, pos.y, z);
        if (i == 10) {
            HuAudFXAllFadeOut(20);
        }
    }
    InitFadeOut(0, 20);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    HuAudSeqFadeOut(40);
    while (WipeStatGet() != 0) {
        z += 20.0f;
        Hu3DModelPosSet(model, pos.x, pos.y, z);
        HuPrcVSleep();
    }
    minigameInstructions_GameStartF = 1;
    while (1) {
        HuPrcVSleep();
    }
}

typedef struct { char pad_00[0x44]; f32 unk_44; f32 unk_48; } HeadNode;

// Koopa Troopa jumps in and turns round once.
void minigameInstructions_GuideMain(void) {
    s16 motion[3];
    Vec2f screen;
    Vec pos;
    f32 t;
    s16 i;
    s16 model;
    HeadNode *node;

    model = LoadFormFile(0x7000A, 0x2B9);
    motion[0] = Hu3DModelLink(model);
    Hu3DModelAttrChange(motion[0], 4, 4);
    motion[1] = LoadFormFile(0x70008, 0x19);
    motion[2] = LoadFormFile(0x70009, 0x19);
    Hu3DMotionCopy(model, motion[2]);
    Hu3DMotionAttrChange(model, 2, 2);
    Hu3DModelScaleSet(model, 0.0f, 0.0f, 0.0f);
    minigameInstructions_GuideReadyF = 0;
    HuPrcSleep(3);
    PlaySound(0x466);
    HuPrcSleep(2);
    PlaySound(0x50);
    for (i = 0; i < 15; i++) {
        HuPrcVSleep();
        screen.x = 64.0f;
        screen.y = 224.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        t = i;
        t /= 15.0f;
        pos.x = t * pos.x;
        pos.y = t * pos.y;
        Hu3DModelPosSet(model, pos.x, sindf(t * 180.0f) * 50.0f + pos.y, 0.0f);
        t *= 0.8f;
        Hu3DModelScaleSet(model, t, t, t);
    }
    Hu3DMotionCopy(model, motion[1]);
    for (i = 0; i < 11; i++) {
        HuPrcVSleep();
        screen.x = 64.0f;
        screen.y = 224.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(model, pos.x, sindf(i / 10.0f * 180.0f) * 50.0f + pos.y, 0.0f);
    }
    Hu3DMotionCopy(model, motion[0]);
    Hu3DMotionAttrChange(model, 2, 2);
    minigameInstructions_ReadyNum++;
    while (minigameInstructions_ReadyNum < 2) {
        HuPrcVSleep();
    }
    t = 0.0f;
    do {
        HuPrcVSleep();
        t += 30.0f;
        Hu3DModelRotSet(model, 10.0f, -t, 0.0f);
    } while (t < 360.0);
    node = (HeadNode *) Hu3DModelObjGroupGet(model, "c100_1-atama");
    node->unk_44 = -5.0f;
    node->unk_48 = 5.0f;
    minigameInstructions_GuideReadyF = 1;
    HuPrcSleep(3);
    while (1) {
        HuPrcVSleep();
    }
}

s16 minigameInstructions_WinMesGet(s16 arg0);
s16 minigameInstructions_RuleMesGet(s16 arg0);
void minigameInstructions_PageSprMain(void);
// 0 = rules, 1 = how to win, 2 and more = controls.
extern s16 minigameInstructions_PageNo;

// Shows the pages. L and R turn them, START begins the game. With computer players only it begins by itself after 60
// frames.
void minigameInstructions_MesMain(void) {
    s16 window = HuWinStyledCreate(80, 198, 4);
    s16 i;
    s16 max;
    s8 left;
    s8 right;
    s16 comF;
    s16 comTimer;
    s16 pages;
    s16 last;
    s32 page;
    u8 port;

    minigameInstructions_MesWin = window;
    if (minigameInstructions_MgType == 2) {
        for (i = 0, max = 0; i < 4; i++) {
            if (max < GwPlayer[i].group) {
                max = GwPlayer[i].group;
            }
        }
        if (max < 2) {
            left = 0;
            right = 2;
            for (i = 0; i < 4; i++) {
                if (GwPlayer[i].group == 0) {
                    HuWinInsertMesSet(window, GwPlayer[i].character + 0x2C, left);
                } else {
                    HuWinInsertMesSet(window, GwPlayer[i].character + 0x2C, right);
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                HuWinInsertMesSet(window, GwPlayer[i].character + 0x2C, GwPlayer[i].group);
            }
        }
    } else if (minigameInstructions_MgType == 3) {
        left = 0;
        right = 1;
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].group == 0) {
                HuWinInsertMesSet(window, GwPlayer[i].character + 0x2C, left++);
            } else {
                HuWinInsertMesSet(window, GwPlayer[i].character + 0x2C, right++);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            HuWinInsertMesSet(window, GwPlayer[i].character + 0x2C, GwPlayer[i].group);
        }
    }
    if (minigameInstructions_MgType != 0) {
        for (i = 0; i < 4; i++) {
            if (!(GwPlayer[i].flags & 1)) {
                break;
            }
        }
        comF = i == 4;
    } else {
        comF = GwPlayer[minigameInstructions_SinglePlayer].flags & 1;
    }
    minigameInstructions_PageNo = 1;
    omAddPrcObj(minigameInstructions_PageSprMain, 0x3F00, 0x800, 0);
    HuPrcSleep(30);
    HuWinMesColSet(window, 1);
    LoadStringIntoWindow(window, (void *) minigameInstructions_WinMesGet(minigameInstructions_MgNo), -1, -1);
    while (minigameInstructions_GuideReadyF == 0) {
        HuPrcVSleep();
    }
    HuWinStyledOpen(window, 1);
    pages = minigameInstructions_MgInfoTbl[(s16) minigameInstructions_MgNo].controlMes2;
    comTimer = 60;
    while (1) {
        HuPrcVSleep();
        if (minigameInstructions_GameStartF == 1) {
            break;
        }
        last = minigameInstructions_PageNo;
        if (minigameInstructions_MgType == 0) {
            port = GwPlayer[minigameInstructions_SinglePlayer].port;
            if (ContBtnTrg[port] & 2) {
                minigameInstructions_PageNo--;
                if (pages != 0 && minigameInstructions_PageNo == 2) {
                    minigameInstructions_PageNo--;
                }
            } else if (ContBtnTrg[port] & 1) {
                minigameInstructions_PageNo++;
                if (pages != 0 && minigameInstructions_PageNo == 2) {
                    minigameInstructions_PageNo++;
                }
            }
            if (ContBtnTrg[port] & 0x1000) {
                minigameInstructions_PlayF = 0;
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (ContBtnTrg[i] & 2) {
                    minigameInstructions_PageNo--;
                    if (pages != 0 && minigameInstructions_PageNo == 2) {
                        minigameInstructions_PageNo--;
                    }
                    break;
                }
                if (ContBtnTrg[i] & 1) {
                    minigameInstructions_PageNo++;
                    if (pages != 0 && minigameInstructions_PageNo == 2) {
                        minigameInstructions_PageNo++;
                    }
                    break;
                }
                if (ContBtnTrg[i] & 0x1000) {
                    minigameInstructions_PlayF = 0;
                }
            }
        }
        if (comF) {
            comTimer--;
            if (comTimer <= 0) {
                minigameInstructions_PlayF = 0;
            }
        }
        if (minigameInstructions_PlayF == 0) {
            break;
        }
        if (minigameInstructions_PageNo < 0) {
            if (pages != 0) {
                minigameInstructions_PageNo = 4;
            } else {
                minigameInstructions_PageNo = 2;
            }
        }
        page = minigameInstructions_PageNo;
        if (pages != 0 ? page > 4 : page > 2) {
            minigameInstructions_PageNo = 0;
        }
        if (minigameInstructions_PageNo != last) {
            HuWinMesClear(window);
            if (minigameInstructions_PageNo == 0) {
                LoadStringIntoWindow(window, (void *) minigameInstructions_RuleMesGet(minigameInstructions_MgNo), -1, -1);
            }
            if (minigameInstructions_PageNo == 1) {
                LoadStringIntoWindow(window, (void *) minigameInstructions_WinMesGet(minigameInstructions_MgNo), -1, -1);
            }
            if (pages == 0) {
                if (minigameInstructions_PageNo == 2) {
                    LoadStringIntoWindow(window, (void *) minigameInstructions_MgInfoTbl[(s16) minigameInstructions_MgNo].controlMes, -1, -1);
                }
            } else {
                if (minigameInstructions_PageNo == 3) {
                    LoadStringIntoWindow(window, (void *) minigameInstructions_MgInfoTbl[(s16) minigameInstructions_MgNo].controlMes, -1, -1);
                }
                if (minigameInstructions_PageNo == 4) {
                    LoadStringIntoWindow(window, (void *) minigameInstructions_MgInfoTbl[(s16) minigameInstructions_MgNo].controlMes2, -1, -1);
                }
            }
            while (HuWinStatGet(window) != 0) {
                HuPrcVSleep();
            }
        }
    }
    HuWinStyledClose(window, 1);
    while (1) {
        HuPrcVSleep();
    }
}

extern TextWindow* HuWinData;
// Page marks and arrows above the window.
void minigameInstructions_PageSprMain(void) {
    s16 sprites[8];
    f32 scale = 1.0f;
    TextWindow *window = &HuWinData[minigameInstructions_MesWin];
    f32 angle;
    f32 offset;
    s16 last;
    s16 count;
    s16 i;

    sprites[0] = HuWinSprAdd(minigameInstructions_MesWin, 0xB0055, 116, -47, 0);
    sprites[1] = HuWinSprAdd(minigameInstructions_MesWin, 0xB0056, 54, -47, 0);
    sprites[2] = HuWinSprAdd(minigameInstructions_MesWin, 0xB0056, 178, -47, 1);
    sprites[3] = HuWinSprAdd(minigameInstructions_MesWin, 0xB0057, 116, -47, 1);
    SprAttrSet(window->sprGrp, sprites[3], 0x1000);
    HuSprAlphaSet(window->sprGrp, sprites[3], 0x100);
    HuSprColorSet(window->sprGrp, sprites[3], 32, 14, 113);
    for (i = 0; i < 4; i++) {
        SprScaleSet(window->sprGrp, sprites[i], window->scaleX, window->scaleY);
    }
    angle = 0.0f;
    while (1) {
        last = minigameInstructions_PageNo;
        HuPrcVSleep();
        for (i = 0; i < 4; i++) {
            SprScaleSet(window->sprGrp, sprites[i], window->scaleX, window->scaleY);
        }
        if (minigameInstructions_PlayF == 0) {
            break;
        }
        if (last != minigameInstructions_PageNo) {
            count = minigameInstructions_PageNo;
            if (count >= 3) {
                count = 2;
            }
            HuSprAnmSet(window->sprGrp, sprites[3], count, 0);
            HuSprAnmModeSet(window->sprGrp, sprites[3], 1);
        }
        angle += 15.0f;
        offset = sindf(angle) * 2.0f;
        SprPosSet(window->sprGrp, sprites[1], offset + 54.0f, -47);
        SprPosSet(window->sprGrp, sprites[2], 180.0f - offset, -47);
    }
    while (scale >= 0.0f) {
        for (i = 0; i < 4; i++) {
            SprScaleSet(window->sprGrp, sprites[i], scale, scale);
        }
        scale -= 0.1f;
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        SprScaleSet(window->sprGrp, sprites[i], 0.0f, 0.0f);
    }
    while (1) {
        HuPrcVSleep();
    }
}

// Message for the page about winning. The island has its own set.
s16 minigameInstructions_WinMesGet(s16 mgNo) {
    s16 mesNo;

    if (_CheckFlag(FLAG_ISLAND) != 0) {
        return mgNo + 0x35F;
    }
    mesNo = mgNo + 0x2E8;
    if (minigameInstructions_BowserGameF != 0) {
        switch (mgNo + 1) {
            case 15:
                mesNo = 0x321;
                break;
            case 17:
                mesNo = 0x322;
                break;
            case 20:
                mesNo = 0x323;
                break;
            case 52:
                mesNo = 0x324;
                break;
        }
    }
    return mesNo;
}

// Message for the page with the rules.
s16 minigameInstructions_RuleMesGet(s16 mgNo) {
    s16 mesNo = mgNo + 0x2AB;

    if (minigameInstructions_BowserGameF != 0) {
        switch (mgNo + 1) {
            case 15:
                mesNo = 0x2E4;
                break;
            case 17:
                mesNo = 0x2E5;
                break;
            case 20:
                mesNo = 0x2E6;
                break;
            case 52:
                mesNo = 0x2E7;
                break;
        }
    }
    return mesNo;
}

s16 HuWinStrLen(u8 *arg0);
void minigameInstructions_TitleHide(void);

// Splits the name at the line end into two texts. Lines of ten letters and more become narrower.
void minigameInstructions_TitleCreate(s16 mgNo) {
    s16 len[4];
    s16 stepTbl[4];
    s16 step;
    s16 lineEndNum;
    s16 line;
    s16 i;
    s16 j;
    u8 *text;
    u8 *start;
    u8 *p;

    if ((minigameInstructions_BowserGameF != 0) & (mgNo == 51)) {
        text = HuStrRead(862);
    } else {
        text = HuStrRead(mgNo + 805);
    }
    lineEndNum = 0;
    start = text;
    // The do { } while (0) does nothing; the compiler gives other registers without it.
    do {
        p = start;
    } while (0);
    for (; *p != 0; p++) {
        if (*p == 10) {
            lineEndNum++;
        }
    }
    minigameInstructions_TitleMes[0].step = minigameInstructions_TitleMes[1].step = -1;
    line = 0;
    len[0] = len[1] = 0;
    for (p = start; *p != 0; p++) {
        if (*p == 10) {
            if ((p[-1] == 16) | (p[-1] == 32)) {
                p[-1] = 0;
            }
            p[0] = 0;
            stepTbl[line] = step = minigameInstructions_TitleMes[line].step = GMesFontCreate(&minigameInstructions_TitleMes[line], start, 0, -1, -1);
            minigameInstructions_TitleMes[line].x = 82.0f;
            minigameInstructions_TitleMes[line].y = 40.0f;
            SprPosSet(minigameInstructions_TitleMes[line].strGId[step], 0, minigameInstructions_TitleMes[line].x, 40);
            len[line] = HuWinStrLen(start);
            line++;
            start = p + 1;
        }
    }
    stepTbl[line] = step = minigameInstructions_TitleMes[line].step = GMesFontCreate(&minigameInstructions_TitleMes[line], start, 0, -1, -1);
    minigameInstructions_TitleMes[line].x = 82.0f;
    minigameInstructions_TitleMes[line].y = (lineEndNum != 0) ? 60.0f : 50.0f;
    SprPosSet(minigameInstructions_TitleMes[line].strGId[step], 0, minigameInstructions_TitleMes[line].x, minigameInstructions_TitleMes[line].y);
    HuStrFree(text);
    len[line] = HuWinStrLen(start);
    line++;
    start = p + 1;
    if (len[0] >= 10 || len[1] >= 10) {
        for (i = 0; i < line; i++) {
            for (j = 0; j < len[i] + 1; j++) {
                SprScaleSet(minigameInstructions_TitleMes[i].strGId[stepTbl[i]], j, 0.8f, 1.0f);
            }
        }
    }
    minigameInstructions_TitleHide();
}

typedef struct { s16 step; char pad_02[0xA]; s16 strGId[46]; } TitleMesStep;
// The same data as TitleMes, seen from its field step on.
extern TitleMesStep minigameInstructions_TitleMesStepTbl[];

// Moves the title out of the picture.
void minigameInstructions_TitleHide(void) {
    SprPosSet(minigameInstructions_TitleMesStepTbl[0].strGId[minigameInstructions_TitleMesStepTbl[0].step], 0, 0, -200);
    if (minigameInstructions_TitleMesStepTbl[1].step != -1) {
        SprPosSet(minigameInstructions_TitleMesStepTbl[1].strGId[minigameInstructions_TitleMesStepTbl[1].step], 0, 0, -200);
    }
}

void minigameInstructions_TitleShow(void) {
    if (minigameInstructions_TitleMesStepTbl[1].step != -1) {
        SprPosSet(minigameInstructions_TitleMesStepTbl[0].strGId[minigameInstructions_TitleMesStepTbl[0].step], 0, 0x52, 0x28);
        SprPosSet(minigameInstructions_TitleMesStepTbl[1].strGId[minigameInstructions_TitleMesStepTbl[1].step], 0, 0x52, 0x3C);
    } else {
        SprPosSet(minigameInstructions_TitleMesStepTbl[0].strGId[minigameInstructions_TitleMesStepTbl[0].step], 0, 0x52, 0x32);
    }
}

typedef struct { f32 x; f32 y; char pad_08[2]; u16 spr; } StartSprite;
typedef struct { char pad_00[0xA]; u16 spr; } StartSpriteEndWork;
void minigameInstructions_StartSprEnd(StartSpriteEndWork *arg0);

// Process: START grows in the middle and moves to its place.
void minigameInstructions_StartSprMain(void) {
    StartSprite *work;
    f32 t;

    work = HuPrcCurrentGet()->user_data;
    work->spr = InitEspriteSlot((s16) InitSprite(0xB0054), 0, 1);
    work->x = 160.0f;
    work->y = 116.0f;
    SetBasicSpritePos(work->spr, (s16) work->x, 116);
    t = 0.0f;
    SetBasicSpriteSize(work->spr, 0.0f, 0.0f);
    HuPrcSleep(45);
    do {
        HuPrcVSleep();
        SetBasicSpriteSize(work->spr, t, t);
        t += 0.2f;
    } while (t <= 1.0f);
    SetBasicSpriteSize(work->spr, 1.0f, 1.0f);
    if (minigameInstructions_MgType != 0) {
        t = 160.0f;
        do {
            HuPrcVSleep();
            SetBasicSpritePos(work->spr, t, 116);
            t += 2.5f;
        } while (t <= 185.0f);
    }
    while (1) {
        if (minigameInstructions_PlayF == 0) {
            minigameInstructions_StartSprEnd((StartSpriteEndWork *) work);
        }
        HuPrcVSleep();
    }
}

// START gets smaller and vanishes.
void minigameInstructions_StartSprEnd(StartSpriteEndWork *work) {
    f32 scale = 1.0f;

    do {
        HuPrcVSleep();
        SetBasicSpriteSize(work->spr, scale, scale);
        scale -= 0.1f;
    } while (scale > 0.0f);
    espDispOff(work->spr);
    while (1) {
        HuPrcVSleep();
    }
}

typedef struct { char pad_00[0x38]; s16 player; char pad_3A[0x86]; } ActorManWork;
// Characters of each group that were created so far.
extern s16 minigameInstructions_GroupNum[];
extern ActorManWork *minigameInstructions_ActorTbl[];
Process* omAddChildPrcObj(process_func arg0, u16 arg1, s32 arg2, s32 arg3, Process* arg4);
void minigameInstructions_ActorManWait(void);
void minigameInstructions_ActorMain(void);

// One process for each character, or only one in a one-player minigame.
void minigameInstructions_ActorManMain(void) {
    Process *process = HuPrcCurrentGet();
    Process *child;
    ActorManWork *work;
    s16 *data;
    s16 i;

    data = HuMemAllocTag(4, 0x7918);
    process->user_data = data;
    minigameInstructions_GroupNum[0] = minigameInstructions_GroupNum[1] = minigameInstructions_GroupNum[2] = minigameInstructions_GroupNum[3] = 0;
    if (minigameInstructions_MgType == 0) {
        child = omAddChildPrcObj(minigameInstructions_ActorMain, 0x3F00, 0x800, 0, process);
        work = HuMemAllocTag(0xC0, 0x7918);
        child->user_data = work;
        work->player = minigameInstructions_SinglePlayer;
    } else {
        for (i = 0; i < 4; i++) {
            child = omAddChildPrcObj(minigameInstructions_ActorMain, 0x3F00, 0x800, 0, process);
            work = minigameInstructions_ActorTbl[i] = HuMemAllocTag(0xC0, 0x7918);
            child->user_data = work;
            work->player = i;
        }
    }
    *data = 0;
    HuPrcSleep(60);
    minigameInstructions_ActorManWait();
    while (1) {
        HuPrcVSleep();
    }
}

// Process: waits until four actors are ready, or one when MgType is 0.
void minigameInstructions_ActorManWait(void) {
    s16 *state = HuPrcCurrentGet()->user_data;

    state[0] = 1;
    state[1] = 0;
    do {
        HuPrcVSleep();
        if (state[1] >= 4) {
            break;
        }
    } while (minigameInstructions_MgType != 0 || state[1] == 0);
    while (1) {
        HuPrcVSleep();
    }
}

// Computes the camera position and gives it to the 3D system.
void minigameInstructions_CameraUpdate(omObjData *obj) {
    Vec3f pos;
    Vec3f at;
    Vec3f up;
    f32 rotX = CRot.x;
    f32 rotY = CRot.y;
    s16 i;

    pos.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    pos.y = Center.y + -sindf(rotX) * CZoom;
    pos.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    for (i = 0; i < 1; i++) {
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

void minigameInstructions_ExitMain(omObjData *obj);

void minigameInstructions_ExitWatch(omObjData *obj) {
    if ((minigameInstructions_ExitF != 0) || (omSysExitReq != 0)) {
        InitFadeOut(0xFE, 4);
        obj->func_ptr = &minigameInstructions_ExitMain;
        HuAudSeqFadeOut(0x28);
    }
}

// Frees everything and goes on when the fade is over.
void minigameInstructions_ExitMain(omObjData *obj) {
    if (WipeStatGet() == 0) {
        if (minigameInstructions_MesWin != -1) {
            HuWinStyledKill(minigameInstructions_MesWin);
        }
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void hvqMpsDecode1(void *code, u16 *outbuf, u32 outbufWidth, u16 *workbuf);
void HuGfxLoadTile(Gfx** arg0, s32 timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);

// Decodes the picture of the minigame and gives the screen of the television a new display list that draws it.
void minigameInstructions_TvPictureSet(s16 model, s16 mgNo) {
    Gfx *gfx;
    s32 file;
    u16 *image;
    s16 part;
    void *data;
    s16 width;
    s16 height;
    HmfData *hmf;
    HmfObjData *mesh;
    Vtx *vtx;
    Vtx *first;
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

    if (mgNo == 53) {
        if (_CheckFlag(FLAG_MAZE_1) != 0) {
            file = 0xB0051;
        } else {
            file = (_CheckFlag(FLAG_MAZE_2) != 0) ? 0xB0052 : 0xB0053;
        }
    } else {
        file = minigameInstructions_MgInfoTbl[mgNo].pictureFile;
    }
    data = DataRead(file);
    width = 160;
    height = 128;
    image = HuMemAllocTag(0xA000, 31000);
    hvqMpsDecode1(data, image, 160, minigameInstructions_PictureBuf);
    DataClose(data);
    hmf = HmfModelData[model].hmf;
    part = Hu3DObjIndexGet(hmf, "00s_012-tv");
    mesh = &hmf->objs[part];
    vtx = HuMemAllocTag(0x500, 31000);
    hmf->dispList[part] = gfx = HuMemAllocTag(0x1000, 31000);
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
        first = vtx;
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
            x = width * ((-x - left) / sizeX);
            y = height * ((-y - top) / sizeY);
            vtx->n.tc[0] = x * 32.0f;
            vtx->n.tc[1] = y * 32.0f;
            vtx->n.a = 255;
            vtx++;
        }
        minX = width - (minX - left) / sizeX * width;
        maxX = width - (maxX - left) / sizeX * width;
        minY = height - (minY - top) / sizeY * height;
        if (minY == height) {
            minY = height - 0.1f;
        }
        maxY = height - (maxY - top) / sizeY * height;
        y = maxY;
        maxY = minY;
        minY = y;
        y = maxX;
        maxX = minX;
        minX = y;
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        HuGfxLoadTile(&gfx, image, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, height, (u32) minX, (u32) minY, (u32) maxX, (u32) maxY, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPVertex(gfx++, first, mesh->faces[i].vtxNum, 0);
        if (mesh->faces[i].vtxNum == 3) {
            gSP1Triangle(gfx++, 0, 1, 2, 0);
        } else {
            gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
        }
    }
    gSPEndDisplayList(gfx++);
}

// Chooses the variant of minigames that share an overlay, and shuffles the parts or teams where that is needed.
void minigameInstructions_GroupSet(s16 mgNo) {
    s16 order[4] = { 0, 1, 2, 3 };
    s16 i;
    s16 left;
    s16 right;
    s16 pick;
    u8 group;
    u8 team;
    u16 temp;

    switch (mgNo) {
        case 37:
            if (_CheckFlag(FLAG_HOUSE) == 0) {
                if (rand8() & 1) {
                    SetBoardFeatureFlag(FLAG_SLOT_CAR_1);
                    ClearBoardFeatureFlag(FLAG_SLOT_CAR_2);
                    GWMgUnlockSet(6);
                } else {
                    SetBoardFeatureFlag(FLAG_SLOT_CAR_2);
                    ClearBoardFeatureFlag(FLAG_SLOT_CAR_1);
                    GWMgUnlockSet(8);
                }
            }
            break;
        case 6:
            SetBoardFeatureFlag(FLAG_SLOT_CAR_1);
            ClearBoardFeatureFlag(FLAG_SLOT_CAR_2);
            break;
        case 8:
            SetBoardFeatureFlag(FLAG_SLOT_CAR_2);
            ClearBoardFeatureFlag(FLAG_SLOT_CAR_1);
            break;
        case 27:
            SetBoardFeatureFlag(FLAG_MAZE_1);
            ClearBoardFeatureFlag(FLAG_MAZE_2);
            ClearBoardFeatureFlag(FLAG_MAZE_3);
            break;
        case 36:
            ClearBoardFeatureFlag(FLAG_MAZE_1);
            SetBoardFeatureFlag(FLAG_MAZE_2);
            ClearBoardFeatureFlag(FLAG_MAZE_3);
            break;
        case 53:
            ClearBoardFeatureFlag(FLAG_MAZE_1);
            ClearBoardFeatureFlag(FLAG_MAZE_2);
            SetBoardFeatureFlag(FLAG_MAZE_3);
            break;
        case 44:
        case 45:
            i = 0;
            pick = rand8() & 3;
            group = 1;
            for (; i < 4; i++) {
                if (i == pick) {
                    GwPlayer[i].group = 0;
                } else {
                    GwPlayer[i].group = group++;
                }
            }
            break;
        case 38:
            for (i = 0; i < 12; i++) {
                pick = rand8() & 3;
                temp = order[pick];
                order[pick] = order[i & 3];
                order[i & 3] = temp;
            }
            for (i = 0; i < 4; i++) {
                GwPlayer[i].group = order[i];
            }
            break;
        case 49:
            left = 0;
            right = 2;
            for (i = 0; i < 4; i++) {
                if (GwPlayer[i].group == 0) {
                    order[left] = i;
                    GwPlayer[i].group = left++;
                } else {
                    order[right] = i;
                    GwPlayer[i].group = right++;
                }
            }
            if (rand8() & 1) {
                team = GwPlayer[order[0]].group;
                GwPlayer[order[0]].group = GwPlayer[order[1]].group;
                GwPlayer[order[1]].group = team;
            }
            if (rand8() & 1) {
                team = GwPlayer[order[2]].group;
                GwPlayer[order[2]].group = GwPlayer[order[3]].group;
                GwPlayer[order[3]].group = team;
            }
            break;
    }
}

// Like the next functions, silent after START.
s32 minigameInstructions_SePlay(s16 seNo) {
    s32 result;

    if (minigameInstructions_PlayF != 0) {
        result = (s16) PlaySound(seNo);
    } else {
        result = -1;
    }
    return result;
}

typedef struct { char pad_00[0x38]; s16 player; } SeWork;

s32 minigameInstructions_PlayerSePlay(s16 seNo, SeWork *actor) {
    s32 result;

    if (minigameInstructions_PlayF != 0) {
        result = (s16) HuAudFXPlayPlayerChecked(seNo, actor->player);
    } else {
        result = -1;
    }
    return result;
}

typedef struct { char pad_00[0x38]; s16 player; char pad_3A[6]; u16 charNo; } VoiceWork;

// seNo is followed by one sound for each character.
s32 minigameInstructions_VoicePlay(s32 seNo, VoiceWork *actor) {
    s32 result;

    if (minigameInstructions_PlayF != 0) {
        result = (s16) HuAudFXPlayPlayerChecked(seNo + actor->charNo + 1, actor->player);
    } else {
        result = -1;
    }
    return result;
}

void HuAudFXPitchSet(s32 channel, s32 pitch);

void minigameInstructions_SePitchSet(s16 handle, s16 pitch) {
    if (handle != -1) {
        HuAudFXPitchSet((s32) handle, (s32) pitch);
    }
}

void minigameInstructions_SeStop(s16 handle) {
    if (handle != -1) {
        HuAudFXStop(handle);
    }
}

// Lets the controller of the player vibrate.
void minigameInstructions_Vibrate(s16 type, SeWork *actor) {
    if (minigameInstructions_PlayF != 0) {
        switch (type) {
            case 0:
                omVibrate(actor->player, 5, 0, 5);
                break;
            case 1:
                omVibrate(actor->player, 2, 3, 10);
                break;
            case 2:
                omVibrate(actor->player, 10, 0, 10);
                break;
            case 3:
                omVibrate(actor->player, 20, 0, 20);
                break;
            case 4:
                omVibrate(actor->player, 2, 2, 20);
                break;
            case 5:
                omVibrate(actor->player, 30, 0, 30);
                break;
        }
    }
}

extern u16 ContBtn[4];
extern s8 ContStkY[4];

// Clears the controllers of the computer players, so that nobody can move their characters here.
void minigameInstructions_ComPadClear(void) {
    u8 port;
    s16 i;

    while (1) {
        HuPrcVSleep();
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].flags & 1) {
                port = GwPlayer[i].port;
                ContBtn[port] = ContBtnTrg[port] = ContStkX[port] = ContStkY[port] = 0;
            }
        }
    }
}
