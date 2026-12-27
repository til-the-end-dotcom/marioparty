// The introduction of a board: logo, a look at the map, the players come out of the pipe, Koopa Troopa greets them,
// and the dice blocks decide the order of the players.

#include "common.h"
#include "2A2500.h"

void boardIntro_LogoDonkey(void);
void boardIntro_LogoPeach(void);
void boardIntro_LogoYoshi(void);
void boardIntro_LogoWario(void);
void boardIntro_LogoLuigi(void);
void boardIntro_LogoMario(void);
void boardIntro_LogoKoopa(void);
void boardIntro_LogoEternalStar(void);
void boardIntro_MapDonkey(void);
void boardIntro_MapPeach(void);
void boardIntro_MapYoshi(void);
void boardIntro_MapWario(void);
void boardIntro_MapLuigi(void);
void boardIntro_MapMario(void);
void boardIntro_MapKoopa(void);
void boardIntro_MapEternalStar(void);
void boardIntro_GreetDonkey(void);
void boardIntro_GreetPeach(void);
void boardIntro_GreetYoshi(void);
void boardIntro_GreetWario(void);
void boardIntro_GreetLuigi(void);
void boardIntro_GreetMario(void);
void boardIntro_GreetKoopa(void);
void boardIntro_GreetEternalStar(void);
void boardIntro_GreetKinopio(void);
extern s16 boardIntro_DonkeyBoardName[];
extern s16 boardIntro_PeachBoardName[];
extern s16 boardIntro_YoshiBoardName[];
extern s16 boardIntro_WarioBoardName[];
extern s16 boardIntro_LuigiBoardName[];
extern s16 boardIntro_MarioBoardName[];
extern s16 boardIntro_KoopaBoardName[];
extern s16 boardIntro_EternalStarName[];

omObjData *boardIntro_LetterObj[] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
Object *boardIntro_NokoObj = NULL;
s32 boardIntro_SpoonModel = -1;
s32 boardIntro_DemoModel[4] = { -1, -1, -1, -1 };
// Other models of a board, such as Bowser on the last board or Toad on the first map.
Object *boardIntro_DemoObj[4] = { NULL, NULL, NULL, NULL };
omObjData *boardIntro_DemoTaskObj[4] = { NULL, NULL, NULL, NULL };
// The player windows exist.
s32 boardIntro_StatusF = 0;
// The letters of the board name exist.
s32 boardIntro_LetterF = 0;
// The dice blocks exist.
s32 boardIntro_DiceF = 0;
Process *boardIntro_KoopaProc = NULL;
s32 boardIntro_LogoBackNoTbl[] = { 6, 17, 26, 38, 46, 55, 67, 76 };
s32 boardIntro_PipeBackNoTbl[] = { 1, 8, 19, 28, 40, 48, 57, 69, 78 };
u8 boardIntro_BoardNameLenTbl[] = { 10, 7, 7, 9, 10, 9, 7, 8 };

s32 boardIntro_BoardNameTbl[] = {
    (s32) boardIntro_DonkeyBoardName,
    (s32) boardIntro_PeachBoardName,
    (s32) boardIntro_YoshiBoardName,
    (s32) boardIntro_WarioBoardName,
    (s32) boardIntro_LuigiBoardName,
    (s32) boardIntro_MarioBoardName,
    (s32) boardIntro_KoopaBoardName,
    (s32) boardIntro_EternalStarName
};

PipePos boardIntro_PipePosTbl[] = {
    { 0.0f, 0.0f, 2040.0f },
    { 0.0f, 0.0f, 2040.0f },
    { 0.0f, 0.0f, 2040.0f },
    { 0.0f, 0.0f, 2040.0f },
    { 0.0f, 0.0f, 2040.0f },
    { 0.0f, 0.0f, 2040.0f },
    { 0.0f, 0.0f, 2040.0f },
    { 0.0f, 0.0f, 2040.0f },
    { 0.0f, 0.0f, 2040.0f }
};

KinopioPos boardIntro_KinopioPos = { -134.0f, 200.0f, 3263.0f };

// Where the players land.
Vec3f boardIntro_PlayerPosTbl[][4] = {
    { { -105.0f, 0.0f, 2360.0f }, { 10.0f, 0.0f, 1725.0f }, { 205.0f, 0.0f, 1875.0f }, { 315.0f, 0.0f, 2300.0f } },
    { { -105.0f, 0.0f, 2360.0f }, { 10.0f, 0.0f, 1725.0f }, { 205.0f, 0.0f, 1875.0f }, { 315.0f, 0.0f, 2300.0f } },
    { { -105.0f, 0.0f, 2360.0f }, { 10.0f, 0.0f, 1725.0f }, { 205.0f, 0.0f, 1875.0f }, { 315.0f, 0.0f, 2300.0f } },
    { { -105.0f, 0.0f, 2360.0f }, { 10.0f, 0.0f, 1725.0f }, { 205.0f, 0.0f, 1875.0f }, { 315.0f, 0.0f, 2300.0f } },
    { { -105.0f, 0.0f, 2360.0f }, { 10.0f, 0.0f, 1725.0f }, { 205.0f, 0.0f, 1875.0f }, { 315.0f, 0.0f, 2300.0f } },
    { { -105.0f, 0.0f, 2360.0f }, { 10.0f, 0.0f, 1725.0f }, { 205.0f, 0.0f, 1875.0f }, { 315.0f, 0.0f, 2300.0f } },
    { { -105.0f, 0.0f, 2360.0f }, { 10.0f, 0.0f, 1725.0f }, { 205.0f, 0.0f, 1875.0f }, { 315.0f, 0.0f, 2300.0f } },
    { { -105.0f, 0.0f, 2360.0f }, { 10.0f, 0.0f, 1725.0f }, { 205.0f, 0.0f, 1875.0f }, { 315.0f, 0.0f, 2300.0f } },
    { { -105.0f, 0.0f, 2360.0f }, { 10.0f, 0.0f, 1725.0f }, { 205.0f, 0.0f, 1875.0f }, { 315.0f, 0.0f, 2300.0f } }
};

