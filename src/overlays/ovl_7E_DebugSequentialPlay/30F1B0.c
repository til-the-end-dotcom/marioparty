// Debug screen, not reached in the normal game: plays all minigames in the order of the list. It is a copy of the
// random play screen (overlay 0x7A) with another way to pick the minigame.

#include "common.h"
#include "30F1B0.h"

extern s16 omDbgSeqPlayNo;
extern u8 debugSequentialPlay_MesBuf;
extern Process *debugSequentialPlay_MesProcess;

void debugSequentialPlay_LightInit(omObjData *arg0, s16 arg1, f32 arg2, u8 *arg3, u8 *arg4);
void debugSequentialPlay_MesMain(void);
void debugSequentialPlay_LightMain(omObjData *arg0);
void debugSequentialPlay_WaterInit(void);
void debugSequentialPlay_MenuMain(void);
void debugSequentialPlay_WaterMain(void);
void debugSequentialPlay_PanelGroupSet(u16 arg0);
void debugSequentialPlay_PanelCoinCreate(u16 arg0);
void debugSequentialPlay_PanelMain(void);
void espAnimTypeSet(u16, u16);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);
void HuVecFaceNormal(s16 *, s16 *, s16 *, Vec *);
void debugSequentialPlay_Panel1Init(omObjData* arg0);
void debugSequentialPlay_Panel2Init(omObjData* arg0);
void debugSequentialPlay_Panel3Init(omObjData* arg0);
void debugSequentialPlay_Panel4Init(omObjData* arg0);
void debugSequentialPlay_MenuInit(omObjData *arg0);
void debugSequentialPlay_ExitWatch(void);
void debugSequentialPlay_TitleMain(void);
void debugSequentialPlay_PadMain(void);
void debugSequentialPlay_CameraSet(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);

// Sets up the screen.
void debugSequentialPlay_OvlEntry(void) {
    s32 i;
    u16 comNum = 0;

    omInitObjMan(36, 15);
    for (i = 0; i < 4; i++) {
        debugSequentialPlay_CoinBonus[i] = GwPlayer[i].coins_mg;
    }
    omSysObjInit();
    HmfSprInit(30);
    Hu3DAnimInit(3);
    HuWinInit();
    debugSequentialPlay_CameraSet(45.0f, 1100.0f, 90.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].flags & 1) {
            comNum++;
        }
    }
    if (comNum == 4) {
        debugSequentialPlay_AllComF = 1;
    }
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0, 0, 0);
    HmfLightColorSet(1, 0, 0, 0);
    HmfLightDirSet(1, 0.0f, 100.0f, 0.0f);
    HmfLightColorSet(2, debugSequentialPlay_LightColorTbl[0], debugSequentialPlay_LightColorTbl[1], debugSequentialPlay_LightColorTbl[2]);
    HmfLightDirSet(2, -88.0f, -65.0f, 47.0f);
    HmfLightColorSet(3, debugSequentialPlay_LightColorTbl[3], debugSequentialPlay_LightColorTbl[4], debugSequentialPlay_LightColorTbl[5]);
    HmfLightDirSet(3, -64.0f, -50.0f, 87.0f);
    omMakeGroup(0, 4);
    debugSequentialPlay_MesProcess = omAddPrcObj(debugSequentialPlay_TitleMain, 0x3FFF, 0, 0);
    omSetStatBit(omAddObj(100, 0, 0, -1, debugSequentialPlay_PadMain), 0xA0);
    omAddObj(10, 0, 0, 0, debugSequentialPlay_Panel1Init);
    omAddObj(10, 0, 0, 0, debugSequentialPlay_Panel2Init);
    omAddObj(10, 0, 0, 0, debugSequentialPlay_Panel3Init);
    omAddObj(10, 0, 0, 0, debugSequentialPlay_Panel4Init);
    omAddObj(0, 0, 0, -1, debugSequentialPlay_MenuInit);
    omAddObj(10000, 0, 0, -1, debugSequentialPlay_ExitWatch);
    InitSprite(0x8000E);
    debugSequentialPlay_IconAnim = InitSprite(0x21);
    debugSequentialPlay_DigitAnim = InitSprite(0x7C);
    debugSequentialPlay_LetterAnim = InitSprite(0x7B);
    SetFadeInTypeAndTime(255, 16);
}

