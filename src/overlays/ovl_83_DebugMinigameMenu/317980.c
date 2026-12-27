// Debug menu, not reached in the normal game: starts any minigame, board or scene, with options for each player.
// The list has the Japanese working titles of the minigames, also of some that are not in the game.

#include "common.h"
#include "317980.h"

extern u32 omOvlPrev;
void debugMinigameMenu_PadMain(void);
void debugMinigameMenu_MenuInit(omObjData *obj);
extern s16 debugMinigameMenu_CharModel[];
extern s16 debugMinigameMenu_CharWaitMot[];
extern s16 debugMinigameMenu_CharOkMot[];
extern s16 debugMinigameMenu_BackAnim;
void espFilePaletteScale(s16 id, f32 r, f32 g, f32 b);
extern s16 debugMinigameMenu_CursorAnim;
extern s16 debugMinigameMenu_StarSprite[];
extern s16 debugMinigameMenu_StarAnim;
void debugMinigameMenu_CameraSet(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern s8 debugMinigameMenu_StickYOld[];
extern s8 debugMinigameMenu_StickXOld[];
extern u16 debugMinigameMenu_RepeatTime[];
extern u16 debugMinigameMenu_RepeatWait[];
extern u16 debugMinigameMenu_RepeatDir[];

extern u16 ContBtn[];
// 1 = up, 2 = down, 4 = left, 8 = right, 0x10 = A, 0x20 = B, 0x40 = Z, 0x80 = START.
extern u8 debugMinigameMenu_Button[];
extern s8 ContStkY[];

void Hu3DMotionCopy(s16, s16);
void debugMinigameMenu_PlayerSet(void);
void debugMinigameMenu_GroupShuffle(void);
void debugMinigameMenu_PadShuffle(void);

// state 1 = cannot be chosen. overlayID is the number of the minigame plus 1.
typedef struct DebugOverlayData {
    u8 state;
    u8 overlayID;
    u16 unk2;
    u32 ovl;
    u16 nameMes;
    char *name;
} DebugOverlayData;
typedef struct SelmenuSe {
               s16 seNo;
               s8 unk02;
               s8 vol;
} SelmenuSe;

DebugOverlayData debugMinigameMenu_OvlTbl[] = {
    { 0, 1, 2816, 0, 805, "01:SHINKEI SUIJYAKU" },
    { 0, 2, 2816, 1, 806, "02:ICHIKA BACHIKA" },
    { 0, 3, 2816, 2, 807, "03:SLOT MACHINE" },
    { 0, 4, 2816, 3, 808, "04:ANAHORI MARIO" },
    { 0, 5, 2816, 4, 809, "05:SUMOGRI MARIO" },
    { 0, 6, 3072, 5, 810, "06:NOKONOKO TAMATEBAKO" },
    { 1, 0, 2816, 1000, 100, "07:" },
    { 1, 7, 2816, 6, 811, "08:SAME GAME" },
    { 1, 0, 2816, 1000, 100, "09:PAKKUNFLOWER WO SUKUE" },
    { 0, 8, 2816, 7, 812, "10:BOMHEI WATASHI" },
    { 1, 9, 3072, 8, 813, "11:YOSI NO SHITAAWASE" },
    { 0, 10, 3072, 9, 814, "12:AMIDAKUJI" },
    { 0, 11, 3072, 10, 815, "13:LEADER WA DAREDA" },
    { 0, 12, 3072, 11, 816, "14:ISUTORI GAME" },
    { 0, 13, 3072, 12, 817, "15:MARIO NO JIKAHATSUDEN" },
    { 0, 14, 3072, 13, 818, "16:DIGITAL KATANUKI" },
    { 0, 15, 3072, 14, 819, "17:MARIO HYAKUMENSOU" },
    { 0, 16, 3072, 15, 820, "18:PAKKUNFLOWER TATAKI" },
    { 1, 0, 2816, 1000, 100, "19:HONOO NO KURIBO BOKUJYO" },
    { 1, 0, 2816, 1000, 100, "20:" },
    { 0, 17, 3072, 16, 821, "21:KOOPA NO KIMOCHI" },
    { 0, 18, 3072, 17, 822, "22:BOWLING GOGO" },
    { 0, 19, 2816, 18, 823, "23:HIPDROP" },
    { 0, 20, 3072, 19, 824, "24:KOOPA FUUSEN" },
    { 0, 21, 3072, 20, 825, "25:TEN COUNT COIN" },
    { 0, 22, 3072, 21, 826, "26:HAMMER COIN" },
    { 0, 23, 3072, 22, 827, "27:KUZURERU YUKA WO KAKENUKERO" },
    { 1, 0, 2816, 1000, 100, "28:BOUTAKATOBI DE JUMP" },
    { 0, 24, 3072, 23, 828, "29:BLOCKYAMANO OTAKARA SAGASHI" },
    { 0, 25, 3072, 24, 829, "30:PLATE WATARI" },
    { 0, 26, 3072, 25, 830, "31:BOUWATARI" },
    { 0, 27, 3072, 26, 831, "32:IROIRO KINOKO" },
    { 1, 0, 2816, 1000, 100, "33:" },
    { 1, 28, 2816, 1000, 832, "34:YOUGAN TANIZOKO OKKOTI" },
    { 0, 56, 3072, 27, 860, "35:HAMMERBROS ITEM NO TOU" },
    { 0, 29, 3072, 28, 833, "36:KOSODORO GAME" },
    { 0, 30, 2816, 29, 834, "37:SLIDER RACE" },
    { 0, 31, 3072, 30, 835, "38:NOKKARE BALL" },
    { 0, 32, 3072, 31, 836, "39:TSUNAWATARI DE DANGEROUS" },
    { 0, 33, 3072, 32, 837, "40:NOKONOKO POLE" },
    { 0, 34, 3072, 33, 838, "41:NOKONOKO KOROKORO" },
    { 0, 35, 2816, 34, 839, "42:PUKAPUKA ISLAND" },
    { 0, 36, 3072, 35, 840, "43:CRANE GAME" },
    { 1, 0, 2816, 1000, 861, "44:BUMGEE JUMP" },
    { 1, 0, 2816, 1000, 100, "45:" },
    { 1, 37, 2816, 1000, 841, "46:CHIE NO HIMO" },
    { 0, 55, 2816, 36, 859, "47:HAPPY FLOWER" },
    { 1, 0, 2816, 1000, 100, "48:OTAKARA KIBAKO" },
    { 1, 0, 2816, 1000, 100, "49:HUWAHUWA BALOON" },
    { 0, 38, 3072, 37, 842, "50:THROTTLE RACING" },
    { 0, 39, 3072, 38, 843, "51:MARIO ORCHESTRA" },
    { 0, 40, 3072, 39, 844, "52:MUKADE GOGO" },
    { 0, 41, 3072, 40, 845, "53:SENCHOUSAN NO MEIREIDESU" },
    { 1, 0, 2816, 1000, 100, "54:PK SOCCER" },
    { 0, 42, 3072, 41, 846, "55:LIMBO DANCE" },
    { 0, 43, 3072, 42, 847, "56:BOMHEI BASKET" },
    { 0, 44, 3072, 43, 848, "57:ITEM FISHING" },
    { 0, 45, 3072, 44, 849, "58:MINI SOCCER" },
    { 0, 46, 3072, 45, 850, "59:OTAKARA TOUCHDOWN" },
    { 0, 47, 3072, 46, 851, "60:NAWANAWA PYONPYON" },
    { 0, 28, 2816, 52, 832, "61:HASHIRE! NOKKARE BALL" },
    { 0, 37, 2816, 52, 841, "62:ISOGE! NOKKARE BALL" },
    { 1, 0, 2816, 1000, 100, "63:BOMBER MARIO" },
    { 0, 48, 3072, 47, 852, "64:TRUCK RACE" },
    { 1, 49, 2816, 1000, 853, "65:TOUR DE MARIO" },
    { 0, 50, 3072, 48, 854, "66:MARIO BLUE" },
    { 0, 51, 3072, 49, 855, "67:JURASIC PAKKUN" },
    { 0, 52, 3072, 50, 856, "68:TSUNAHIKI DE DANGEROUS" },
    { 0, 53, 3072, 51, 857, "69:MARIO BOAT" },
    { 0, 54, 2816, 52, 858, "70:SUSUME! NOKKARE BALL" },
    { 0, 0, 3072, 105, 100, "71:KINOKO DANI" },
    { 0, 0, 3072, 54, 100, "72:MB01" },
    { 0, 0, 3072, 55, 100, "73:MB02" },
    { 0, 0, 3072, 56, 100, "74:MB03" },
    { 0, 0, 3072, 57, 100, "75:MB04" },
    { 0, 0, 3072, 58, 100, "76:MB05" },
    { 0, 0, 3072, 59, 100, "77:MB06" },
    { 0, 0, 3072, 60, 100, "78:MB07" },
    { 0, 0, 3072, 61, 100, "79:MB08" },
    { 0, 0, 3072, 99, 100, "80:STAFFROLL" },
    { 0, 0, 3072, 112, 100, "81@MOTION CHECK" },
    { 0, 0, 3072, 98, 100, "82:MB OPENING" },
    { 0, 0, 3072, 65, 100, "83:MB ENDING" },
    { 0, 0, 3072, 111, 100, "84:INST" },
    { 0, 0, 2816, 123, 100, "85:RESULT" },
    { 0, 0, 2816, 127, 100, "86:TRIAL MODE" },
    { 0, 0, 2816, 120, 100, "87:MQOPEN" },
    { 0, 0, 2816, 113, 100, "88:MQ00" },
    { 1, 0, 2816, 1000, 100, "89:" },
    { 0, 0, 3072, 122, 100, "90*RANDOM PLAY" }
};

// The first four values are the groups of the players for each entry of OvlTbl.
u8 debugMinigameMenu_GroupTbl[][16] = {
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 2, 3, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 0, 5, 0, 5, 0, 5, 0, 5 }
};