Vec3f boardIntro_PlayerTalkPosTbl[][4] = {
    { { -130.0f, 0.0f, 2175.0f }, { -35.0f, 0.0f, 1930.0f }, { 125.0f, 0.0f, 2045.0f }, { 220.0f, 0.0f, 2230.0f } },
    { { -130.0f, 0.0f, 2175.0f }, { -35.0f, 0.0f, 1930.0f }, { 125.0f, 0.0f, 2045.0f }, { 220.0f, 0.0f, 2230.0f } },
    { { -130.0f, 0.0f, 2175.0f }, { -35.0f, 0.0f, 1930.0f }, { 125.0f, 0.0f, 2045.0f }, { 220.0f, 0.0f, 2230.0f } },
    { { -130.0f, 0.0f, 2175.0f }, { -35.0f, 0.0f, 1930.0f }, { 125.0f, 0.0f, 2045.0f }, { 220.0f, 0.0f, 2230.0f } },
    { { -130.0f, 0.0f, 2175.0f }, { -35.0f, 0.0f, 1930.0f }, { 125.0f, 0.0f, 2045.0f }, { 220.0f, 0.0f, 2230.0f } },
    { { -130.0f, 0.0f, 2175.0f }, { -35.0f, 0.0f, 1930.0f }, { 125.0f, 0.0f, 2045.0f }, { 220.0f, 0.0f, 2230.0f } },
    { { -130.0f, 0.0f, 2175.0f }, { -35.0f, 0.0f, 1930.0f }, { 125.0f, 0.0f, 2045.0f }, { 220.0f, 0.0f, 2230.0f } },
    { { -205.0f, 0.0f, 1925.0f }, { 40.0f, 0.0f, 1605.0f }, { 175.0f, 0.0f, 1770.0f }, { 245.0f, 0.0f, 1980.0f } },
    { { -130.0f, 0.0f, 2175.0f }, { -35.0f, 0.0f, 1930.0f }, { 125.0f, 0.0f, 2045.0f }, { 220.0f, 0.0f, 2230.0f } }
};

Vec3f boardIntro_PlayerDicePosTbl[][4] = {
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } },
    { { -190.0f, 0.0f, 2120.0f }, { -15.0f, 0.0f, 2120.0f }, { 160.0f, 0.0f, 2120.0f }, { 335.0f, 0.0f, 2120.0f } }
};

s32 boardIntro_GreetMesTbl[] = { 571, 572, 573, 574, 575, 576, 577, 578 };
f32 boardIntro_NokoStartPosTbl[] = { -590.0f };
// The same table from its second number.
f32 boardIntro_NokoStartPosY[] = { 0.0f };

// The same table from its third number.
f32 boardIntro_NokoStartPosZ[] = {
    2040.0f, -345.0f, 600.0f, 2040.0f, -2250.0f, 0.0f, -5000.0f, -345.0f, 0.0f, 2040.0f, -45.0f,
    0.0f, 4080.0f, 760.0f, 935.0f, -355.0f, -590.0f, 0.0f, 2040.0f, 865.0f, 180.0f, -3680.0f
};

Vec3f boardIntro_NokoPos = { -345.0f, 0.0f, 2040.0f };
s32 boardIntro_MarioMotTbl[] = { 8, 0x1001E, 0x1001C, 0x10000, 0x10001, 0x10003, 0xA008B, 0x1003B, 0x10039 };
s32 boardIntro_LuigiMotTbl[] = { 8, 0x2001E, 0x2001C, 0x20000, 0x20001, 0x20003, 0xA008C, 0x2003B, 0x20039 };
s32 boardIntro_PeachMotTbl[] = { 8, 0x6001E, 0x6001C, 0x60000, 0x60001, 0x60003, 0xA008D, 0x6003B, 0x60039 };
s32 boardIntro_YoshiMotTbl[] = { 8, 0x3001E, 0x3001C, 0x30000, 0x30001, 0x30003, 0xA008E, 0x3003B, 0x30039 };
s32 boardIntro_WarioMotTbl[] = { 8, 0x4001E, 0x4001C, 0x40000, 0x40001, 0x40003, 0xA008F, 0x4003B, 0x40039 };
s32 boardIntro_DonkeyMotTbl[] = { 8, 0x5001E, 0x5001C, 0x50000, 0x50001, 0x50003, 0xA0090, 0x5003B, 0x50039 };

s32 boardIntro_CharMotTbl[] = {
    (s32) boardIntro_MarioMotTbl,
    (s32) boardIntro_LuigiMotTbl,
    (s32) boardIntro_PeachMotTbl,
    (s32) boardIntro_YoshiMotTbl,
    (s32) boardIntro_WarioMotTbl,
    (s32) boardIntro_DonkeyMotTbl
};

s32 boardIntro_NokoMotTbl[] = { 3, 0xA0072, 0xA0073, 0xA0074 };
s32 boardIntro_KinopioMotTbl[] = { 3, 0x70000, 0x70002, 0x70003 };
// 1 = the board shows a logo, 0 = falling letters.
u8 boardIntro_LogoF[] = { 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 };

// Two logo parts for each board.
LogoPos boardIntro_LogoPosTbl[] = {
    { 160, 84 },
    { 160, 84 },
    { -161, 80 },
    { 162, 102 },
    { 160, 84 },
    { 161, 97 },
    { 156, -79 },
    { 161, 99 },
    { 165, -73 },
    { 485, 87 },
    { 160, 100 },
    { 160, 111 },
    { 160, 93 },
    { 161, 103 },
    { 160, 88 },
    { 811, -80 },
    { 160, 100 },
    { 160, 100 }
};