void debugSequentialPlay_PanelInit(omObjData *arg0, u16 arg1);

void debugSequentialPlay_Panel1Init(omObjData *obj) {
    debugSequentialPlay_PanelInit(obj, 0);
}

void debugSequentialPlay_Panel2Init(omObjData *obj) {
    debugSequentialPlay_PanelInit(obj, 1);
}

void debugSequentialPlay_Panel3Init(omObjData *obj) {
    debugSequentialPlay_PanelInit(obj, 2);
}

void debugSequentialPlay_Panel4Init(omObjData *obj) {
    debugSequentialPlay_PanelInit(obj, 3);
}

// Panel of a player: face, coins and group.
void debugSequentialPlay_PanelInit(omObjData *obj, u16 playerNo) {
    u16 face;
    u16 icon;
    u16 i;

    face = InitEspriteSlot(debugSequentialPlay_FaceAnim, GwPlayer[playerNo].character, 1);
    ShowBasicSprite(face);
    espTPLvlSet(face, 0xFF);
    SetBasicSpritePos(face, (debugSequentialPlay_PanelPosX + playerNo)->y, (debugSequentialPlay_PanelPosY + playerNo)->y);
    icon = InitEspriteSlot(debugSequentialPlay_IconAnim, 0, 1);
    ShowBasicSprite(icon);
    espTPLvlSet(icon, 0xFF);
    SetBasicSpritePos(icon, (debugSequentialPlay_PanelPosX + playerNo)->y + 0x40, (debugSequentialPlay_PanelPosY + playerNo)->y + 0x30);
    for (i = 0; i < 4; i++) {
        debugSequentialPlay_LetterSprite[playerNo][i] = InitEspriteSlot(debugSequentialPlay_LetterAnim, 0, 1);
    }
    debugSequentialPlay_PanelCoinCreate(playerNo);
    debugSequentialPlay_PanelGroupSet(playerNo);
    HuWinCreate((debugSequentialPlay_PanelPosX + playerNo)->y + 0x4B, (debugSequentialPlay_PanelPosY + playerNo)->y + 0x1B, 0x3A, 0xC, 0, 0);
    obj->func_ptr = debugSequentialPlay_PanelMain;
}

// Does nothing.
void debugSequentialPlay_PanelMain(void) {
}

// Unused in the game: lets light 2 change between green and yellow.
void debugSequentialPlay_Light2Init(void *obj) {
    u8 colorStart[3];
    u8 colorEnd[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        colorStart[i] = debugSequentialPlay_LightColorTbl[i];
    }
    colorEnd[0] = 0xBE;
    colorEnd[1] = 0xBE;
    colorEnd[2] = 0xC;
    debugSequentialPlay_LightInit(obj, 2, 1.0f, colorStart, colorEnd);
}

// Unused in the game. The colors are never set.
void debugSequentialPlay_Light3Init(void *obj) {
    s32 colorStart[2];
    s32 colorEnd;

    debugSequentialPlay_LightInit(obj, 3, 0.1f, colorStart, &colorEnd);
}

// Used only by the two functions above.
void debugSequentialPlay_LightInit(omObjData *obj, s16 lightNo, f32 speed, u8 *colorStart, u8 *colorEnd) {
    LightWork *work = obj->data = HuMemAllocTag(sizeof(LightWork), 0x7918);
    s32 i;

    work->lightNo = lightNo;
    work->speed = speed;
    work->time = 0;
    for (i = 0; i < 3; i++) {
        work->colorStart[i] = work->color[i] = colorStart[i];
        work->colorEnd[i] = colorEnd[i];
        work->backF[i] = 0;
        work->endF[i] = 0;
        if (colorStart[i] < colorEnd[i]) {
            work->step[i] = 1;
        } else if (colorStart[i] > colorEnd[i]) {
            work->step[i] = -1;
        } else {
            work->step[i] = 0;
        }
    }
    obj->func_ptr = debugSequentialPlay_LightMain;
}