SelmenuSe debugMinigameMenu_SeTbl[] = {
    { 245, 0, 120 },
    { 246, 0, 106 },
    { 247, 0, 110 },
    { 248, 0, 114 },
    { 302, 0, 123 }
};

// Colors for entries that can and cannot be chosen, normal and under the cursor.
u16 debugMinigameMenu_ColorTbl[2][2] = { { 5, 13 }, { 4, 12 } };

DebugOption debugMinigameMenu_OptionTbl[] = {
    { { 1, 3, 11, 0 }, 1000, 0, ">PLAYER%d" },
    { { 0, 4, 12, 0 }, 1000, 0, "PAD%d:%s" },
    { { 0, 4, 12, 0 }, 1000, 0, "GRP :%d" },
    { { 0, 4, 12, 0 }, 1000, 0, "DIF :%s" },
    { { 0, 4, 12, 0 }, 1000, 0, "COIN:%d" },
    { { 0, 4, 12, 0 }, 1000, 0, "PADN:%d" }
};

char *debugMinigameMenu_ComNameTbl[] = { "HUMAN", "COM" };

char *debugMinigameMenu_LevelNameTbl[] = { "EASY", "NORMAL", "HARD", "VERYHARD" };

char *debugMinigameMenu_CharNameTbl[] = { "MARIO", "LUIGI", "PEACH", "YOSI", "WARIO", "DONKEY" };

char *debugMinigameMenu_ModeNameTbl[] = { "GAME", "BOARD", "QUEST" };
u8 debugMinigameMenu_CharSelF = 0;
s32 debugMinigameMenu_TitleRise = 0;
s32 debugMinigameMenu_StarNum = 0;
s32 debugMinigameMenu_StarWait = 1;

unsigned int strlen(const char *s);
void debugMinigameMenu_TitleMain(void);
void debugMinigameMenu_SetDefaultGroups(void);
void debugMinigameMenu_MoveCategory(s32);
void debugMinigameMenu_OptionMain(omObjData *obj);
void debugMinigameMenu_SaveClearMain(omObjData *obj);
void debugMinigameMenu_DrawShadowText(u16 arg0, u16 arg1, s32 arg2, u16 arg3, u16 arg4);
void debugMinigameMenu_CharSelInit(omObjData* arg0);
void debugMinigameMenu_PlaySound(u16 index);
void debugMinigameMenu_MoveGameCursor(s16 step);
void debugMinigameMenu_UpdateGameList(omObjData *obj);
void GWCommonInit(void);

void espSpeedSet(u16 spriteId, f32 speed);
void espColorSet(u16 spriteId, s32 r, s32 g, s32 b);
u8 espAttrGet(u16 spriteId);
void espKill(u16 spriteId);

void HuAudFXVolSet(s16 index, s8 val);
// Last row of each page, -1 = the page is empty.
extern s16 debugMinigameMenu_PageRow[9];

typedef struct PlayerGroup {
    u8 group;
    char unk_01[0x2F];
} PlayerGroup;