s32 boardIntro_LogoFileTbl[] = {
    0xA0164, 0xA0165, 0xA0167, 0xA0168, 0xA016A, 0xA016B, 0xA016D, 0xA016E, 0xA0170, 0xA0171,
    0xA0173, 0xA0174, 0xA0176, 0xA0177, 0xA0179, 0xA017A, 0xA0164, 0xA0165
};

s32 boardIntro_LogoFuncTbl[] = {
    (s32) boardIntro_LogoDonkey,
    (s32) boardIntro_LogoPeach,
    (s32) boardIntro_LogoYoshi,
    (s32) boardIntro_LogoWario,
    (s32) boardIntro_LogoLuigi,
    (s32) boardIntro_LogoMario,
    (s32) boardIntro_LogoKoopa,
    (s32) boardIntro_LogoEternalStar,
    0
};

u8 boardIntro_GreetWinWidthTbl[] = { 18, 19, 17, 17, 16, 17, 18, 17 };
u8 boardIntro_GreetWinHeightTbl[] = { 4, 4, 3, 4, 4, 3, 4, 4 };

// Shows the map of the board.
s32 boardIntro_MapFuncTbl[] = {
    (s32) boardIntro_MapDonkey,
    (s32) boardIntro_MapPeach,
    (s32) boardIntro_MapYoshi,
    (s32) boardIntro_MapWario,
    (s32) boardIntro_MapLuigi,
    (s32) boardIntro_MapMario,
    (s32) boardIntro_MapKoopa,
    (s32) boardIntro_MapEternalStar,
    0
};

// Brings Koopa Troopa to the players.
s32 boardIntro_GreetFuncTbl[] = {
    (s32) boardIntro_GreetDonkey,
    (s32) boardIntro_GreetPeach,
    (s32) boardIntro_GreetYoshi,
    (s32) boardIntro_GreetWario,
    (s32) boardIntro_GreetLuigi,
    (s32) boardIntro_GreetMario,
    (s32) boardIntro_GreetKoopa,
    (s32) boardIntro_GreetEternalStar,
    (s32) boardIntro_GreetKinopio
};

//what memory region does D_801102B0_BoardIntro belong to?

extern s16 boardIntro_LetterGroup;
extern GAMEMES boardIntro_LetterMes;

void MBSprSlotPosSet(s32 index, s32 x, s32 y);
void MBSprSlotKill(s32);
void boardIntro_KoopaEnterProc(void);
void MBPlayerModelCreate(s16 index, void *param_2);
void boardIntro_KinopioJumpMain(KinopioJumpWork *arg0);
void boardIntro_PlayerJumpMain(PlayerJumpWork *arg0);
s32 MBDiceRollValueGet(s32);
void MBDiceNumberObjKill(s32);
void MBCoinTakeCreateSound(s32, s32, s32);
void HidePlayerHUDVisibility(s32, s32);
void boardIntro_PlayerSort(void);

void boardIntro_OvlEntry(void) {
    D_801102B0 = GwSystem.curBoardIndex;
    omInitObjMan(50, 10);
    boardIntro_BackInit();
    boardIntro_ObjInit();
    HuWinInit();
    omAddPrcObj(boardIntro_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, boardIntro_ExitWatch);
}


// Exchanges the data of two players.
void boardIntro_PlayerSwap(s32 no1, s32 no2) {
    GW_PLAYER* player1;
    GW_PLAYER* player2;
    GW_PLAYER* temp;

    player1 = GetPlayerStruct(no1);
    player2 = GetPlayerStruct(no2);
    temp = HuMemDirectMalloc(sizeof(GW_PLAYER));
    bcopy(player1, temp, sizeof(GW_PLAYER));
    bcopy(player2, player1, sizeof(GW_PLAYER));
    bcopy(temp, player2, sizeof(GW_PLAYER));
    HuMemDirectFree(temp);
}

// Sorts the players by their new turn order.
void boardIntro_PlayerSort(void) {
    s32 i;
    s32 j;

    for (i = 3; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (GwPlayer[j].player_index > GwPlayer[j + 1].player_index) {
                boardIntro_PlayerSwap(j, j + 1);
            }
        }
    }
}

void boardIntro_LetterMain(omObjData *obj) {
    SprPosSet(boardIntro_LetterGroup, obj->work[0], obj->work[1], obj->work[2] * 5 - 80);
    obj->work[2] += 2;
    if (obj->work[2] > 32) {
        boardIntro_LetterObj[obj->work[0] - 1] = NULL;
        omDelObj(obj);
    }
}

s32 boardIntro_LogoCreate(s32 part) {
    s32 index = (D_801102B0 * 2) + part;

    return MBSprSlotCreate(boardIntro_LogoFileTbl[index], 0xA, boardIntro_LogoPosTbl[index].x, boardIntro_LogoPosTbl[index].y);
}

// Does nothing.
s32 boardIntro_LogoNop(void) {
    return 0;
}

// Shows the logo of DK's Jungle Adventure.
void boardIntro_LogoDonkey(void) {
    s32 sprites[2];
    f32 scale;
    f32 swing;
    f32 angle;

    PlayMusic(0x39);
    HuPrcSleep(30);
    sprites[0] = boardIntro_LogoCreate(0);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.2f) {
        MBSprSlotScaleSet(sprites[0], scale, scale);
        HuPrcVSleep();
    }
    HuPrcSleep(34);
    MBSprSlotKill(sprites[0]);
    sprites[1] = boardIntro_LogoCreate(1);
    swing = 0.5f;
    angle = 180.0f;
    while (1) {
        scale = sinf(angle * 0.017453292519943295) * swing + 1.0f;
        angle += 30.0f;
        swing -= 0.033;
        if (swing <= 0.0f) {
            break;
        }
        MBSprSlotScaleSet(sprites[1], scale, scale);
        HuPrcVSleep();
    }
    scale = 1.0f;
    MBSprSlotScaleSet(sprites[1], scale, scale);
    HuPrcSleep(12);
    boardIntro_LogoNop();
    HuPrcSleep(60);
}