// Moves the color of a light to and fro between two colors.
void debugSequentialPlay_LightMain(omObjData *obj) {
    LightWork *work = obj->data;
    s32 i;

    work->time += work->speed;
    if (work->time >= 1.0f) {
        work->time = 0.0f;
        for (i = 0; i < 3; i++) {
            if (work->endF[i] != 1) {
                work->color[i] += work->step[i];
                // Both arms are the same, but the code differs with one arm.
                if (work->backF[i] == 0) {
                    if (work->step[i] > 0) {
                        if (work->color[i] >= work->colorEnd[i]) {
                            work->backF[i] = 1;
                            work->step[i] = -1;
                            work->endF[i] = 1;
                        }
                    } else {
                        if (work->color[i] <= work->colorStart[i]) {
                            work->backF[i] = 0;
                            work->step[i] = 1;
                            work->endF[i] = 1;
                        }
                    }
                } else {
                    if (work->step[i] > 0) {
                        if (work->color[i] >= work->colorEnd[i]) {
                            work->backF[i] = 1;
                            work->step[i] = -1;
                            work->endF[i] = 1;
                        }
                    } else {
                        if (work->color[i] <= work->colorStart[i]) {
                            work->backF[i] = 0;
                            work->step[i] = 1;
                            work->endF[i] = 1;
                        }
                    }
                }
            }
        }
        HmfLightColorSet(work->lightNo, work->color[0], work->color[1], work->color[2]);
    }
    for (i = 0; i < 3; i++) {
        if (work->endF[i] == 0) {
            break;
        }
    }
    if (i == 3) {
        work->color[0] ^= 1;
        work->unk_27 = 0;
        work->time = 0.0f;
    }
}

// Creates the sprites for the coins of a player.
void debugSequentialPlay_PanelCoinCreate(u16 playerNo) {
    s16 coins = GwPlayer[playerNo].coins;
    u16 digit1;
    u16 digit2;
    u16 digit3;

    digit1 = InitEspriteSlot(debugSequentialPlay_DigitAnim, 0, 1);
    espAnimFrameSet(digit1, coins / 100, 0);
    SetBasicSpritePos(digit1, (debugSequentialPlay_PanelPosX + playerNo)->y + 0x58, (debugSequentialPlay_PanelPosY + playerNo)->y + 0x20);
    coins %= 100;
    digit2 = InitEspriteSlot(debugSequentialPlay_DigitAnim, 0, 1);
    espAnimFrameSet(digit2, coins / 10, 0);
    SetBasicSpritePos(digit2, (debugSequentialPlay_PanelPosX + playerNo)->y + 0x68, (debugSequentialPlay_PanelPosY + playerNo)->y + 0x20);
    coins %= 10;
    digit3 = InitEspriteSlot(debugSequentialPlay_DigitAnim, 0, 1);
    espAnimFrameSet(digit3, coins, 0);
    SetBasicSpritePos(digit3, (debugSequentialPlay_PanelPosX + playerNo)->y + 0x78, (debugSequentialPlay_PanelPosY + playerNo)->y + 0x20);
}