// Sets up the menu. After a minigame the won coins are added first.
void debugMinigameMenu_OvlEntry(void) {
    omObjData *obj;
    s32 i;
    u16 sprite;
    

    debugMinigameMenu_ExitF = 0;
          if (omOvlPrev < 0x47) {
        for (i = 0; i < 4; i++) {
            GwPlayer[i].coins += GwPlayer[i].coins_mg;
            if (GwPlayer[i].coins >= 1000) {
                GwPlayer[i].coins = 999;
            }
            if (GwPlayer[i].coins < 0) {
                GwPlayer[i].coins = 0;
            }
            GwPlayer[i].coins_mg = 0;
        }
    }
    omInitObjMan(50, 0);
    debugMinigameMenu_CameraSet(2300.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0x60, 0x60, 0x10);
    HmfLightDirSet(1, 100.0f, -100.0f, 100.0f);
    omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omAddObj(0, 0, 0, -1, (process_func)debugMinigameMenu_PadMain);
    omAddObj(1, 0, 0, -1, debugMinigameMenu_MenuInit);
    omMakeGroup(0, 0x20);
    obj = omAddObj(10, 1, 0x50, -1, NULL);
    for (i = 0; i < 6; i++) {
        debugMinigameMenu_CharModel[i] = LoadFormFile(CharFileNoTbl[i].motionDir | CharFileNoTbl[i].model[0], 0x69D);
        HmfModelData[debugMinigameMenu_CharModel[i]].motionAttr |= 2;
        MotionRead(obj, 0, CharFileNoTbl[i].motionDir);
        debugMinigameMenu_CharWaitMot[i] = obj->motion[0];
        MotionRead(obj, 15, CharFileNoTbl[i].motionDir | 0xF);
        debugMinigameMenu_CharOkMot[i] = obj->motion[15];
    }
    omDelObj(obj);
    for (i = 0; i < 4; i++) {
        debugMinigameMenu_StickYOld[i] = 0;
        debugMinigameMenu_StickXOld[i] = 0;
    }
    debugMinigameMenu_BackAnim = InitSprite(0x8000E);
    espFilePaletteScale(debugMinigameMenu_BackAnim, 0.3f, 0.3f, 0.3f);
    for (i = 0; i < 35; i++) {
        sprite = InitEspriteSlot(debugMinigameMenu_BackAnim, i % 6, 1);
        ShowBasicSprite(sprite);
        espPriSet(sprite, 0xFFFF);
        espAttrSet(sprite, 0x4000);
        espTPLvlSet(sprite, 0xFF);
        SetBasicSpritePos(sprite, (i % 7) * 48, (i / 7) * 48);
    }
    debugMinigameMenu_CursorAnim = InitSprite(0x21);
    debugMinigameMenu_CursorSprite = InitEspriteSlot(debugMinigameMenu_CursorAnim, 0, 1);
    ShowBasicSprite(debugMinigameMenu_CursorSprite);
    SetBasicSpritePos(debugMinigameMenu_CursorSprite, 0x80, 0x80);
    SetBasicSpriteSize(debugMinigameMenu_CursorSprite, 0.25f, 0.25f);
    for (i = 0; i < 40; i++) {
        debugMinigameMenu_StarSprite[i] = -1;
    }
    debugMinigameMenu_StarAnim = InitSprite(0x2A);
    for (i = 0; i < 4; i++) {
        debugMinigameMenu_RepeatTime[i] = 0;
        debugMinigameMenu_RepeatWait[i] = 0;
        debugMinigameMenu_RepeatDir[i] = 0;
    }
    SetFadeInTypeAndTime(0xFF, 16);
    PlayMusic((s16)((rand8() & 7)) + 8);
}

void debugMinigameMenu_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 centerX, f32 centerY, f32 centerZ) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = centerX;
    Center.y = centerY;
    Center.z = centerZ;
}