// Shows the logo of Peach's Birthday Cake.
void boardIntro_LogoPeach(void) {
    s32 sprites[2];
    f32 time;
    s32 x;

    HuPrcSleep(10);
    PlayMusic(0x39);
    sprites[0] = boardIntro_LogoCreate(0);
    for (x = boardIntro_LogoPosTbl[D_801102B0 * 2].x; x < 160; x += 8) {
        MBSprSlotPosSet(sprites[0], x, boardIntro_LogoPosTbl[D_801102B0 * 2].y);
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    sprites[1] = boardIntro_LogoCreate(1);
    for (time = 0.0f; time <= 1.0f; time += 0.1f) {
        MBSprSlotScaleSet(sprites[1], time, 1.0f);
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    boardIntro_LogoNop();
    HuPrcSleep(60);
}

// Shows the logo of Yoshi's Tropical Island.
void boardIntro_LogoYoshi(void) {
    s32 sprites[2];
    f32 scale;

    PlayMusic(57);
    HuPrcSleep(10);
    sprites[0] = boardIntro_LogoCreate(0);
    
    for (scale = 0.0f; scale <= 1.0f; scale += 0.1f) {
        MBSprSlotScaleSet(sprites[0], 1.0f, scale);
        HuPrcVSleep();
    }
    
    MBSprSlotScaleSet(sprites[0], 1.0f, 1.0f);
    HuPrcSleep(34);
    sprites[1] = boardIntro_LogoCreate(1);
    HuPrcSleep(42);
    boardIntro_LogoNop();
    HuPrcSleep(60);
}

// Shows the logo of Wario's Battle Canyon.
void boardIntro_LogoWario(void) {
    s32 sprites[2];
    f32 swing;
    f32 angle;
    f32 offset;
    s32 y;

    PlayMusic(0x39);
    HuPrcSleep(10);
    sprites[0] = boardIntro_LogoCreate(0);
    y = boardIntro_LogoPosTbl[D_801102B0 * 2].y;
    while (y < 81) {
        MBSprSlotPosSet(sprites[0], boardIntro_LogoPosTbl[D_801102B0 * 2].x, y);
        y += 16;
        HuPrcVSleep();
    }
    swing = 16.0f;
    angle = 5.0f;
    while (1) {
        offset = sinf(angle * 0.017453292519943295) * swing;
        angle += 50.0f;
        swing -= 0.4;
        if (swing <= 1.0f) {
            break;
        }
        MBSprSlotPosSet(sprites[0], boardIntro_LogoPosTbl[D_801102B0 * 2].x, y + offset);
        HuPrcVSleep();
    }
    MBSprSlotPosSet(sprites[0], boardIntro_LogoPosTbl[D_801102B0 * 2].x, y);
    HuPrcSleep(12);
    sprites[1] = boardIntro_LogoCreate(1);
    HuPrcSleep(27);
    boardIntro_LogoNop();
    HuPrcSleep(60);
}

// Shows the logo of Luigi's Engine Room.
void boardIntro_LogoLuigi(void) {
    s32 sprites[2];
    f32 swing;
    f32 angle;
    f32 offset;
    s32 x;
    s32 y;

    PlayMusic(0x39);
    HuPrcSleep(10);
    sprites[0] = boardIntro_LogoCreate(0);
    y = boardIntro_LogoPosTbl[D_801102B0 * 2].y;
    while (y < 88) {
        MBSprSlotPosSet(sprites[0], boardIntro_LogoPosTbl[D_801102B0 * 2].x, y);
        y += 16;
        HuPrcVSleep();
    }
    y -= 16;
    HuPrcSleep(23);
    sprites[1] = boardIntro_LogoCreate(1);
    x = boardIntro_LogoPosTbl[D_801102B0 * 2 + 1].x;
    while (x >= 166) {
        MBSprSlotPosSet(sprites[1], x, boardIntro_LogoPosTbl[D_801102B0 * 2 + 1].y);
        x -= 16;
        HuPrcVSleep();
    }
    swing = 16.0f;
    angle = 180.0f;
    while (1) {
        offset = sinf(angle * 0.017453292519943295) * swing;
        angle += 50.0f;
        swing -= 2.0;
        if (swing <= 1.0f) {
            break;
        }
        MBSprSlotPosSet(sprites[0], boardIntro_LogoPosTbl[D_801102B0 * 2].x + offset, y);
        MBSprSlotPosSet(sprites[1], x + offset, boardIntro_LogoPosTbl[D_801102B0 * 2 + 1].y);
        HuPrcVSleep();
    }
    MBSprSlotPosSet(sprites[0], boardIntro_LogoPosTbl[D_801102B0 * 2].x, y);
    MBSprSlotPosSet(sprites[1], x, boardIntro_LogoPosTbl[D_801102B0 * 2 + 1].y);
    HuPrcSleep(25);
    boardIntro_LogoNop();
    HuPrcSleep(60);
}

// Shows the logo of Mario's Rainbow Castle.
void boardIntro_LogoMario(void) {
    s32 sprites[2];
    f32 xOffset;
    f32 yOffset;
    f32 angle;
    f32 scale;
    f32 swing;

    HuPrcSleep(10);
    PlayMusic(0x39);
    sprites[0] = boardIntro_LogoCreate(0);
    xOffset = 164.0f;
    yOffset = 54.0f;
    for (angle = -90.0f; angle <= 450.0f; angle += 10.0f) {
        MBSprSlotPosSet(sprites[0], boardIntro_LogoPosTbl[D_801102B0 * 2].x - sinf(angle * 0.017453292519943295) * 110.0f + xOffset, boardIntro_LogoPosTbl[D_801102B0 * 2].y + cosf(angle * 0.017453292519943295) * 70.0f + yOffset);
        xOffset -= 1.0f;
        yOffset -= 1.0f;
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    sprites[1] = boardIntro_LogoCreate(1);
    for (scale = 0.0f; scale < 1.0f; scale += 0.2f) {
        MBSprSlotScaleSet(sprites[1], scale, scale);
        HuPrcVSleep();
    }
    swing = 0.3f;
    angle = 0.0f;
    while (1) {
        scale = sinf(angle * 0.017453292519943295) * swing + 1.0f;
        angle += 30.0f;
        swing -= 0.01;
        if (swing <= 0.0f) {
            break;
        }
        MBSprSlotScaleSet(sprites[1], scale, scale);
        HuPrcVSleep();
    }
    scale = 1.0f;
    MBSprSlotScaleSet(sprites[1], scale, scale);
    boardIntro_LogoNop();
    HuPrcSleep(60);
}

// Shows the logo of Bowser's Magma Mountain.
void boardIntro_LogoKoopa(void) {
    s32 sprites[2];
    f32 time;

    PlayMusic(0x39);
    HuPrcSleep(10);
    sprites[0] = boardIntro_LogoCreate(0);
    for (time = 0.0f; time <= 1.0f; time += 0.1f) {
        MBSprSlotScaleSet(sprites[0], time, 1.0f);
        HuPrcVSleep();
    }
    MBSprSlotScaleSet(sprites[0], 1.0f, 1.0f);
    HuPrcSleep(34);
    sprites[1] = boardIntro_LogoCreate(1);
    HuPrcSleep(42);
    boardIntro_LogoNop();
    HuPrcSleep(60);
}

// Shows the logo of Eternal Star.
void boardIntro_LogoEternalStar(void) {
    s32 sprites[2];
    f32 time;
    s32 x;
    s32 y;

    PlayMusic(0x39);
    HuPrcSleep(18);
    sprites[1] = boardIntro_LogoCreate(1);
    sprites[0] = boardIntro_LogoCreate(0);
    for (time = 0.0f; time <= 1.0f; time += 0.1f) {
        MBSprSlotScaleSet(sprites[0], time, time);
        HuPrcVSleep();
    }
    MBSprSlotScaleSet(sprites[0], 1.0f, 1.0f);
    HuPrcSleep(25);
    x = boardIntro_LogoPosTbl[D_801102B0 * 2 + 1].x;
    y = boardIntro_LogoPosTbl[D_801102B0 * 2 + 1].y;
    while (x > 170 && y < 81) {
        MBSprSlotPosSet(sprites[1], x, y);
        HuPrcVSleep();
        x -= 64;
        y += 16;
    }
    HuPrcSleep(30);
    boardIntro_LogoNop();
    HuPrcSleep(60);
}

void MBSprSlotInit(void);

// The falling letters are for boards without a logo. All eight boards have one.
void boardIntro_LogoExec(void) {
    s32 count;
    s16 message;
    s32 i;

    LoadBackgroundIndex(boardIntro_LogoBackNoTbl[D_801102B0]);
    WipeColorSet(255, 255, 255);
    SetFadeInTypeAndTime(2, 16);
    HuPrcSleep(16);
    if (boardIntro_LogoF[D_801102B0] != 0) {
        MBSprSlotInit();
        if (boardIntro_LogoFuncTbl[D_801102B0] != 0) {
            ((void (*)(void)) boardIntro_LogoFuncTbl[D_801102B0])();
        }
        InitFadeOut(2, 20);
        HuPrcSleep(20);
        MBBackKill();
        MBSprSlotKillAll();
        return;
    }
    count = boardIntro_BoardNameLenTbl[D_801102B0];
    message = GMesFontMesCreate(&boardIntro_LetterMes, (char *) boardIntro_BoardNameTbl[D_801102B0], 0, -1, -1);
    boardIntro_LetterF = 1;
    SprPosSet((&boardIntro_LetterGroup)[message], 0, 0, 0);
    for (i = 0; i < count; i++) {
        SprPosSet((&boardIntro_LetterGroup)[message], i + 1, (10 - count) * 3 + 30 + i * ((10 - count) * 2 + 17), -80);
        SprScaleSet((&boardIntro_LetterGroup)[message], i + 1, 1.5f, 1.5f);
    }
    for (i = 0; i < count; i++) {
        boardIntro_LetterObj[i] = omAddObj(0x1000, 0, 0, -1, boardIntro_LetterMain);
        boardIntro_LetterObj[i]->work[0] = i + 1;
        boardIntro_LetterObj[i]->work[1] = (10 - count) * 3 + 30 + i * ((10 - count) * 2 + 17);
        boardIntro_LetterObj[i]->work[2] = 0;
        HuPrcSleep(5);
    }
    HuPrcSleep(30);
    for (i = 0; i < 320; i += 10) {
        SprPosSet((&boardIntro_LetterGroup)[message], 0, i, 0);
        HuPrcVSleep();
    }
    InitFadeOut(2, 20);
    HuPrcSleep(20);
    GMesKillAllSpr(&boardIntro_LetterMes);
    boardIntro_LetterF = 0;
    MBBackKill();
}

// Moves Toad in a jump.
void boardIntro_KinopioJumpMain(KinopioJumpWork *work) {
    work->y += work->speedY;
    boardIntro_DemoObj[0]->height = work->y;
    if (work->speedY > 0.0f) {
        work->speedY -= 4.0f;
    } else {
        work->speedY -= 1.5f;
    }
    if (work->speedY <= 0.0f) {
        boardIntro_DemoObj[0]->coords.x = boardIntro_KinopioPos.x;
        boardIntro_DemoObj[0]->coords.z = boardIntro_KinopioPos.z;
        MBVecDirGet(&boardIntro_DemoObj[0]->coords, &Hu3DCameraCur->pos, &boardIntro_DemoObj[0]->rot);
    }
    if (work->speedY <= 0.0f && work->y < boardIntro_KinopioPos.y) {
        boardIntro_DemoObj[0]->height = boardIntro_KinopioPos.y;
        omDelObj(work);
    }
}

// Moves a player in a jump.
void boardIntro_PlayerJumpMain(PlayerJumpWork *work) {
    work->timer++;
    if (work->timer == 40) {
        MBMotionSet(GwPlayer[work->playerNo].player_obj, 1, 0);
    }
    work->y += work->speedY;
    GwPlayer[work->playerNo].player_obj->height = work->y;
    if (work->speedY > 0.0f) {
        work->speedY -= 4.0f;
    } else {
        work->speedY -= 1.5f;
    }
    if (work->speedY <= 0.0f) {
        GwPlayer[work->playerNo].player_obj->coords.x = boardIntro_PlayerPosTbl[D_801102B0][work->playerNo].x;
        GwPlayer[work->playerNo].player_obj->coords.z = boardIntro_PlayerPosTbl[D_801102B0][work->playerNo].z;
    }
    if (work->y < boardIntro_PlayerPosTbl[D_801102B0][work->playerNo].y) {
        GwPlayer[work->playerNo].player_obj->height = boardIntro_PlayerPosTbl[D_801102B0][work->playerNo].y;
        omDelObj(work);
    }
}

// The pipe grows, and the players jump out of it. On the first map Toad comes first.
void boardIntro_PlayerEnter(void) {
    Object *pipe;
    omObjData *obj;
    s32 i;

    LoadBackgroundIndex(boardIntro_PipeBackNoTbl[D_801102B0]);
    pipe = MBModelCreate(0x16, NULL);
    pipe->coords.x = boardIntro_PipePosTbl[D_801102B0].x;
    pipe->coords.y = boardIntro_PipePosTbl[D_801102B0].y;
    pipe->coords.z = boardIntro_PipePosTbl[D_801102B0].z;
    pipe->xScale = pipe->yScale = pipe->zScale = 0.0f;
    if (D_801102B0 == 8) {
        WipeColorSet(255, 255, 255);
    }
    SetFadeInTypeAndTime(2, 16);
    HuPrcSleep(16);
    PlaySound(0x40);
    for (i = 0; i < 90; i += 10) {
        pipe->xScale = pipe->zScale = 1.0f;
        pipe->yScale = sinf(i * 0.017453292519943295);
        HuPrcVSleep();
    }
    if (D_801102B0 == 8) {
        boardIntro_DemoObj[0] = MBModelCreate(7, boardIntro_KinopioMotTbl);
        boardIntro_DemoObj[0]->flags |= 1;
        boardIntro_DemoObj[0]->coords.x = boardIntro_PipePosTbl[D_801102B0].x;
        boardIntro_DemoObj[0]->coords.y = boardIntro_PipePosTbl[D_801102B0].y;
        boardIntro_DemoObj[0]->coords.z = boardIntro_PipePosTbl[D_801102B0].z;
        MBVecDirGet(&boardIntro_DemoObj[0]->coords, &Hu3DCameraCur->pos, &boardIntro_DemoObj[0]->rot);
    }
    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, (void *) boardIntro_CharMotTbl[GwPlayer[i].character]);
        HuCharFaceMotionLoad(*GwPlayer[i].player_obj->omObj1->model, GwPlayer[i].character, 0);
        GwPlayer[i].player_obj->coords.x = boardIntro_PipePosTbl[D_801102B0].x;
        GwPlayer[i].player_obj->coords.y = boardIntro_PipePosTbl[D_801102B0].y;
        GwPlayer[i].player_obj->coords.z = boardIntro_PipePosTbl[D_801102B0].z;
        GwPlayer[i].flags |= 2;
        MBVecDirGet(&GwPlayer[i].player_obj->coords, &Hu3DCameraCur->pos, &GwPlayer[i].player_obj->rot);
        MBMotionSet(GwPlayer[i].player_obj, 0, 0);
        MBModelDispOff(GwPlayer[i].player_obj);
        Hu3DMotionAttrChange(*GwPlayer[i].player_obj->omObj1->model, 2, 1);
    }
    if (D_801102B0 == 8) {
        obj = omAddObj(0x1000, 0, 0, -1, boardIntro_KinopioJumpMain);
        obj->work[1] = 0;
        obj->trans.y = boardIntro_PipePosTbl[D_801102B0].y;
        obj->scale.y = 80.0f;
        PlaySound(0x42);
        HuPrcSleep(5);
    }
    for (i = 0; i < 4; i++) {
        obj = omAddObj(0x1000, 0, 0, -1, boardIntro_PlayerJumpMain);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->trans.y = boardIntro_PipePosTbl[D_801102B0].y;
        obj->scale.y = 80.0f;
        MBModelDispOn(GwPlayer[i].player_obj);
        PlaySound(0x42);
        HuPrcSleep(5);
    }
    PlaySound(0x41);
    for (i = 90; i >= 0; i -= 10) {
        pipe->yScale = sinf(i * 0.017453292519943295);
        HuPrcVSleep();
    }
    MBModelKill(pipe);
    HuPrcSleep(20);
    for (i = 0; i < 4; i++) {
        MBPlayerVibrateSet(i, 1);
        HuPrcSleep(5);
    }
    for (i = 0; i < 4; i++) {
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 2, 2);
    }
}