MgData debugSequentialPlay_MgTbl[] = {
    { 0, 1, 11, 0, 805, "01:SHINKEI SUIJYAKU" },
    { 0, 2, 11, 1, 806, "02:ICHIKA BACHIKA" },
    { 0, 3, 11, 2, 807, "03:SLOT MACHINE" },
    { 0, 4, 11, 3, 808, "04:ANAHORI MARIO" },
    { 0, 5, 11, 4, 809, "05:SUMOGRI MARIO" },
    { 0, 6, 12, 5, 810, "06:NOKONOKO TAMATEBAKO" },
    { 1, 0, 11, 1000, 100, "07:" },
    { 1, 7, 11, 6, 811, "08:SAME GAME" },
    { 1, 0, 11, 1000, 100, "09:PAKKUNFLOWER WO SUKUE" },
    { 0, 8, 11, 7, 812, "10:BOMHEI WATASHI" },
    { 1, 9, 12, 8, 813, "11:YOSI NO SHITAAWASE" },
    { 0, 10, 12, 9, 814, "12:AMIDAKUJI" },
    { 0, 11, 12, 10, 815, "13:LEADER WA DAREDA" },
    { 0, 12, 12, 11, 816, "14:ISUTORI GAME" },
    { 0, 13, 12, 12, 817, "15:MARIO NO JIKAHATSUDEN" },
    { 0, 14, 12, 13, 818, "16:DIGITAL KATANUKI" },
    { 0, 15, 12, 14, 819, "17:MARIO HYAKUMENSOU" },
    { 0, 16, 12, 15, 820, "18:PAKKUNFLOWER TATAKI" },
    { 1, 0, 11, 1000, 100, "19:HONOO NO KURIBO BOKUJYO" },
    { 1, 0, 11, 1000, 100, "20:" },
    { 0, 17, 12, 16, 821, "21:KOOPA NO KIMOCHI" },
    { 0, 18, 12, 17, 822, "22:BOWLING GOGO" },
    { 0, 19, 11, 18, 823, "23:HIPDROP" },
    { 0, 20, 12, 19, 824, "24:KOOPA FUUSEN" },
    { 0, 21, 12, 20, 825, "25:TEN COUNT COIN" },
    { 0, 22, 12, 21, 826, "26:HAMMER COIN" },
    { 0, 23, 12, 22, 827, "27:KUZURERU YUKA WO KAKENUKERO" },
    { 1, 0, 11, 1000, 100, "28:BOUTAKATOBI DE JUMP" },
    { 0, 24, 12, 23, 828, "29:BLOCKYAMANO OTAKARA SAGASHI" },
    { 0, 25, 12, 24, 829, "30:PLATE WATARI" },
    { 0, 26, 12, 25, 830, "31:BOUWATARI" },
    { 0, 27, 12, 26, 831, "32:IROIRO KINOKO" },
    { 1, 0, 11, 1000, 100, "33:" },
    { 1, 28, 11, 1000, 832, "34:YOUGAN TANIZOKO OKKOTI" },
    { 0, 56, 12, 27, 860, "35:HAMMERBROS ITEM NO TOU" },
    { 0, 29, 12, 28, 833, "36:KOSODORO GAME" },
    { 0, 30, 11, 29, 834, "37:SLIDER RACE" },
    { 0, 31, 12, 30, 835, "38:NOKKARE BALL" },
    { 0, 32, 12, 31, 836, "39:TSUNAWATARI DE DANGEROUS" },
    { 0, 33, 12, 32, 837, "40:NOKONOKO POLE" },
    { 0, 34, 12, 33, 838, "41:NOKONOKO KOROKORO" },
    { 0, 35, 11, 34, 839, "42:PUKAPUKA ISLAND" },
    { 0, 36, 12, 35, 840, "43:CRANE GAME" },
    { 1, 0, 11, 1000, 861, "44:BUMGEE JUMP" },
    { 1, 0, 11, 1000, 100, "45:" },
    { 1, 37, 11, 1000, 841, "46:CHIE NO HIMO" },
    { 0, 55, 11, 36, 859, "47:HAPPY FLOWER" },
    { 1, 0, 11, 1000, 100, "48:OTAKARA KIBAKO" },
    { 1, 0, 11, 1000, 100, "49:HUWAHUWA BALOON" },
    { 0, 38, 12, 37, 842, "50:THROTTLE RACING" },
    { 0, 39, 12, 38, 843, "51:MARIO ORCHESTRA" },
    { 0, 40, 12, 39, 844, "52:MUKADE GOGO" },
    { 0, 41, 12, 40, 845, "53:SENCHOUSAN NO MEIREIDESU" },
    { 1, 0, 11, 1000, 100, "54:PK SOCCER" },
    { 0, 42, 12, 41, 846, "55:LIMBO DANCE" },
    { 0, 43, 12, 42, 847, "56:BOMHEI BASKET" },
    { 0, 44, 12, 43, 848, "57:ITEM FISHING" },
    { 0, 45, 12, 44, 849, "58:MINI SOCCER" },
    { 0, 46, 12, 45, 850, "59:OTAKARA TOUCHDOWN" },
    { 0, 47, 12, 46, 851, "60:NAWANAWA PYONPYON" },
    { 0, 28, 11, 52, 832, "61:HASHIRE! NOKKARE BALL" },
    { 0, 37, 11, 52, 841, "62:ISOGE! NOKKARE BALL" },
    { 1, 0, 11, 1000, 100, "63:BOMBER MARIO" },
    { 0, 48, 12, 47, 852, "64:TRUCK RACE" },
    { 1, 49, 11, 1000, 853, "65:TOUR DE MARIO" },
    { 0, 50, 12, 48, 854, "66:MARIO BLUE" },
    { 0, 51, 12, 49, 855, "67:JURASIC PAKKUN" },
    { 0, 52, 12, 50, 856, "68:TSUNAHIKI DE DANGEROUS" },
    { 0, 53, 12, 51, 857, "69:MARIO BOAT" },
    { 0, 54, 11, 52, 858, "70:SUSUME! NOKKARE BALL" },
    { 0, 0, 12, 105, 100, "71:KINOKO DANI" },
    { 0, 0, 12, 54, 100, "72:MB01" },
    { 0, 0, 12, 55, 100, "73:MB02" },
    { 0, 0, 12, 56, 100, "74:MB03" },
    { 0, 0, 12, 57, 100, "75:MB04" },
    { 0, 0, 12, 58, 100, "76:MB05" },
    { 0, 0, 12, 59, 100, "77:MB06" },
    { 0, 0, 12, 60, 100, "78:MB07" },
    { 0, 0, 12, 61, 100, "79:MB08" },
    { 0, 0, 12, 99, 100, "80:STAFFROLL" },
    { 0, 0, 12, 112, 100, "81@MOTION CHECK" },
    { 0, 0, 12, 98, 100, "82:MB OPENING" },
    { 0, 0, 12, 65, 100, "83:MB ENDING" },
    { 0, 0, 12, 111, 100, "84:INST" },
    { 0, 0, 11, 123, 100, "85:RESULT" },
    { 0, 0, 11, 127, 100, "86:TRIAL MODE" },
    { 0, 0, 11, 120, 100, "87:MQOPEN" },
    { 0, 0, 11, 113, 100, "88:MQ00" },
    { 1, 0, 11, 1000, 100, "89:" },
    { 0, 0, 12, 122, 100, "90*RANDOM PLAY" }
};