// Reads the controllers into Button, with a repeat for the directions. L and R together leave the menu.
void debugMinigameMenu_PadMain(void) {
    s32 i;
    s32 stickAbs;
    s8 stickX;
    s8 stickY;

    for (i = 0; i < gNumOfControllers; i++) {
        debugMinigameMenu_Button[i] = 0;
        if (WipeStatGet() == 1) {
            continue;
        }
        stickX = ContStkX[i];
        stickY = ContStkY[i];
        if (ContBtnTrg[i] & (0x0800 | 0x0008)) {
            debugMinigameMenu_Button[i] |= 1;
        }
        if (ContBtnTrg[i] & (0x0400 | 0x0004)) {
            debugMinigameMenu_Button[i] |= 2;
        }
        if (ContBtnTrg[i] & (0x0200 | 0x0002)) {
            debugMinigameMenu_Button[i] |= 4;
        }
        if (ContBtnTrg[i] & (0x0100 | 0x0001)) {
            debugMinigameMenu_Button[i] |= 8;
        }
        if (stickY < -10) {
            stickAbs = debugMinigameMenu_StickYOld[i];
            if (stickAbs < 0) {
                stickAbs = -stickAbs;
            }
            if (stickAbs < 10) {
                debugMinigameMenu_Button[i] |= 2;
            }
        }
        if (stickY > 10) {
            stickAbs = debugMinigameMenu_StickYOld[i];
            if (stickAbs < 0) {
                stickAbs = -stickAbs;
            }
            if (stickAbs < 10) {
                debugMinigameMenu_Button[i] |= 1;
            }
        }
        if (stickX < -10) {
            stickAbs = debugMinigameMenu_StickXOld[i];
            if (stickAbs < 0) {
                stickAbs = -stickAbs;
            }
            if (stickAbs < 10) {
                debugMinigameMenu_Button[i] |= 4;
            }
        }
        if (stickX > 10) {
            stickAbs = debugMinigameMenu_StickXOld[i];
            if (stickAbs < 0) {
                stickAbs = -stickAbs;
            }
            if (stickAbs < 10) {
                debugMinigameMenu_Button[i] |= 8;
            }
        }
        debugMinigameMenu_StickXOld[i] = stickX;
        debugMinigameMenu_StickYOld[i] = stickY;
        if (ContBtnTrg[i] & 0x2000) {
            debugMinigameMenu_Button[i] |= 0x40;
        }
        if ((ContBtn[i] & (0x0800 | 0x0008)) || stickY > 10) {
            if (debugMinigameMenu_RepeatDir[i] & 1) {
                debugMinigameMenu_RepeatTime[i]++;
                if (debugMinigameMenu_RepeatTime[i] >= 16) {
                    debugMinigameMenu_RepeatTime[i] = 15;
                }
            } else {
                debugMinigameMenu_RepeatTime[i] = 0;
            }
            if (debugMinigameMenu_RepeatDir[i] != 1) {
                debugMinigameMenu_RepeatWait[i] = 0;
                debugMinigameMenu_RepeatTime[i] = 0;
            }
            debugMinigameMenu_RepeatDir[i] = 1;
            if (debugMinigameMenu_RepeatTime[i] == 15) {
                if (debugMinigameMenu_RepeatWait[i] == 0) {
                    debugMinigameMenu_Button[i] |= 1;
                    debugMinigameMenu_RepeatWait[i] = 2;
                } else {
                    debugMinigameMenu_RepeatWait[i]--;
                }
            }
        } else if ((ContBtn[i] & (0x0400 | 0x0004)) || stickY < -10) {
            if (debugMinigameMenu_RepeatDir[i] & 2) {
                debugMinigameMenu_RepeatTime[i]++;
                if (debugMinigameMenu_RepeatTime[i] >= 16) {
                    debugMinigameMenu_RepeatTime[i] = 15;
                }
            } else {
                debugMinigameMenu_RepeatTime[i] = 0;
            }
            if (debugMinigameMenu_RepeatDir[i] != 2) {
                debugMinigameMenu_RepeatWait[i] = 0;
                debugMinigameMenu_RepeatTime[i] = 0;
            }
            debugMinigameMenu_RepeatDir[i] = 2;
            if (debugMinigameMenu_RepeatTime[i] == 15) {
                if (debugMinigameMenu_RepeatWait[i] == 0) {
                    debugMinigameMenu_Button[i] |= 2;
                    debugMinigameMenu_RepeatWait[i] = 2;
                } else {
                    debugMinigameMenu_RepeatWait[i]--;
                }
            }
        } else if ((ContBtn[i] & (0x0200 | 0x0002)) || stickX < -10) {
            if (debugMinigameMenu_RepeatDir[i] & 4) {
                debugMinigameMenu_RepeatTime[i]++;
                if (debugMinigameMenu_RepeatTime[i] >= 16) {
                    debugMinigameMenu_RepeatTime[i] = 15;
                }
            } else {
                debugMinigameMenu_RepeatTime[i] = 0;
            }
            if (debugMinigameMenu_RepeatDir[i] != 4) {
                debugMinigameMenu_RepeatWait[i] = 0;
                debugMinigameMenu_RepeatTime[i] = 0;
            }
            debugMinigameMenu_RepeatDir[i] = 4;
            if (debugMinigameMenu_RepeatTime[i] == 15) {
                if (debugMinigameMenu_RepeatWait[i] == 0) {
                    debugMinigameMenu_Button[i] |= 4;
                    debugMinigameMenu_RepeatWait[i] = 2;
                } else {
                    debugMinigameMenu_RepeatWait[i]--;
                }
            }
        } else if ((ContBtn[i] & (0x0100 | 0x0001)) || stickX > 10) {
            if (debugMinigameMenu_RepeatDir[i] & 8) {
                debugMinigameMenu_RepeatTime[i]++;
                if (debugMinigameMenu_RepeatTime[i] >= 16) {
                    debugMinigameMenu_RepeatTime[i] = 15;
                }
            } else {
                debugMinigameMenu_RepeatTime[i] = 0;
            }
            if (debugMinigameMenu_RepeatDir[i] != 8) {
                debugMinigameMenu_RepeatWait[i] = 0;
                debugMinigameMenu_RepeatTime[i] = 0;
            }
            debugMinigameMenu_RepeatDir[i] = 8;
            if (debugMinigameMenu_RepeatTime[i] == 15) {
                if (debugMinigameMenu_RepeatWait[i] == 0) {
                    debugMinigameMenu_Button[i] |= 8;
                    debugMinigameMenu_RepeatWait[i] = 2;
                } else {
                    debugMinigameMenu_RepeatWait[i]--;
                }
            }
        } else {
            debugMinigameMenu_RepeatTime[i] = 0;
        }
        if (ContBtnTrg[i] & 0x8000) {
            debugMinigameMenu_Button[i] |= 0x10;
        }
        if (ContBtnTrg[i] & 0x4000) {
            debugMinigameMenu_Button[i] |= 0x20;
        }
        if (ContBtnTrg[i] & 0x1000) {
            debugMinigameMenu_Button[i] |= 0x80;
        }
        if ((ContBtn[i] & (0x0020 | 0x0010)) == (0x0020 | 0x0010)) {
            omOvlReturnEx(0);
            return;
        }
    }
}