// Koopa Troopa welcomes the players. On the last board Bowser interrupts.
void boardIntro_GreetExec(void) {
    s32 window;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        MBTweenMoveCreate(i, &boardIntro_PlayerTalkPosTbl[D_801102B0][i], 20, NULL);
    }
    for (j = 0; j < 20; j++) {
        for (i = 0; i < 4; i++) {
            MBVecDirGet(&GwPlayer[i].player_obj->coords, &boardIntro_NokoObj->coords, &GwPlayer[i].player_obj->rot);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 2, 2);
    }
    window = CreateTextWindow(30, 42, boardIntro_GreetWinWidthTbl[D_801102B0], boardIntro_GreetWinHeightTbl[D_801102B0]);
    LoadStringIntoWindow(window, (void *) boardIntro_GreetMesTbl[D_801102B0], -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    PlaySound(0x432);
    WaitForTextConfirmation(window);
    if (D_801102B0 == 7) {
        HideTextWindow(window);
        boardIntro_KoopaProc = omAddPrcObj(boardIntro_KoopaEnterProc, 0x300, 0x2000, 0);
        while (boardIntro_KoopaProc != NULL) {
            HuPrcVSleep();
        }
        window = CreateTextWindow(30, 42, boardIntro_GreetWinWidthTbl[D_801102B0], boardIntro_GreetWinHeightTbl[D_801102B0]);
        LoadStringIntoWindow(window, (void *) 0x243, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        WaitForTextConfirmation(window);
        MBTweenTurnCreate(0, &boardIntro_DemoObj[0]->coords, 10, boardIntro_NokoObj);
        LoadStringIntoWindow(window, (void *) 0x244, -1, -1);
        HuWinMesSpeedSet(window, 0);
        WaitForTextConfirmation(window);
        HuAudSeqFadeOut(90);
    }
    HideTextWindow(window);
}

void MBDiceValueClear(void);
void MBDiceBlockCreate(s32 playerNo);
void MBDiceNumberSprCreate(s32 arg0);
void MBDiceTurnOrderSet(void);

// The players hit the dice blocks. The highest number goes first, and everybody gets 10 coins.
void boardIntro_TurnOrderExec(void) {
    s32 timers[4];
    u8 state[4];
    u8 count[4];
    u8 order[4];
    s32 frames[4] = { 20, 30, 25, 20 };
    s32 i;
    s32 j;
    s32 window;

    for (i = 0; i < 4; i++) {
        MBTweenMoveCreate(i, &boardIntro_PlayerDicePosTbl[D_801102B0][i], frames[i], NULL);
        MBTweenTurnCreate(i, Hu3DCameraCur, frames[i], NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
        if (D_801102B0 == 8) {
            if (i == 0 || i == 3) {
                Hu3DMotionAttrChange(*GwPlayer[i].player_obj->omObj1->model, 0, 6);
                HmfModelData[*GwPlayer[i].player_obj->omObj1->model].motionSpeed = 0.5f;
            }
        }
    }
    for (i = 0; i < 31; i++) {
        for (j = 0; j < 4; j++) {
            if (frames[j] == i) {
                if (D_801102B0 == 8) {
                    if (j == 0 || j == 3) {
                        Hu3DMotionAttrChange(*GwPlayer[j].player_obj->omObj1->model, 4, 0);
                        HmfModelData[*GwPlayer[j].player_obj->omObj1->model].motionSpeed = 1.0f;
                    }
                }
                MBMotionShiftSetQuick(GwPlayer[j].player_obj, 2, 2);
            }
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    boardIntro_DiceF = 1;
    MBDiceInit();
    MBDiceValueClear();
    for (i = 0; i < 4; i++) {
        MBDiceBlockCreate(i);
        MBDiceNumberSprCreate(i);
    }
    MBDiceTurnOrderSet();
    HuPrcSleep(20);
    if (D_801102B0 != 8) {
        if (D_801102B0 == 7) {
            window = CreateTextWindow(76, 30, 16, 2);
            LoadStringIntoWindow(window, (void *) 0x256, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0xF2);
        } else {
            window = CreateTextWindow(70, 30, 16, 2);
            LoadStringIntoWindow(window, (void *) 0x248, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x437);
        }
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            state[i] = 1;
            count[i] = 0;
            timers[i] = (rand8() % 30U) + 5;
        }
        while (1) {
            for (i = 0; i < 4; i++) {
                timers[i]--;
                if (state[i] == 1) {
                    if ((GwPlayer[i].flags & 1) ? (timers[i] <= 0) : (ContBtnTrg[GwPlayer[i].port] & 0x8000)) {
                        state[i] = 2;
                        MBMotionSet(GwPlayer[i].player_obj, 5, 0);
                        MBMotionEndShiftSet(GwPlayer[i].player_obj, 2, 2);
                    }
                } else if (state[i] == 2) {
                    count[i]++;
                    if (count[i] == 5) {
                        MBDiceBlockHit(i);
                        state[i] = 0;
                    }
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
        HideTextWindow(window);
        HuPrcSleep(5);
        for (i = 0; i < 4; i++) {
            state[i] = MBDiceRollValueGet(i);
            order[i] = i;
        }
        for (i = 0; i < 4; i++) {
            for (j = i; j < 4; j++) {
                if (state[i] < state[j]) {
                    timers[0] = state[i];
                    state[i] = state[j];
                    state[j] = timers[0];
                    timers[0] = order[i];
                    order[i] = order[j];
                    order[j] = timers[0];
                }
            }
        }
        for (i = 0; i < 4; i++) {
            GwPlayer[order[i]].player_index = i;
            MBDiceNumberObjKill(i);
        }
        boardIntro_PlayerSort();
        MBStatusInit();
        boardIntro_StatusF = 1;
        for (i = 0; i < 4; i++) {
            HidePlayerHUDVisibility(i, 1);
        }
        HuPrcSleep(5);
        for (i = 0; i < 4; i++) {
            if (i == 0) {
                window = CreateTextWindow(30, 70, 14, 2);
            } else {
                window = CreateTextWindow(30, 70, 8, 1);
            }
            HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[i].character], i);
            if (D_801102B0 == 7) {
                LoadStringIntoWindow(window, (void *) (i + 0x257), -1, -1);
            } else {
                LoadStringIntoWindow(window, (void *) (i + 0x249), -1, -1);
            }
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            if (D_801102B0 == 7) {
                PlaySound(0xF2);
            } else {
                PlaySound(0x437);
            }
            WaitForTextConfirmation(window);
            HideTextWindow(window);
            MBMotionShiftSetQuick(GwPlayer[i].player_obj, 6, 0);
            MBMotionEndShiftSet(GwPlayer[i].player_obj, 2, 2);
            CharFXPlay(0x451, GwPlayer[i].character);
            MBDiceNumberKill(order[i]);
            MBStatusDispMoveSet(i + 10);
            while (MBStatusMoveCheck() != 0) {
                HuPrcVSleep();
            }
            MBPlayerVibrateSet(i, 4);
            HuPrcSleep(20);
        }
        if (D_801102B0 == 7) {
            window = CreateTextWindow(30, 70, 18, 2);
            LoadStringIntoWindow(window, (void *) 0x25B, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0xF2);
        } else {
            window = CreateTextWindow(30, 70, 17, 3);
            LoadStringIntoWindow(window, (void *) 0x24D, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x432);
        }
        WaitForTextConfirmation(window);
        HideTextWindow(window);
        for (i = 0; i < 4; i++) {
            if (i == 0) {
                MBCoinTakeCreate(0, 10);
            } else {
                MBCoinTakeCreateSound(i, 10, 0);
            }
            MBMotionShiftSetQuick(GwPlayer[i].player_obj, 7, 0);
            MBMotionEndShiftSet(GwPlayer[i].player_obj, 2, 2);
        }
        HuPrcSleep(30);
        if (D_801102B0 == 7) {
            window = CreateTextWindow(30, 70, 20, 4);
            LoadStringIntoWindow(window, (void *) 0x25C, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0xF2);
        } else {
            window = CreateTextWindow(30, 70, 12, 3);
            LoadStringIntoWindow(window, (void *) 0x24E, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x432);
        }
        WaitForTextConfirmation(window);
        HideTextWindow(window);
        MBDiceKillAll();
        boardIntro_DiceF = 0;
    }
}

void boardIntro_FirstTurnOrderExec(void);
void boardIntro_KoopaTalkExec(void);

// Shows the logo and the map of the board. Then the players come in and their order is decided.
void boardIntro_Main(void) {
    s32 mapFunc;
    s32 music;

    if (D_801102B0 == 8) {
        HmfLightMaxSet(1);
        HmfLightColorSet(0, 0x78, 0x78, 0x78);
        HmfLightColorSet(1, 0x40, 0x40, 0x60);
        HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    }
    if (D_801102B0 != 8) {
        boardIntro_LogoExec();
    }
    mapFunc = boardIntro_MapFuncTbl[D_801102B0];
    if (mapFunc != 0) {
        ((s32 (*)()) mapFunc)();
    }
    boardIntro_PlayerEnter();
    music = 0x11;
    if (D_801102B0 == 8) {
        music = 0x2A;
    }
    PlayMusic(music);
    ((s32 (*)()) boardIntro_GreetFuncTbl[D_801102B0])();
    if (D_801102B0 != 8) {
        boardIntro_GreetExec();
    }
    if (D_801102B0 == 7) {
        boardIntro_KoopaTalkExec();
    }
    boardIntro_TurnOrderExec();
    if (D_801102B0 == 8) {
        boardIntro_FirstTurnOrderExec();
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void boardIntro_ObjKill(void);

void boardIntro_BackKill(void);

// Frees everything and goes on when the fade is over.
void boardIntro_ExitMain(omObjData *obj) {
    s32 i;

    if (WipeStatGet() == 0) {
        boardIntro_BackKill();
        boardIntro_ObjKill();
        HuWinAllKill();
        if (boardIntro_StatusF != 0) {
            MBStatusClose();
        }
        if (boardIntro_LetterF != 0) {
            GMesKillAllSpr(&boardIntro_LetterMes);
        }
        for (i = 0; i < 16; i++) {
            if (boardIntro_LetterObj[i] != NULL) {
                omDelObj(boardIntro_LetterObj[i]);
            }
        }
        omOvlReturnEx(1);
    }
}

void boardIntro_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        if (D_801102B0 != 8) {
            InitFadeOut(2, 20);
            HuAudSeqFadeOut(30);
        } else {
            WipeColorSet(255, 255, 255);
            InitFadeOut(2, 20);
        }
        obj->func_ptr = boardIntro_ExitMain;
    }
}

// Sets up the systems of the board and loads the characters.
void boardIntro_ObjInit(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
}

// Frees all models and objects.
void boardIntro_ObjKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    MBCameraProcKill();
    if (boardIntro_NokoObj != NULL) {
        MBModelKill(boardIntro_NokoObj);
    }
    if (boardIntro_SpoonModel != -1) {
        Hu3DModelKill(boardIntro_SpoonModel);
    }
    for (i = 0; i < 4; i++) {
        if (boardIntro_DemoModel[i] != -1) {
            Hu3DModelKill(boardIntro_DemoModel[i]);
            boardIntro_DemoModel[i] = -1;
        }
        if (boardIntro_DemoObj[i] != NULL) {
            MBModelKill(boardIntro_DemoObj[i]);
            boardIntro_DemoObj[i] = NULL;
        }
        if (boardIntro_DemoTaskObj[i] != NULL) {
            omDelObj(boardIntro_DemoTaskObj[i]);
            boardIntro_DemoTaskObj[i] = NULL;
        }
    }
    if (boardIntro_DiceF != 0) {
        MBDiceKillAll();
    }
    if (boardIntro_KoopaProc != NULL) {
        EndProcess(boardIntro_KoopaProc);
    }
    MBMotionEndShiftClose();
}

void boardIntro_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
}

void boardIntro_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