MgGroup debugSequentialPlay_GroupTbl[] = {
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 2, 3, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 1, 1, 1, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } },
    { 0, 0, 0, 0, { 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 } }
};

// The x position of each panel is in the y field.
Vec2s_DebugSequentialPlay debugSequentialPlay_PanelPosX[] = { { 0, 24 }, { 0, 162 }, { 0, 24 }, { 0, 162 } };
Vec2s_DebugSequentialPlay debugSequentialPlay_PanelPosY[] = { { 0, 44 }, { 0, 44 }, { 0, 104 }, { 0, 104 } };
u8 debugSequentialPlay_LightColorTbl[] = { 9, 160, 12, 200, 0, 0 };
// Only computer players: every minigame starts at once.
u16 debugSequentialPlay_AllComF = 0;
// The fade is done.
u16 debugSequentialPlay_ReadyF = 0;
u16 debugSequentialPlay_StartF = 0;
s32 debugSequentialPlay_Unused = 0;
u16 debugSequentialPlay_ExitF = 0;

// Shows the group of a player as "MAIN" or "SUB" in letter sprites. When everybody plays alone nothing is shown.
void debugSequentialPlay_PanelGroupSet(u16 playerNo) {
    u16 total = 0;
    u8 mainStr[4] = { 0xC, 0, 8, 0xD };
    u8 subStr[4] = { 0x12, 0x14, 1, 0x19 };
    u8 *str;
    s32 i;
    s32 y;

    for (i = 0; i < 4; i++) {
        total += GwPlayer[i].group;
    }
    if (total == 6) {
        for (i = 0; i < 4; i++) {
            espDispOff(debugSequentialPlay_LetterSprite[playerNo][i]);
        }
        return;
    }
    if (GwPlayer[playerNo].group == 0) {
        str = mainStr;
    } else {
        str = subStr;
    }
    for (i = 0; i < 4; i++) {
        ShowBasicSprite(debugSequentialPlay_LetterSprite[playerNo][i]);
        espAnimFrameSet(debugSequentialPlay_LetterSprite[playerNo][i], *str++, 0);
        espAnimTypeSet(debugSequentialPlay_LetterSprite[playerNo][i], 1);
        y = i * 16 + 0x48;
        SetBasicSpritePos(debugSequentialPlay_LetterSprite[playerNo][i], (debugSequentialPlay_PanelPosX + playerNo)->y + y, (debugSequentialPlay_PanelPosY + playerNo)->y + 8);
    }
    if (GwPlayer[playerNo].group == 1) {
        espDispOff(debugSequentialPlay_LetterSprite[playerNo][3]);
    }
}