// Sets the start values of the test menu.
void debugMinigameMenu_MenuInit(omObjData *obj) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        debugMinigameMenu_CharUsedF[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[i].character = i;
        debugMinigameMenu_CharUnused[i] = i;
        debugMinigameMenu_CharOkF[i] = 0;
        debugMinigameMenu_CharRotY[i] = 0.0f;
    }
    for (i = 0; i < gNumOfControllers; i++) {
        debugMinigameMenu_CharUsedF[i] = 1;
    }
    debugMinigameMenu_Page = -1;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 10; j++) {
            if (debugMinigameMenu_OvlTbl[i * 10 + j].state != 1) {
                break;
            }
        }
        if (j == 10) {
            debugMinigameMenu_PageRow[i] = -1;
        } else {
            debugMinigameMenu_PageRow[i] = j;
        }
    }
    debugMinigameMenu_MoveCategory(1);
    if (omDbgMgOvl != -1) {
        for (i = 0; i < 90; i++) {
            if (debugMinigameMenu_OvlTbl[i].ovl == omDbgMgOvl) {
                debugMinigameMenu_Page = i / 10;
                debugMinigameMenu_Row = i % 10;
                debugMinigameMenu_PageRow[debugMinigameMenu_Page] = debugMinigameMenu_Row;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        debugMinigameMenu_Players[i] = GwPlayer[i];
    }
    debugMinigameMenu_SetDefaultGroups();
    obj->func_ptr = debugMinigameMenu_UpdateGameList;
}

// Draws one page of the list and reads the buttons.
void debugMinigameMenu_UpdateGameList(omObjData *obj) {
    u16 *colors;
    DebugOverlayData *ovl;
    s32 i;
    s32 x;

    rand8();
    ovl = &debugMinigameMenu_OvlTbl[debugMinigameMenu_Page * 10];
    for (i = 0; i < 10; i++, ovl++) {
        sprintf(pfStrBuf, ovl->name);
        x = strlen(pfStrBuf); // Unused in the game: the length
        x = 0x40;
        colors = (debugMinigameMenu_OvlTbl[(debugMinigameMenu_Page * 10) + i].state == 0) ? debugMinigameMenu_ColorTbl[0] : debugMinigameMenu_ColorTbl[1];
        if (debugMinigameMenu_Row == i) {
            debugMinigameMenu_DrawShadowText(x, (i + 0xA) * 9, pfStrBuf, colors[1], colors[0]);
        } else {
            debugMinigameMenu_DrawShadowText(x, (i + 0xA) * 9, pfStrBuf, colors[0], 0);
        }
    }

    sprintf(pfStrBuf, "PAGE:%d/%d", debugMinigameMenu_Page + 1, 9);
    debugMinigameMenu_DrawShadowText(0x80, 0x40, pfStrBuf, 0xF, 7);
    sprintf(pfStrBuf, "MODE:%s", debugMinigameMenu_ModeNameTbl[omDbgMgMode]);
    debugMinigameMenu_DrawShadowText(0x80, 0x48, pfStrBuf, 0xE, 6);
    SetBasicSpritePos(debugMinigameMenu_CursorSprite, 0x3C, (((debugMinigameMenu_Row + 0xB) * 9) - 1));
    for (i = 0; i < gNumOfControllers; i++) {
        {
            if ((debugMinigameMenu_Button[i] & (0x10 | 0x80)) && (debugMinigameMenu_OvlTbl[(debugMinigameMenu_Page * 10) + debugMinigameMenu_Row].state == 0)) {
                if (debugMinigameMenu_CharSelF == 0) {
                    omAddObj(2, 0, 0, -1, debugMinigameMenu_CharSelInit);
                    debugMinigameMenu_CharSelF = 1;
                    espDispOff(debugMinigameMenu_CursorSprite);
                    obj->func_ptr = debugMinigameMenu_TitleMain;
                    debugMinigameMenu_PlaySound(1);
                }
            } else {
                if (debugMinigameMenu_Button[i] & 1) {
                    debugMinigameMenu_MoveGameCursor(-1);
                    debugMinigameMenu_SetDefaultGroups();
                    debugMinigameMenu_PlaySound(0);
                } else if (debugMinigameMenu_Button[i] & 2) {
                    debugMinigameMenu_MoveGameCursor(1);
                    debugMinigameMenu_SetDefaultGroups();
                    debugMinigameMenu_PlaySound(0);
                } else {
                    if (debugMinigameMenu_Button[i] & 4) {
                        debugMinigameMenu_MoveCategory(-1);
                        debugMinigameMenu_SetDefaultGroups();
                        debugMinigameMenu_PlaySound(4);
                    } else if (debugMinigameMenu_Button[i] & 8) {
                        debugMinigameMenu_MoveCategory(1);
                        debugMinigameMenu_SetDefaultGroups();
                        debugMinigameMenu_PlaySound(4);
                    } else {
                        if (debugMinigameMenu_Button[i] & 0x40) {
                            debugMinigameMenu_OptionRow = 0;
                            debugMinigameMenu_OptionPlayer = 0;
                            debugMinigameMenu_OptionEditF = 0;
                            obj->func_ptr = debugMinigameMenu_OptionMain;
                        } else if (ContBtnTrg[i] & 0x0010) {
                            if (++omDbgMgMode >= 3) {
                                omDbgMgMode = 0;
                            }
                        } else {
                            if (debugMinigameMenu_Button[i] & 0x20) {
                                espDispOff(debugMinigameMenu_CursorSprite);
                                obj->func_ptr = debugMinigameMenu_SaveClearMain;
                            }
                        }
                    }
                }
            }
        }
    }
}

// Asks whether the saved data should be cleared.
void debugMinigameMenu_SaveClearMain(omObjData *obj) {
    s32 i;

    rand8();
    sprintf(pfStrBuf, "SAVE DATA CLEAR?");
    debugMinigameMenu_DrawShadowText(96, 88, pfStrBuf, 14, 6);
    sprintf(pfStrBuf, "A: OK");
    debugMinigameMenu_DrawShadowText(112, 104, pfStrBuf, 13, 5);
    sprintf(pfStrBuf, "B: NO");
    debugMinigameMenu_DrawShadowText(112, 112, pfStrBuf, 13, 5);
    for (i = 0; i < gNumOfControllers; i++) {
        if (debugMinigameMenu_Button[i] & 0x20) {
            ShowBasicSprite(debugMinigameMenu_CursorSprite);
            obj->func_ptr = debugMinigameMenu_UpdateGameList;
        } else if (debugMinigameMenu_Button[i] & 0x10) {
            GWCommonInit();
            MBSaveCommonWrite();
            ShowBasicSprite(debugMinigameMenu_CursorSprite);
            GameWorkInit();
            MBSaveGwCommonWrite();
            MBSaveBoardWrite();
            for (i = 0; i < 4; i++) {
                debugMinigameMenu_Players[i] = GwPlayer[i];
            }
            debugMinigameMenu_SetDefaultGroups();
            obj->func_ptr = debugMinigameMenu_UpdateGameList;
        }
    }
}

// Options of the four players.
void debugMinigameMenu_OptionMain(omObjData *obj) {
    DebugOption *option;
    u16 *colors;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 row;
    s32 lineNo;

    rand8();
    sprintf(pfStrBuf, "* OPTION *");
    debugMinigameMenu_DrawShadowText(0x70, 0x40, (s32) pfStrBuf, 0xF, 7);
    for (i = 0; i < 4; i++) {
        option = debugMinigameMenu_OptionTbl;
        for (j = 0; j < 6; j++, option++) {
            x = (i % 2) * 144 + 40;
            row = (i / 2) * 7;
            lineNo = j + 12;
            y = (row + lineNo) * 8;
            switch (j) {
                case 0:
                    sprintf(pfStrBuf, option->format, i);
                    break;
                case 1:
                    sprintf(pfStrBuf, option->format, debugMinigameMenu_Players[i].port, debugMinigameMenu_ComNameTbl[debugMinigameMenu_Players[i].flags & 1]);
                    break;
                case 2:
                    sprintf(pfStrBuf, option->format, debugMinigameMenu_Players[i].group);
                    break;
                case 3:
                    sprintf(pfStrBuf, option->format, debugMinigameMenu_LevelNameTbl[debugMinigameMenu_Players[i].cpu_difficulty]);
                    break;
                case 4:
                    sprintf(pfStrBuf, option->format, debugMinigameMenu_Players[i].coins);
                    break;
                case 5:
                    sprintf(pfStrBuf, option->format, debugMinigameMenu_Players[i].port);
                    break;
            }
            switch (debugMinigameMenu_OptionEditF) {
                case 0:
                    if (j == 0) {
                        colors = debugMinigameMenu_ColorTbl[0];
                        if (i == debugMinigameMenu_OptionPlayer) {
                            debugMinigameMenu_DrawShadowText(x, y, (s32) pfStrBuf, colors[1], colors[0]);
                        } else {
                            debugMinigameMenu_DrawShadowText(x, y, (s32) pfStrBuf, colors[0], 0);
                        }
                    } else {
                        debugMinigameMenu_DrawShadowText(x, y, (s32) pfStrBuf, debugMinigameMenu_ColorTbl[1][0], 0);
                    }
                    break;
                case 1:
                    if (i == debugMinigameMenu_OptionPlayer) {
                        colors = debugMinigameMenu_ColorTbl[0];
                        if (j == debugMinigameMenu_OptionRow) {
                            debugMinigameMenu_DrawShadowText(x, y, (s32) pfStrBuf, colors[1], colors[0]);
                        } else {
                            debugMinigameMenu_DrawShadowText(x, y, (s32) pfStrBuf, colors[0], 0);
                        }
                    } else {
                        debugMinigameMenu_DrawShadowText(x, y, (s32) pfStrBuf, debugMinigameMenu_ColorTbl[1][0], 0);
                    }
                    break;
            }
        }
    }
    for (i = 0; i < gNumOfControllers; i++) {
        if (debugMinigameMenu_Button[i] & 0x40) {
            obj->func_ptr = debugMinigameMenu_UpdateGameList;
            return;
        }
    }
    for (i = 0; i < gNumOfControllers; i++) {
        switch (debugMinigameMenu_OptionEditF) {
            case 0:
                if (debugMinigameMenu_Button[i] & 0xC) {
                    debugMinigameMenu_OptionPlayer ^= 1;
                } else if (debugMinigameMenu_Button[i] & 3) {
                    debugMinigameMenu_OptionPlayer ^= 2;
                }
                if (debugMinigameMenu_Button[i] & 0x20) {
                    obj->func_ptr = debugMinigameMenu_UpdateGameList;
                    return;
                }
                if (debugMinigameMenu_Button[i] & 0x10) {
                    debugMinigameMenu_OptionEditF = 1;
                    return;
                }
                if (debugMinigameMenu_Button[i] & 0x80) {
                    debugMinigameMenu_GroupShuffle();
                    debugMinigameMenu_PadShuffle();
                }
                break;
            case 1:
                if (debugMinigameMenu_Button[i] & 1) {
                    if (--debugMinigameMenu_OptionRow < 0) {
                        debugMinigameMenu_OptionRow = 5;
                    }
                } else if (debugMinigameMenu_Button[i] & 2) {
                    if (++debugMinigameMenu_OptionRow > 5) {
                        debugMinigameMenu_OptionRow = 0;
                    }
                }
                if (debugMinigameMenu_Button[i] & 8) {
                    switch (debugMinigameMenu_OptionRow) {
                        case 0:
                            break;
                        case 1:
                            debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].flags ^= 1;
                            break;
                        case 2:
                            if (++debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].group > 3) {
                                debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].group = 0;
                            }
                            break;
                        case 3:
                            if (++debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].cpu_difficulty > 3) {
                                debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].cpu_difficulty = 0;
                            }
                            break;
                        case 4:
                            if (++debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].coins > 999) {
                                debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].coins = 0;
                            }
                            break;
                        case 5:
                            if (++debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].port == 4) {
                                debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].port = 0;
                            }
                            break;
                    }
                } else if (debugMinigameMenu_Button[i] & 4) {
                    switch (debugMinigameMenu_OptionRow) {
                        case 0:
                            break;
                        case 1:
                            debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].flags ^= 1;
                            break;
                        case 2:
                            if (debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].group == 0) {
                                debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].group = 3;
                            } else {
                                debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].group--;
                            }
                            break;
                        case 3:
                            if (debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].cpu_difficulty == 0) {
                                debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].cpu_difficulty = 3;
                            } else {
                                debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].cpu_difficulty--;
                            }
                            break;
                        case 4:
                            if (--debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].coins < 0) {
                                debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].coins = 999;
                            }
                            break;
                        case 5:
                            if (--debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].port == 0xFF) {
                                debugMinigameMenu_Players[debugMinigameMenu_OptionPlayer].port = 3;
                            }
                            break;
                    }
                } else if (debugMinigameMenu_Button[i] & 0x30) {
                    debugMinigameMenu_OptionEditF = 0;
                    debugMinigameMenu_OptionRow = 0;
                    return;
                } else if (debugMinigameMenu_Button[i] & 0x80) {
                    switch (debugMinigameMenu_OptionRow) {
                        case 2:
                            debugMinigameMenu_GroupShuffle();
                            break;
                        case 5:
                            debugMinigameMenu_PadShuffle();
                            break;
                    }
                }
                break;
        }
    }
    x = (debugMinigameMenu_OptionPlayer % 2) * 144;
    y = (debugMinigameMenu_OptionPlayer / 2) * 7;
    lineNo = debugMinigameMenu_OptionRow + 12;
    y += lineNo;
    y++;
    SetBasicSpritePos(debugMinigameMenu_CursorSprite, x + 36, y * 8);
}

// The chosen name rises and leaves stars behind.
void debugMinigameMenu_TitleMain(void) {
    s32 i;
    s32 y;
    u32 x;
    s32 titleY;
    s32 trail2;
    s32 trail1;

    trail1 = 12;
    trail2 = 6;
    // The do { } while (0) does nothing; without it trail2 is 6 in the sums below. Overlay 00 has the same.
    do {
        rand8();
    } while (0);
    sprintf(pfStrBuf, debugMinigameMenu_OvlTbl[debugMinigameMenu_Page * 10 + debugMinigameMenu_Row].name);
    x = (320 - strlen(pfStrBuf) * 8) / 2;
    y = (debugMinigameMenu_Row + 10) * 9;
    if (y - debugMinigameMenu_TitleRise > 48) {
        if (--debugMinigameMenu_StarWait == 0) {
            debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum] = InitEspriteSlot(debugMinigameMenu_StarAnim, 0, 1);
            espAttrSet((u16)debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], 0x4000);
            espPriSet(debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], 0x8000);
            SetBasicSpriteSize(debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], 0.75f, 0.75f);
            espSpeedSet(debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], 8.0f);
            SetBasicSpritePos((u16)debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], x, y - debugMinigameMenu_TitleRise + trail2 + 8);
            espColorSet(debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], 0xFF, 0xFF, 0xBE);
            debugMinigameMenu_StarNum++;
            debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum] = InitEspriteSlot(debugMinigameMenu_StarAnim, 0, 1);
            espAttrSet((u16)debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], 0x4000);
            espPriSet(debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], 0x8000);
            SetBasicSpriteSize(debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], 0.75f, 0.75f);
            espSpeedSet(debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], 8.0f);
            SetBasicSpritePos((u16)debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], x + strlen(debugMinigameMenu_OvlTbl[debugMinigameMenu_Page * 10 + debugMinigameMenu_Row].name) * 8, y - debugMinigameMenu_TitleRise + trail2 + 8);
            espColorSet(debugMinigameMenu_StarSprite[debugMinigameMenu_StarNum], 0xFF, 0xFF, 0xBE);
            debugMinigameMenu_StarNum++;
            debugMinigameMenu_StarWait = 4;
        }
        debugMinigameMenu_TitleRise += 4;
        titleY = y - debugMinigameMenu_TitleRise;
        if (titleY + trail1 > y) {
            trail1 = titleY + trail1 - y;
        }
        titleY = y - debugMinigameMenu_TitleRise;
        if (titleY + trail2 > y) {
            trail2 = titleY + trail2 - y;
        }
        fontcolor = 9;
        print8(x, y - debugMinigameMenu_TitleRise + trail1, pfStrBuf);
        fontcolor = 13;
        print8(x, y - debugMinigameMenu_TitleRise + trail2, pfStrBuf);
    }
    for (i = 0; i < debugMinigameMenu_StarNum; i++) {
        if (debugMinigameMenu_StarSprite[i] != -1 && (espAttrGet(debugMinigameMenu_StarSprite[i]) & 6)) {
            espKill(debugMinigameMenu_StarSprite[i]);
            debugMinigameMenu_StarSprite[i] = -1;
        }
    }
    x = (320 - strlen(pfStrBuf) * 8) / 2;
    fontcolor = 7;
    print8(x + 1, y + 1 - debugMinigameMenu_TitleRise, pfStrBuf);
    fontcolor = 15;
    print8(x, y - debugMinigameMenu_TitleRise, pfStrBuf);
}