void debugSequentialPlay_MgPick(void);

// Chooses the minigames and opens the window.
void debugSequentialPlay_MenuInit(omObjData *obj) {
    char unused[0x200]; // Never used. Only the size of the stack frame in the ROM asks for it.
    s32 i;

    debugSequentialPlay_MgPick();
    debugSequentialPlay_TitleWin = HuWinCreate(0x48, 0x12, 0xB0, 0x14, 0, 0);
    debugSequentialPlay_MesWin = HuWinCreate(0x20, 0xA0, 0x100, 0x38, 0, 0);
    for (i = 0; i < 4; i++) {
        GwPlayer[i].coins += debugSequentialPlay_CoinBonus[i];
        if (GwPlayer[i].coins > 999) {
            GwPlayer[i].coins = 999;
        }
        if (GwPlayer[i].coins < 0) {
            GwPlayer[i].coins = 0;
        }
    }
    debugSequentialPlay_WaterInit();
    PlayMusic(0x15);
    obj->func_ptr = debugSequentialPlay_MenuMain;
}

// Chooses a minigame and starts it.
void debugSequentialPlay_MenuMain(void) {
    s32 i;
    s32 j;

    rand8();
    debugSequentialPlay_WaterMain();
    if (debugSequentialPlay_ReadyF == 0) {
        if (WipeStatGet() != 0) {
            return;
        }
        debugSequentialPlay_ReadyF = 1;
        if (debugSequentialPlay_StartF == 1) {
            GwSystem.mgNo = debugSequentialPlay_MgTbl[debugSequentialPlay_MgIndex].mgNo - 1;
            omOvlCallEx(debugSequentialPlay_MgTbl[debugSequentialPlay_MgIndex].ovl, 0, 0x94);
            return;
        }
        for (i = 0; i < gNumOfControllers; i++) {
            if ((ContBtn[i] & 0x20) && (ContBtn[i] & 0x10)) {
                debugSequentialPlay_ExitF = 1;
                return;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if ((ContBtnTrg[i] & 0x8000) || debugSequentialPlay_AllComF == 1) {
            HuAudSeqFadeOut(40);
            HuWinAllKill();
            InitFadeOut(2, 20);
            debugSequentialPlay_StartF = 1;
            debugSequentialPlay_ReadyF = 0;
            return;
        }
        if (ContBtnTrg[i] & 0x4000) {
            debugSequentialPlay_MgPick();
            EndProcess(debugSequentialPlay_MesProcess);
            debugSequentialPlay_MesProcess = omAddPrcObj(debugSequentialPlay_MesMain, 0x3FFF, 0, 0);
            for (j = 0; j < 4; j++) {
                debugSequentialPlay_PanelGroupSet(j);
            }
        }
    }
}

void debugSequentialPlay_GroupSet(u16 arg0);

// Takes the next minigame of the list.
void debugSequentialPlay_MgPick(void) {
    s16 next;
    u16 mgIndex;

    while (TRUE) {
        if (debugSequentialPlay_MgTbl[omDbgSeqPlayNo].state == 0) {
            break;
        }
        omDbgSeqPlayNo++;
        if (omDbgSeqPlayNo >= 0x46) {
            omDbgSeqPlayNo = 0;
        }
    }
    mgIndex = omDbgSeqPlayNo;
    next = mgIndex + 1;
    omDbgSeqPlayNo = next;
    debugSequentialPlay_MgIndex = mgIndex;
    if (next >= 0x46) {
        omDbgSeqPlayNo = 0;
    }
    debugSequentialPlay_GroupSet(debugSequentialPlay_MgIndex);
}

// Gives the groups of the minigame to the players in random order.
void debugSequentialPlay_GroupSet(u16 mgIndex) {
    u8 groups[4];
    MgGroup *entry = &debugSequentialPlay_GroupTbl[mgIndex];
    s32 i;

    groups[0] = entry->group1;
    groups[1] = entry->group2;
    groups[2] = entry->group3;
    groups[3] = entry->group4;
    i = 0;
    do {
        s32 no = rand8() & 3;

        if (groups[no] != 0xFF) {
            GwPlayer[i].group = groups[no];
            groups[no] = 0xFF;
            i++;
        }
    } while (i != 4);
}

void debugSequentialPlay_Exit();

void debugSequentialPlay_ExitWatch(void) {
    if (debugSequentialPlay_ExitF != 0 || omSysExitReq != 0) {
        debugSequentialPlay_Exit(0x83);
        HuAudSeqFadeOut(0x28);
        HuWinAllKill();
    }
}

// Shows the title text, then starts the messages.
void debugSequentialPlay_TitleMain(void) {
    char unused[0x200]; // Never used. Only the size of the stack frame in the ROM asks for it.

    HuWinMesSpeedSet(debugSequentialPlay_TitleWin, 0);
    LoadStringIntoWindow(debugSequentialPlay_TitleWin, "SEQUENTIAL PLAY", -1, -1);
    while (HuWinStatGet(debugSequentialPlay_TitleWin) != 0) {
        HuPrcVSleep();
    }
    EndProcess(debugSequentialPlay_MesProcess);
    debugSequentialPlay_MesProcess = omAddPrcObj(debugSequentialPlay_MesMain, 0x3FFF, 0, 0);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Writes the name of the minigame.
void debugSequentialPlay_MesMain(void) {
    s8 str[512];

    HuWinMesClear(debugSequentialPlay_MesWin);
    HuWinSizeIgnoreBreaks();
    HuWinInsertMesSet(debugSequentialPlay_MesWin, (void *) debugSequentialPlay_MgTbl[debugSequentialPlay_MgIndex].nameMes, 0);
    sprintf(str, "\x82\xC2\x82\xAB\x81\x4A\x82\xCD\x81\x75\x87\x40\x81\x76"); // "つき゛は「①」"
    HuWinStrConvert(&debugSequentialPlay_MesBuf, (u8 *) str);
    LoadStringIntoWindow(debugSequentialPlay_MesWin, &debugSequentialPlay_MesBuf, -1, -1);
    while ((HuWinStatGet(debugSequentialPlay_MesWin) << 0x10) != 0) {
        HuPrcVSleep();
    }
    EndProcess(debugSequentialPlay_MesProcess);
    while (1) {
        HuPrcVSleep();
    }
}

void debugSequentialPlay_WaterDLCreate(void);

// Creates the water in the background, a grid of 15 x 15 points.
void debugSequentialPlay_WaterInit(void) {
    Vtx *verts;
    Vtx *vtx;
    Vtx *src;
    u16 i;
    u16 j;
    s32 x;
    s32 z;

    debugSequentialPlay_WaveLength = 2.5f;
    debugSequentialPlay_WavePeriod = 2.0f;
    debugSequentialPlay_WaveHeight = 50.0f;
    debugSequentialPlay_WaveTime = 0.0f;
    for (i = 0; i < Hu3DBufNum; i++) {
        debugSequentialPlay_WaterVtx[i] = HuMemAllocTag(0xE10, 0x7918);
        debugSequentialPlay_WaterDL[i] = HuMemAllocTag(0x4000, 0x7918);
    }
    verts = debugSequentialPlay_WaterVtx[Hu3DBufNo];
    for (z = 0; z < 15; z++) {
        for (x = 0; x < 15; x++) {
            vtx = &verts[x + z * 15];
            vtx->v.ob[0] = x * 200.0f - 1400.0f;
            vtx->v.ob[1] = 0;
            vtx->v.ob[2] = z * 200.0f - 1400.0f;
            vtx->v.cn[0] = 0x20;
            vtx->v.cn[1] = 0x40;
            vtx->v.cn[2] = 0x20;
            vtx->v.cn[3] = 0x80;
        }
    }
    for (i = 0; i < Hu3DBufNum; i++) {
        if (i != Hu3DBufNo) {
            src = verts;
            vtx = debugSequentialPlay_WaterVtx[i];
            for (j = 0; j < 225; j++) {
                *vtx++ = *src++;
            }
        }
    }
    debugSequentialPlay_WaterDLCreate();
    debugSequentialPlay_WaterModel = Hu3DDisplayListModelCreate(0xA81, debugSequentialPlay_WaterDL[Hu3DBufNo], 4);
}

// Makes the display list of the water.
void debugSequentialPlay_WaterDLCreate(void) {
    Gfx *dl;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < Hu3DBufNum; i++) {
        dl = debugSequentialPlay_WaterDL[i];
        gDPPipeSync(dl++);
        gDPSetRenderMode(dl++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
        gSPSetGeometryMode(dl++, G_LIGHTING);
        gSPTexture(dl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
        gDPSetColorDither(dl++, G_CD_BAYER);
        gDPSetPrimColor(dl++, 0, 0, 0x1E, 0x5E, 0xBC, 0xB0);
        gDPSetCombineMode(dl++, G_CC_SHADE, G_CC_SHADE);
        gDPSetTextureLUT(dl++, G_TT_NONE);
        for (j = 0; j < 14; j++) {
            gSPVertex(dl++, &debugSequentialPlay_WaterVtx[i][j * 15], 30, 0);
            for (k = 0; k < 14; k++) {
                gSP2Triangles(dl++, k, k + 1, k + 15, 0, k + 1, k + 16, k + 15, 0);
            }
        }
        gDPPipeSync(dl++);
        gSPEndDisplayList(dl++);
    }
}

// Moves the points of the water in a round wave and calculates their normals.
void debugSequentialPlay_WaterMain(void) {
    f32 normal[3];
    Vtx *verts;
    Vtx *vtx;
    f32 x;
    f32 z;
    s32 i;
    s32 j;
    s32 k;
    s32 row;
    s32 right;
    s32 below;

    *(Gfx **) HmfModelData[debugSequentialPlay_WaterModel].hmf->dispList = debugSequentialPlay_WaterDL[Hu3DBufNo];
    verts = debugSequentialPlay_WaterVtx[Hu3DBufNo];
    for (i = 0; i < 14; i++) {
        for (j = 0; j < 14; j++) {
            vtx = &verts[j + i * 15];
            x = vtx->v.ob[0];
            z = vtx->v.ob[2];
            vtx->v.ob[1] = sindf((debugSequentialPlay_WaveTime / debugSequentialPlay_WavePeriod - kmc_sqrtf(x * x + z * z) / debugSequentialPlay_WaveLength) * 6.283185307179586) * debugSequentialPlay_WaveHeight;
        }
    }
    debugSequentialPlay_WaveTime += 1.0f;
    for (i = 0; i < 14; i++) {
        for (j = 0, row = i * 15, right = row + 1, below = (i + 1) * 15; j < 14; j++) {
            vtx = &verts[j + row];
            HuVecFaceNormal(vtx->v.ob, verts[j + right].v.ob, verts[j + below].v.ob, (Vec *) normal);
            for (k = 0; k < 3; k++) {
                vtx->v.cn[k] = (s32) (normal[k] * 127.0f);
            }
        }
    }
}

void debugSequentialPlay_CameraSet(f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 centerX, f32 centerY, f32 centerZ) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = centerX;
    Center.y = centerY;
    Center.z = centerZ;
    gCameraList->fov = fov;
}

// Does nothing.
void debugSequentialPlay_PadMain(void) {
    s32 i = 0;
    
    for (i = 0; i < gNumOfControllers; i++) {}

}

void debugSequentialPlay_Exit(void) {
    omOvlReturnEx(1);
}