void debugMinigameMenu_CharSelInit(omObjData* obj) {
    obj->func_ptr = &debugMinigameMenu_CharSelMain;
}

// Every player chooses a character, then the overlay starts. Holding L shows the instructions first.
void debugMinigameMenu_CharSelMain(void) {
    u8 freeChar[6];
    s32 ovl;
    s32 okNum;
    u16 color;
    s32 i;
    s32 j;
    u8 playerNo;
    u8 freeNum;
    u8 no;
    s32 charNo;

    okNum = 0;
    if (debugMinigameMenu_ExitF == 1) {
        if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(40);
            debugMinigameMenu_PlayerSet();
            GwSystem.mgNo = debugMinigameMenu_OvlTbl[debugMinigameMenu_Page * 10 + debugMinigameMenu_Row].overlayID - 1;
            if ((omDbgMgMode == 0) | (omDbgMgMode == 2)) {
                if (omDbgMgMode == 0) {
                    ClearBoardFeatureFlag(FLAG_ISLAND);
                } else {
                    SetBoardFeatureFlag(FLAG_ISLAND);
                }
                if (D_800F370E == 0) {
                    omOvlCallEx(debugMinigameMenu_OvlTbl[debugMinigameMenu_Page * 10 + debugMinigameMenu_Row].ovl, 0, 0x94);
                } else {
                    ovl = debugMinigameMenu_OvlTbl[debugMinigameMenu_Page * 10 + debugMinigameMenu_Row].ovl;
                    if ((ovl == 0x7A) | (ovl == 0x7E)) {
                        omOvlCallEx(ovl, 0, 0x94);
                    } else {
                        omOvlCallEx(0x6F, 0, 0x84);
                    }
                }
            } else if (omDbgMgMode == 1) {
                ClearBoardFeatureFlag(FLAG_ISLAND);
                omOvlCallEx(debugMinigameMenu_OvlTbl[debugMinigameMenu_Page * 10 + debugMinigameMenu_Row].ovl, 0, 0x92);
            }
        }
        return;
    }
    for (i = 0; i < gNumOfControllers; i++) {
        okNum += debugMinigameMenu_CharOkF[i] == 1;
    }
    if (okNum == gNumOfControllers) {
        for (playerNo = gNumOfControllers; playerNo < 4; playerNo++) {
            freeNum = 0;
            for (i = 0; i < 6; i++) {
                freeChar[i] = 0;
            }
            for (i = 0; i < 6; i++) {
                if (debugMinigameMenu_CharUsedF[i] == 0) {
                    freeChar[freeNum++] = i;
                }
            }
            if (freeNum == 1) {
                GwPlayer[playerNo].character = freeChar[0];
                debugMinigameMenu_CharUsedF[freeChar[0]] = 1;
            } else {
                no = rand8() % freeNum;
                GwPlayer[playerNo].character = freeChar[no];
                debugMinigameMenu_CharUsedF[freeChar[no]] = 1;
            }
        }
        InitFadeOut(0, 20);
        debugMinigameMenu_ExitF = 1;
        D_800F370E = 0;
        for (i = 0; i < gNumOfControllers; i++) {
            if (ContBtn[i] & 0x20) {
                D_800F370E = 1;
                break;
            }
        }
        return;
    }
    for (i = 0; i < gNumOfControllers; i++) {
        if (ContBtnTrg[i] & 0x1000) {
            for (j = 0; j < gNumOfControllers; j++) {
                debugMinigameMenu_Button[j] |= 0x10;
            }
        }
    }
    for (i = 0; i < gNumOfControllers; i++) {
        Hu3DModelAttrChange(debugMinigameMenu_CharModel[GwPlayer[i].character], 4, 0);
        Hu3DModelPosSet(debugMinigameMenu_CharModel[GwPlayer[i].character], i * 420 - 650.0f, -120.0f, 0.0f);
        Hu3DModelScaleSet(debugMinigameMenu_CharModel[GwPlayer[i].character], 2.0f, 2.0f, 2.0f);
        if (debugMinigameMenu_CharOkF[i] == 1) {
            debugMinigameMenu_CharRotY[i] = 0.0f;
        }
        Hu3DModelRotSet(debugMinigameMenu_CharModel[GwPlayer[i].character], 0.0f, debugMinigameMenu_CharRotY[i], 0.0f);
        debugMinigameMenu_CharRotY[i] += 1.0f;
        if (debugMinigameMenu_CharRotY[i] >= 360.0f) {
            debugMinigameMenu_CharRotY[i] -= 360.0f;
        }
        color = debugMinigameMenu_CharOkF[i] != 0 ? 15 : 12;
        sprintf(pfStrBuf, debugMinigameMenu_CharNameTbl[GwPlayer[i].character]);
        debugMinigameMenu_DrawShadowText(i * 56 + 56, 0x90, (s32) pfStrBuf, color, color - 8);
        if ((debugMinigameMenu_Button[i] & 0x10) && debugMinigameMenu_CharOkF[i] == 0) {
            debugMinigameMenu_CharOkF[i] = 1;
                Hu3DMotionCopy(debugMinigameMenu_CharModel[GwPlayer[i].character], debugMinigameMenu_CharOkMot[GwPlayer[i].character]);
                Hu3DMotionAttrChange(debugMinigameMenu_CharModel[GwPlayer[i].character], 1, 0);
                Hu3DMotionAttrChange(debugMinigameMenu_CharModel[GwPlayer[i].character], 2, 2);
                debugMinigameMenu_PlaySound(2);
        } else if ((debugMinigameMenu_Button[i] & 0x20) && debugMinigameMenu_CharOkF[i] == 1) {
            debugMinigameMenu_CharOkF[i] = 0;
                Hu3DMotionCopy(debugMinigameMenu_CharModel[GwPlayer[i].character], debugMinigameMenu_CharWaitMot[GwPlayer[i].character]);
                Hu3DMotionAttrChange(debugMinigameMenu_CharModel[GwPlayer[i].character], 1, 0);
                Hu3DMotionAttrChange(debugMinigameMenu_CharModel[GwPlayer[i].character], 2, 2);
                debugMinigameMenu_PlaySound(3);
        }
        if (debugMinigameMenu_CharOkF[i] == 0) {
            if (debugMinigameMenu_Button[i] & 4) {
                charNo = GwPlayer[i].character - 1;
                debugMinigameMenu_PlaySound(0);
                while (1) {
                    if (charNo < 0) {
                        charNo = 5;
                    }
                    if (debugMinigameMenu_CharUsedF[charNo] == 0) {
                        break;
                    }
                    charNo--;
                }
                    debugMinigameMenu_CharUsedF[GwPlayer[i].character] = 0;
                    Hu3DModelAttrChange(debugMinigameMenu_CharModel[GwPlayer[i].character], 4, 4);
                    GwPlayer[i].character = charNo;
                    debugMinigameMenu_CharUsedF[GwPlayer[i].character] = 1;
                    debugMinigameMenu_CharRotY[i] = 0.0f;
            } else if (debugMinigameMenu_Button[i] & 8) {
                charNo = GwPlayer[i].character + 1;
                debugMinigameMenu_PlaySound(0);
                while (1) {
                    charNo = charNo < 6 ? charNo : 0;
                    if (debugMinigameMenu_CharUsedF[charNo] == 0) {
                        break;
                    }
                    charNo++;
                }
                    debugMinigameMenu_CharUsedF[GwPlayer[i].character] = 0;
                    Hu3DModelAttrChange(debugMinigameMenu_CharModel[GwPlayer[i].character], 4, 4);
                    GwPlayer[i].character = charNo;
                    debugMinigameMenu_CharUsedF[GwPlayer[i].character] = 1;
                    debugMinigameMenu_CharRotY[i] = 0.0f;
            }
        }
    }
    for (i = gNumOfControllers; i < 4; i++) {
        sprintf(pfStrBuf, "------");
        debugMinigameMenu_DrawShadowText(i * 56 + 56, 0x90, (s32) pfStrBuf, 0xF, 7);
    }
}

void debugMinigameMenu_PlaySound(u16 index) {
    HuAudFXVolSet(PlaySound(debugMinigameMenu_SeTbl[index].seNo), debugMinigameMenu_SeTbl[index].vol);
}

// Chooses the next minigame that can be played.
void debugMinigameMenu_MoveGameCursor(s16 step) {
    s16 row;

    row = debugMinigameMenu_Row;
    do {
        row += step;
        if (row >= 10) {
            row = 0;
        } else if (row < 0) {
            row = 10 - 1;
        }
    } while (debugMinigameMenu_OvlTbl[(debugMinigameMenu_Page * 10) + row].state == 1);
    debugMinigameMenu_Row = row;
}

// Chooses the next kind of minigame.
void debugMinigameMenu_MoveCategory(s32 dir) {
    s16 prevCategory;
    s16 category;
    u16 found;
    s32 i;

    found = 0;
    prevCategory = category = debugMinigameMenu_Page;
    do {
        category += dir;
        if (category >= 9) {
            category = 0;
        } else if (category < 0) {
            category = 8;
        }
        for (i = 0; i < 10; i++) {
            if (debugMinigameMenu_OvlTbl[category * 10 + i].state == 0) {
                found = 1;
                break;
            }
        }
    } while (!found);
    debugMinigameMenu_Page = category;
    if (prevCategory == -1) {
        debugMinigameMenu_Row = -1;
        debugMinigameMenu_MoveGameCursor(1);
        debugMinigameMenu_PageRow[debugMinigameMenu_Page] = debugMinigameMenu_Row;
    } else {
        debugMinigameMenu_PageRow[prevCategory] = debugMinigameMenu_Row;
        debugMinigameMenu_Row = debugMinigameMenu_PageRow[debugMinigameMenu_Page];
    }
}

void debugMinigameMenu_DrawShadowText(u16 x, u16 y, s32 str, u16 color, u16 shadowColor) {
    fontcolor = shadowColor;
    print8(x + 1, y + 1, str);
    fontcolor = color;
    print8(x, y, str);
}

void debugMinigameMenu_SetDefaultGroups(void) {
    PlayerGroup *player;
    u8 *groups;

    groups = debugMinigameMenu_GroupTbl[debugMinigameMenu_Page * 10 + debugMinigameMenu_Row];
    player = debugMinigameMenu_Players;
    (player++)->group = groups[0];
    (player++)->group = groups[1];
    (player++)->group = groups[2];
    (player++)->group = groups[3];
}

// Writes the options into the real players.
void debugMinigameMenu_PlayerSet(void) {
    GW_PLAYER *src;
    GW_PLAYER *dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        src = &debugMinigameMenu_Players[i];
        dst = &GwPlayer[i];
        dst->flags = src->flags;
        dst->group = src->group;
        dst->port = src->port;
        dst->cpu_difficulty = src->cpu_difficulty;
        dst->coins = src->coins;
    }
}

// Puts the players into groups at random.
void debugMinigameMenu_GroupShuffle(void) {
    u8 groups[4];
    u8 used[4];
    s32 i;
    s32 no;

    for (i = 0; i < 4; i++) {
        groups[i] = debugMinigameMenu_Players[i].group;
        used[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        do {
            no = rand8() & 3;
        } while (used[no] == 1);
        used[no] = 1;
        debugMinigameMenu_Players[i].group = groups[no];
    }
}

// Gives the controllers to the players at random.
void debugMinigameMenu_PadShuffle(void) {
    u8 used[4];
    s32 padNo;
    s32 i;

    for (i = 0; i < 4; i++) {
        used[i] = 0;
    }

    for (i = 0; i < 4; i++) {
        while (1) {
            padNo = rand8() & 3;
            if (!(used[padNo] == 1)) {
                break;
            }
        }
        used[padNo] = 1;
        debugMinigameMenu_Players[i].port = padNo;
    }
}
