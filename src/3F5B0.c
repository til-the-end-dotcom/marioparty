// Debug text of the board, the choices of computer players, and the dice blocks.
// Mario Party 2: the MBDebug and MBDice functions.

// The prototype in functions.us.h does not fit the definition, but other files only match with it.
#define MBDebugComboCreate func_8003EDDC_header
#include "common.h"
#include "game/hmfman.h"
#include "game/sprite.h"
#include "game/object.h"
#include "3F5B0.h"
#undef MBDebugComboCreate

typedef struct MBDebugComboWork {
    Process *process;
    u16 *buttons;
    s16 no;
} MBDebugComboWork;

static void sMBDebugComboProc(void);

typedef struct MBDiceWork {
    /* 0x00 */ s8         eventFace; // the number is not shown unless this is 0
    /* 0x01 */ s8         eventResult;
    /* 0x02 */ s8         predecidedRollValue;
    /* 0x03 */ s8         rollValue;
    /* 0x04 */ s8         nextType; // type of the next block, -1 = by chance
    /* 0x05 */ s8         type; // 5 = blank face
    /* 0x06 */ s8         numberReadyF; // the number's sprite was made ahead of time
    /* 0x07 */ s8         numberAnimUse; // how many players use this picture data
    /* 0x08 */ s16        numberSpr;
    /* 0x0A */ s16        numberAnim; // picture data of the numbers, -1 = none
    /* 0x0C */ s16        blockModel; // model/anim handle, -1 = none
    /* 0x0E */ s16        model2; // model/anim handle, -1 = none
    /* 0x10 */ s16        texAnim[6]; // sub-handles, -1 = none
    /* 0x1C */ s16        texAnimData; // handle, -1 = none
    /* 0x1E */ s16        se; // sound handle, -1 = none
    /* 0x20 */ s16        seStopF;
    /* 0x22 */ char unk22[0x2];
    /* 0x24 */ void      *texFile; // DataRead blob
    /* 0x28 */ void      *texFile2; // DataRead blob
    /* 0x2C */ omObjData *dice;
    /* 0x30 */ omObjData *obj2;
    /* 0x34 */ omObjData *omObj;
    /* 0x38 */ f32 explodeShrink;
    /* 0x3C */ f32 explodeSpread;
    /* 0x40 */ f32 swing;
} MBDiceWork;

void MBDiceNumberObjKill(s32 playerNo);
extern MBDiceWork MBDiceData[5];

void MBDiceBlockDispOff(s32 playerNo);

void MBDiceBlockKill(s32 playerNo);
void HmfAnimKill2(s16 player);

void MBDebugComboCreate(u16 *buttons);

void MBDebugTotalStarPrint(s16 x, s16 y);
s16 GetSumOfPlayerStars(void);

typedef struct DiceRollData {
    s32 playerNo;
    s32 state;
    char unk_08[8];
} DiceRollData;

void sMBDiceTelopProc(void);

static void sMBDiceRollProc(void);

static void sMBDiceKinokoRollProc(void);

static void sMBDiceYobidasiRollProc(void);

extern s16 mbKakusiMasuNo, mbMgNum1P, mbMgNum1vs3, mbMgNum2vs2, mbMgNum4P;
extern s16 mbDicePlusNum, mbDiceMinusNum, mbDiceFastNum, mbDiceSlowNum, mbDiceWarpNum, mbYobidasiNum;

void MBDebugMgPlayNumPrint(s32 x, s16 y);

void MBDebugTurnPrint(s16 x, s16 y);

enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

extern u8 mbDiceNormalF;
void MBDiceKinokoBlockCreate(s32 playerNo);
void MBDiceBlockHit(s32 diceNo);
void MBDPlayerMotionShiftCur(s32 playerNo, s16 motionNo, s16 start, s16 blendTime, u16 attr);

extern s32 mbDiceHeight;
void sMBDiceBlockMain(omObjData *obj);

void MBDiceBlockCreate(s32 playerNo);

void sMBDiceBlockFileCreate(s32 playerNo, s32 modelDataNum, s32 texDataNum, char *nameTbl[]);

enum {
    DICE_MODE_NORMAL,
    DICE_MODE_TURN_ORDER, // all players roll at once and get different numbers
    DICE_MODE_EVENT,      // a block of an event with two faces
    DICE_MODE_KINOKO,     // the block of a mushroom space: good or poison mushroom
    DICE_MODE_YOBIDASI,   // the block of a hidden space: Boo, Koopa or Bowser comes
    DICE_MODE_KOOPA       // the block of Bowser's event in Bowser's Magma Mountain
};

void sMBDiceBlockEventCreate(s32 diceNo, s32 type);

void MBDiceKoopaBlockCreate(s32 playerNo);

void MBDebugPlayerStatPrint(s16 x, s16 y);

s32 sMBItemWarpBlockRivalGet(void);
void HmfAnimBankSet(s32 player, u8 bank);
void HmfAnimFrameSet(s32 player, u8 frame);

extern u8 D_800D62D3[];
extern u8 D_800D62D2[];

void HuSprAnmSpeedSet(s16, s16, f32);
void sMBDiceValDecide(s32 playerNo);
s16 MBOvlReturnCheck(void);
void sMBDiceNumberHalfMain(omObjData *obj);

s16 mbDiceDebugFlagTbl[7] = { 70, 71, 72, 73, 74, 75, 76 };
s32 mbDiceModelFileTbl[] = { 0xA0000, 0xA0000, 0xA0000, 0xA0000, 0xA0000, 0xA0001 };
s32 mbDiceTexFileTbl[] = { 0xA0004, 0xA0005, 0xA0006, 0xA0007, 0xA0008, 0xA0009 };

// Walk down the decision tree of a computer player and return the choice at its end.
s16 RunDecisionTree(DecisionTreeNonLeafNode* currentNode) {
    s32 loopIndex;
    s32 tempVal1;
    s16 tempVal2;
    u32 tempVal3;
    u32 tempVal4;

    s32 phi_a0;

    DecisionTreeNonLeafNode* phi_s1 = currentNode;

    for (;;phi_s1++) {
        switch (phi_s1->type) {
        case 1:
            if (PlayerHasCoins(-1, phi_s1->node_data1.data) != 0) {
                break;
            }
            continue;
        case 2:
            for (loopIndex = 0; loopIndex < 7; loopIndex++) {
                if ((1 << loopIndex) & phi_s1->node_data1.data) {
                    if (!_CheckFlag(mbDiceDebugFlagTbl[loopIndex])) {
                        break;
                    }
                }
            }
            if (loopIndex == 7) {
                continue;
            }
            break;

        case 3:
            if (((1 << (mbDiceMoveNum - 1)) & phi_s1->node_data1.data)) {
                break;
            }
            continue;
        case 4:
            tempVal4 = phi_s1->node_data1.data;
            tempVal1 = tempVal4 >> 0x14;
            tempVal2 = phi_s1->node_data1.data;
            tempVal3 = (tempVal4 >> 0x10) & 0xF;
            tempVal1 &= 0xF;

            switch (tempVal3) {
            case 0:
                if (GwCommon.boardWork[tempVal1] == tempVal2) {
                    break;
                }
                continue;
            case 1:
                if (GwCommon.boardWork[tempVal1] != tempVal2) {
                    break;
                }
                continue;
            case 2:
                if ((GwCommon.boardWork[tempVal1] < tempVal2)) {
                    break;
                }
                continue;
            case 3:
                if ((GwCommon.boardWork[tempVal1] <= tempVal2)) {
                    break;
                }
                continue;
            case 4:
                if ((GwCommon.boardWork[tempVal1] > tempVal2)) {
                    break;
                }
                continue;
            case 5:
                if ((GwCommon.boardWork[tempVal1] < tempVal2)) {
                    continue;
                }
                break;
            }
            break;
        case 5:
            if (((1 << MBPlayerRankGet(GetCurrentPlayerIndex())) & phi_s1->node_data1.data)) {
                break;
            }
            continue;
        case 6:
            if (((func_ptr*)phi_s1->node_data1.data)() != 0) {
                break;
            }
            continue;
        case 7:
            if (GetTurnsElapsed() < phi_s1->node_data1.data) {
                continue;
            }
        case 0:
            break;
        }
        if ((s32)phi_s1->node_data2.data < 0) {
            phi_s1 = (DecisionTreeNonLeafNode*)phi_s1->node_data2.data - 1;
        } else {
            if (GetPlayerStruct(-1)->cpu_difficulty_copy == 0) {
                phi_a0 = phi_s1->node_data2.data & 0xFF;
            } else {
                phi_a0 = phi_s1->node_data2.data >> 8;
            }
            if (RNGPercentChance(phi_a0) != 0) {
                tempVal2 = (phi_s1->node_data2.data >> 16) & 1;
            } else {
                tempVal2 = ((phi_s1->node_data2.data >> 16) ^ 1) & 1;
            }
            return tempVal2;
        }
    }
}

// Print text with a one-pixel drop shadow (debug font).
void sMBDebugPrint(u16 x, u16 y, s32 str, u8 color, u8 shadowColor) {
    fontcolor = shadowColor;
    print8((x + 1), (y + 1), (str));
    fontcolor = color;
    print8(x, y, str);
}

// Follow the buttons as they are pressed. A wrong press starts the combination over; once every entry of the 0-terminated list has been pressed, no is set to -1.
static void sMBDebugComboProc(void) {
    MBDebugComboWork *work;

    work = HuPrcCurrentGet()->user_data;

    for (;; HuPrcVSleep()) {
        if (*ContBtnTrg == 0) {
            continue;
        } else if (*ContBtnTrg != work->buttons[work->no]) {
            work->no = 0;
            continue;
        } else if (work->buttons[++work->no] == 0) {
            work->no = -1;
            break;
        }
    }

    while (1) {
        HuPrcVSleep();
    }
}

// Start watching for the given 0-terminated button combination.
void MBDebugComboCreate(u16 *buttons) {
    Process *process;
    MBDebugComboWork *work;

    process = omAddPrcObj(sMBDebugComboProc, 0xEFFF, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(MBDebugComboWork));
    process->user_data = work;
    work->buttons = buttons;
    work->no = 0;
    work->process = process;
}

// Stop watching for the button combination.
void MBDebugComboKill(void **work) {
    EndProcess(*work);
}

// Returns 1 once the whole combination was pressed.
s32 MBDebugComboCheck(s32 work) {
    return ~*(s16 *) (work + 8) == 0;
}

// Debug text: the coins and the counted spaces of each player.
void MBDebugPlayerStatPrint(s16 x, s16 y) {
    GW_PLAYER *player;
    s32 i;

    sprintf(pfStrBuf, "   GAME COIN  ?  R  B  Y  !  M  K");
    sMBDebugPrint(x * 8, y * 8, pfStrBuf, 0xF, 9);
    for (i = 0; i < 4;) {
        player = GetPlayerStruct(i);
        i++;
        sprintf(pfStrBuf, "%d: %4d %4d %2d %2d %2d %2d %2d %2d %2d", i, player->coins_total, player->coins_max, (s8)player->happening_count, (s8)player->red_count, (s8)player->blue_count, (s8)player->minigame_count, (s8)player->chance_count, (s8)player->mushroom_count, (s8)player->bowser_count);
        sMBDebugPrint(x * 8, (y + i) * 8, pfStrBuf, 0xF, 9);
    }
}

// Debug text: the number of the hidden space.
void MBDebugKakusiMasuPrint(s16 x, s16 y) {
    sprintf(pfStrBuf, "KM: %d", mbKakusiMasuNo);
    sMBDebugPrint(x * 8, y * 8, pfStrBuf, 0xF, 9);
}

// Debug text: the stars of all players together.
void MBDebugTotalStarPrint(s16 x, s16 y) {
    sprintf(pfStrBuf, "STAR:%2d", GetSumOfPlayerStars());
    sMBDebugPrint(x * 8, y * 8, pfStrBuf, 0xF, 9);
}

// Debug text: how many minigames of each kind were played.
void MBDebugMgPlayNumPrint(s32 x, s16 y) {
    sprintf(pfStrBuf, "1   :%2d", mbMgNum1P);
    x = (x * 8) & 0xFFF8;
    sMBDebugPrint(x, (y * 8), pfStrBuf, 0xF, 9);
    sprintf(pfStrBuf, "1VS3:%2d", mbMgNum1vs3);
    sMBDebugPrint(x, ((y + 1) * 8), pfStrBuf, 0xF, 9);
    sprintf(pfStrBuf, "2VS2:%2d", mbMgNum2vs2);
    sMBDebugPrint(x, ((y + 2) * 8), pfStrBuf, 0xF, 9);
    sprintf(pfStrBuf, "4   :%2d", mbMgNum4P);
    sMBDebugPrint(x, ((y + 3) * 8), pfStrBuf, 0xF, 9);
}

// Debug text: how many special dice blocks came up (plus, minus, fast, slow, warp) and how often the hidden space was found.
void MBDebugDiceNumPrint(s32 x, s16 y) {
    sprintf(pfStrBuf, "+ :%2d", mbDicePlusNum);
    x = (x * 8) & 0xFFF8;
    sMBDebugPrint(x, (y * 8), pfStrBuf, 0xF, 9);
    sprintf(pfStrBuf, "- :%2d", mbDiceMinusNum);
    sMBDebugPrint(x, ((y + 1) * 8), pfStrBuf, 0xF, 9);
    sprintf(pfStrBuf, "S+:%2d", mbDiceFastNum);
    sMBDebugPrint(x, ((y + 2) * 8), pfStrBuf, 0xF, 9);
    sprintf(pfStrBuf, "S-:%2d", mbDiceSlowNum);
    sMBDebugPrint(x, ((y + 3) * 8), pfStrBuf, 0xF, 9);
    sprintf(pfStrBuf, "WA:%2d", mbDiceWarpNum);
    sMBDebugPrint(x, ((y + 4) * 8), pfStrBuf, 0xF, 9);
    sprintf(pfStrBuf, "YO:%2d", mbYobidasiNum);
    sMBDebugPrint(x, ((y + 5) * 8), pfStrBuf, 0xF, 9);
}

// Debug text: the board and the turn.
void MBDebugTurnPrint(s16 x, s16 y) {
    sprintf(pfStrBuf, "MAP: %d    TURN: %d", GwSystem.curBoardIndex + 1, GwSystem.currentTurn);
    sMBDebugPrint(x * 8, y * 8, pfStrBuf, 0xF, 9);
}

// The dice block: grow in with a wobble, bob while it waits, and burst when it was hit.
void sMBDiceBlockMain(omObjData *obj) {
    MBDiceWork *work = &MBDiceData[obj->work[3]];
    s32 i;

    switch (obj->work[0]) {
    case 0:
        if (HmfPauseF != 0) {
            break;
        }
        obj->scale.x = obj->scale.y = obj->scale.z = sinf(obj->work[1] * 2 * 0.017453292519943295) * work->swing + 1.0f;
        obj->rot.y += 22.5f;
        obj->work[1] += 25;
        obj->work[1] %= 180;
        work->swing -= 0.05;
        if (work->swing <= 0.0f) {
            work->swing = 0.0f;
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            obj->work[1] = 0;
            obj->work[0] = 1;
            if (mbDiceMode == DICE_MODE_TURN_ORDER) {
                for (i = 0; i < 4; i++) {
                    if (MBDiceData[i].se != -1) {
                        break;
                    }
                }
                if (i == 4) {
                    work->se = PlaySound((GwSystem.curBoardIndex == 8) ? 0x2E : 0x2D);
                } else {
                    work->se = MBDiceData[i].se;
                }
            } else if (work->seStopF == 0) {
                if (mbDiceMode == DICE_MODE_KINOKO) {
                    work->se = PlaySound(0x4F);
                } else if (work->type != 5 && mbDiceMode != DICE_MODE_YOBIDASI) {
                    work->se = PlaySound(0x2D);
                }
            }
        }
        break;
    case 1:
        if (HmfPauseF == 0) {
            obj->trans.y = GwPlayer[obj->work[3]].player_obj->coords.y + mbDiceHeight + sinf(obj->work[1] * 2 * 0.017453292519943295) * 10.0f;
            obj->work[1] += 5;
            obj->work[1] %= 180;
        }
        break;
    case 2:
        Hu3DExplodeSpinAngle = work->swing;
        HmfModelObjAttrSet(*obj->model, 0x22000, 0x20000);
        Hu3DModelExplodeSet(*obj->model, work->explodeShrink, work->explodeSpread, 2);
        if (HmfPauseF == 0) {
            work->swing += 39.0f;
            work->explodeShrink += 0.05f;
            work->explodeSpread += (10.0f - work->explodeSpread) / 30.0f;
            if (work->explodeShrink > 1.0f) {
                MBDiceBlockKill(obj->work[3]);
            }
        }
        break;
    }
}

// Keeps the rolled number, at half size, above the player. It wobbles first.
void sMBDiceNumberHalfMain(omObjData *obj) {
    MBDiceWork *dice = &MBDiceData[obj->work[3]];
    Vec3f pos;
    Vec2f screen;

    if (obj->work[0] == 0 && HmfPauseF == 0) {
        obj->scale.x = sinf(obj->rot.x * 0.017453292519943295) * obj->scale.z + 1.0f;
        obj->rot.x += 20.0f;
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }
        obj->scale.z -= 0.15;
        if (obj->scale.z <= 0.0f) {
            obj->scale.x = 1.0f;
            obj->work[0] = 1;
        }
    }
    SprScaleSet(dice->numberSpr, 0, obj->scale.x / 2.0f, obj->scale.x / 2.0f);
    if (dice->eventFace == 0) {
        HuSprAnmSet(dice->numberSpr, 0, dice->rollValue, 0);
        HuSprAnmModeSet(dice->numberSpr, 0, 1);
    }
    pos.x = GwPlayer[obj->work[3]].player_obj->coords.x;
    pos.y = GwPlayer[obj->work[3]].player_obj->coords.y + mbDiceHeight + obj->trans.y;
    pos.z = GwPlayer[obj->work[3]].player_obj->coords.z;
    MBCamera3Dto2D(&pos, &screen);
    SprPosSet(dice->numberSpr, 0, screen.x, screen.y - 8.0f);
}

// Keeps the rolled number above the player. It wobbles first.
void sMBDiceNumberMain(omObjData *obj) {
    MBDiceWork *entry;
    Vec pos;
    Vec2f pos2d;

    entry = &MBDiceData[obj->work[3]];

    if ((obj->work[0] == 0) && (HmfPauseF == 0)) {
        obj->scale.x = (sinf(obj->rot.x * 0.017453292519943295) * obj->scale.z) + 1.0f;
        obj->rot.x += 20.0f;
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }

        obj->scale.z -= 0.05;
        if (obj->scale.z <= 0.0f) {
            obj->scale.x = 1.0f;
            obj->work[0] = 1;
        }
    }

    SprScaleSet(entry->numberSpr, 0, obj->scale.x, obj->scale.x);

    if (entry->eventFace == 0) {
        HuSprAnmSet(entry->numberSpr, 0, entry->rollValue, 0);
        HuSprAnmModeSet(entry->numberSpr, 0, HUSPR_ANM_FRAMES);
    }

    pos.x = GwPlayer[obj->work[3]].player_obj->coords.x;
    pos.y = GwPlayer[obj->work[3]].player_obj->coords.y + mbDiceHeight + obj->trans.y;
    pos.z = GwPlayer[obj->work[3]].player_obj->coords.z;
    MBCamera3Dto2D(&pos, &pos2d);

    SprPosSet(entry->numberSpr, 0, pos2d.x, pos2d.y);
}

// Forget the rolled and the forced number of the four players.
void MBDiceValueClear(void) {
    s32 ofs;
    s32 i;

    for (i = 0; i < 4; i++) {
        ofs = i * 0x44;
        D_800D62D3[ofs] = 0;
        D_800D62D2[ofs] = 0;
    }
}

// Forget all dice blocks. Run when a board starts.
void MBDiceInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBDiceWork *dice = &MBDiceData[i];

        dice->blockModel = -1;
        dice->model2 = -1;
        dice->texFile2 = NULL;
        dice->texAnimData = -1;
        dice->numberSpr = -1;
        dice->numberAnim = -1;
        dice->numberAnimUse = 0;
        dice->dice = NULL;
        dice->obj2 = NULL;
        dice->omObj = NULL;
        dice->numberReadyF = 0;
        dice->eventFace = 0;
        dice->predecidedRollValue = 0;
        dice->se = -1;
        dice->seStopF = 0;
        dice->nextType = -1;
    }
    mbDiceMode = DICE_MODE_NORMAL;
    mbDiceNormalF = 1;
    mbDiceHeight = 250;
}

// Make the hidden sprite for the rolled number or for the face of an event block. Players share the pictures of player 1.
void MBDiceNumberSprCreate(s32 playerNo) {
    Unk_800CAC08 files = {{0xA012F, 0xA0130, 0xA000D, 0xA000C, 0xA000E, 0xA000F, 0xA0010, 0xA0131, 0xA0130}};
    MBDiceWork *dice = &MBDiceData[playerNo];
    void *data;

    if (dice->eventFace != 0) {
        data = DataRead(files.unk_00[dice->eventFace - 1]);
        dice->numberAnim = SprAnimRead(data);
        dice->numberAnimUse = 1;
        DataClose(data);
    } else if (playerNo != 0 && MBDiceData[0].numberAnim != -1) {
        dice->numberAnim = MBDiceData[0].numberAnim;
        MBDiceData[0].numberAnimUse++;
    } else {
        data = DataRead(0xA000B);
        dice->numberAnim = SprAnimRead(data);
        dice->numberAnimUse = 1;
        DataClose(data);
    }
    dice->numberSpr = SprCreate(1, 5);
    SprAnimSet(dice->numberSpr, 0, dice->numberAnim, 0);
    SprPrioSet(dice->numberSpr, 0, 0x4000);
    SprAttrSet(dice->numberSpr, 0, 0x9000);
    HuSprAnmSpeedSet(dice->numberSpr, 0, 0.0f);
    SprScaleSet(dice->numberSpr, 0, 0.0f, 0.0f);
    HuSprAnmSet(dice->numberSpr, 0, 0, 0);
    HuSprAnmModeSet(dice->numberSpr, 0, 1);
    dice->numberReadyF = 1;
}

// Show the rolled number above the player.
void MBDiceNumberDisp(s32 playerNo) {
    MBDiceWork *dice = &MBDiceData[playerNo];
    Vec3f pos;
    Vec2f screen;
    omObjData *obj;

    if ((dice->eventFace != 0 || dice->rollValue != 0) && (dice->dice == NULL || dice->dice->work[0] == 2)) {
        pos.x = GwPlayer[playerNo].player_obj->coords.x;
        pos.y = GwPlayer[playerNo].player_obj->coords.y + mbDiceHeight;
        pos.z = GwPlayer[playerNo].player_obj->coords.z;
        MBCamera3Dto2D(&pos, &screen);
        if (dice->numberSpr == -1) {
            MBDiceNumberSprCreate(playerNo);
            dice->numberReadyF = 0;
        } else {
            HuSprAnmSet(dice->numberSpr, 0, dice->rollValue, 0);
            SprPrioSet(dice->numberSpr, 0, 0x4000);
            HuSprAnmModeSet(dice->numberSpr, 0, 1);
        }
        if (MBOvlReturnCheck() == 0 && mbDiceMode == DICE_MODE_NORMAL) {
            SprPosSet(dice->numberSpr, 0, screen.x, screen.y - 8.0f);
        } else {
            SprPosSet(dice->numberSpr, 0, screen.x, screen.y);
        }
        SprAttrReset(dice->numberSpr, 0, 0x8000);
        if (dice->omObj == NULL) {
            if (MBOvlReturnCheck() == 0 && mbDiceMode == DICE_MODE_NORMAL) {
                obj = omAddObj(-0x8000, 0, 0, -1, sMBDiceNumberHalfMain);
                dice->omObj = obj;
                obj->scale.z = 3.0f;
            } else {
                obj = omAddObj(-0x8000, 0, 0, -1, sMBDiceNumberMain);
                dice->omObj = obj;
                obj->scale.z = 1.0f;
            }
            obj->work[0] = 0;
            obj->work[3] = playerNo;
            obj->scale.x = 0.0f;
            obj->rot.x = 270.0f;
            obj->trans.y = 0.0f;
        }
    }
}

// Choose the result: the forced one if it was set, else a random one for the kind of block.
void sMBDiceValDecide(s32 playerNo) {
    MBDiceWork *work;
    s32 i;

    work = &MBDiceData[playerNo];
    if (work->numberReadyF == 0) {
        MBDiceNumberKill(playerNo);
    }
    work->numberReadyF = 0;
    if (mbDiceMode == DICE_MODE_EVENT) {
        // NO-EFFECT-REVIEW: both arms are the same, but the code differs with one arm.
        if (mbDiceEventType == 0) {
            work->eventFace = rand8() % 3 + 1;
            if (work->eventFace != 1) {
                work->eventFace = 2;
            } else {
                MBPlayerVibrateSet(playerNo, 5);
            }
        } else {
            work->eventFace = rand8() % 3 + 1;
            if (work->eventFace != 1) {
                work->eventFace = 2;
            } else {
                MBPlayerVibrateSet(playerNo, 5);
            }
        }
    } else if (mbDiceMode == DICE_MODE_KOOPA) {
        work->eventFace = rand8() % 3 + 8;
        if (work->eventFace != 9) {
            work->eventFace = 8;
        }
        if (work->eventFace == 8) {
            MBPlayerVibrateSet(playerNo, 5);
        } else {
            MBPlayerVibrateSet(playerNo, 4);
        }
    } else if (mbDiceMode == DICE_MODE_KINOKO) {
        if (work->predecidedRollValue != 0) {
            work->eventResult = work->eventFace = work->predecidedRollValue;
            work->predecidedRollValue = 0;
        } else {
            work->eventResult = work->eventFace = rand8() % 3 + 3;
            if (work->eventFace == 3) {
                MBPlayerVibrateSet(playerNo, 6);
            } else {
                work->eventResult = work->eventFace = 4;
            }
        }
    } else if (mbDiceMode == DICE_MODE_YOBIDASI) {
        work->eventResult = work->eventFace = rand8() % 3 + 5;
    } else if (mbDiceMode == DICE_MODE_TURN_ORDER) {
        while (1) {
            if (work->predecidedRollValue != 0) {
                work->rollValue = work->predecidedRollValue;
                work->predecidedRollValue = 0;
            } else {
                work->rollValue = rand8() % 10 + 1;
            }
            for (i = 0; i < 4; i++) {
                if (i != playerNo && MBDiceData[i].rollValue == work->rollValue) {
                    break;
                }
            }
            if (i == 4) {
                break;
            }
        }
    } else {
        switch (work->type) {
            case 0:
            case 1:
            case 2:
                if (work->predecidedRollValue != 0) {
                    work->rollValue = work->predecidedRollValue;
                    work->predecidedRollValue = 0;
                } else {
                    work->rollValue = rand8() % 10 + 1;
                }
                break;
            case 3:
                work->rollValue = rand8() % 3 + 8;
                break;
            case 4:
                work->rollValue = rand8() % 3 + 1;
                break;
            case 5:
                work->rollValue = 0;
                break;
        }
    }
    MBDiceNumberDisp(playerNo);
}

// Remove the object that keeps the number above the player.
void MBDiceNumberObjKill(s32 playerNo) {
    MBDiceWork* dice = &MBDiceData[playerNo];

    if (dice->omObj != NULL) {
        omDelObj(dice->omObj);
        dice->omObj = NULL;
    }
}

// Remove the number sprites. Returns how many things were removed.
void MBDiceNumberKill(s32 playerNo) {
    MBDiceWork *entry;
    omObjData *obj;
    s16 sprGrp;
    s8 use;
    s8 newUse;

    entry = &MBDiceData[playerNo];
    entry->eventFace = 0;
    sprGrp = entry->numberSpr;
    if (sprGrp != -1) {
        SprKill(sprGrp);
        entry->numberSpr = -1;
    }
    if (entry->numberAnim != -1) {
        use = entry->numberAnimUse;
        if (use != 0) {
            newUse = use - 1;
            entry->numberAnimUse = newUse;
            if ((newUse << 0x18) == 0) {
                SprAnimKill(entry->numberAnim);
                entry->numberAnim = -1;
            }
        }
    }
    obj = entry->omObj;
    if (obj != NULL) {
        omDelObj(obj);
        entry->omObj = NULL;
    }
}

// Count the number down by one (one step of movement), removing it at zero.
void MBDiceNumberDec(s32 playerNo) {
    MBDiceData[playerNo].rollValue--;
    if (MBDiceData[playerNo].rollValue <= 0) {
        MBDiceNumberKill(playerNo);
    }
}

// Hide the player's dice block model, if there is one.
void MBDiceBlockDispOff(s32 playerNo) {
    if (MBDiceData[playerNo].blockModel != -1) {
        Hu3DModelAttrChange(MBDiceData[playerNo].blockModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Show the player's dice block model, unless dice display has been turned off.
void MBDiceBlockDispOn(s32 playerNo) {
    if (MBDiceData[playerNo].blockModel != -1) {
        Hu3DModelAttrChange(MBDiceData[playerNo].blockModel, HU3D_ATTR_DISPOFF, 0);
    }
}

// Unused in the game: set the type of this player's next block.
void MBDiceTypeSet(s32 playerNo, s8 type) {
    MBDiceData[playerNo].nextType = type;
}

s32 LoadFormBinary(u8* arg0, u32 arg1);

s16 HmfAnimLink(HmfData *model, u16 player, s16 bankNo, u8 *name);

// Make the player's dice block. On a normal turn it can by chance be a plus, minus, fast, slow or warp block.
void MBDiceBlockCreate(s32 playerNo) {
    MBDiceWork *entry = &MBDiceData[playerNo];
    omObjData *dice;
    s32 chance;
    s32 tile;
    s32 rot;
    s32 i;

    if (entry->blockModel == -1) {
        MBDiceNumberKill(playerNo);
        if (entry->nextType != -1) {
            entry->type = entry->nextType;
            entry->nextType = -1;
        } else {
            entry->type = 0;
            if (mbDiceNormalF == 0 && GwSystem.curBoardIndex != 8 && _CheckFlag(FLAG_STADIUM) == 0) {
                chance = rand8() & 0x1F;
                if (chance == 0 && _CheckFlag(FLAG_ITEM_USE_DICE) != 0) {
                    entry->type = 1;
                    mbDicePlusNum++;
                    MBPlayerVibrateSet(playerNo, 1);
                } else if (chance == 1 && _CheckFlag(8) != 0) {
                    entry->type = 2;
                    mbDiceMinusNum++;
                    MBPlayerVibrateSet(playerNo, 1);
                } else if (chance == 2 && _CheckFlag(9) != 0) {
                    entry->type = 3;
                    mbDiceFastNum++;
                    MBPlayerVibrateSet(playerNo, 1);
                } else if (chance == 3 && _CheckFlag(10) != 0) {
                    entry->type = 4;
                    mbDiceSlowNum++;
                    MBPlayerVibrateSet(playerNo, 1);
                } else if (chance == 4 && _CheckFlag(11) != 0 && sMBItemWarpBlockRivalGet() != 0) {
                    entry->type = 5;
                    mbDiceWarpNum++;
                    MBPlayerVibrateSet(playerNo, 1);
                }
            }
        }
        entry->blockModel = LoadFormBinary(DataRead(mbDiceModelFileTbl[entry->type]), 0x6A9);
        Hu3DModelCameraSet(entry->blockModel, 1);
        Hu3DModelScaleSet(entry->blockModel, 0.0f, 0.0f, 0.0f);
        HmfModelObjAttrSet(entry->blockModel, 0x20000, 0x20000);
        if (entry->type != 5) {
            entry->texFile = DataRead(mbDiceTexFileTbl[entry->type]);
            entry->texAnim[0] = HmfAnimCreate(HmfModelData[entry->blockModel].hmf, entry->texFile, 0, "tile01_DEF");
            entry->texAnim[1] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, "tile02_DEF");
            entry->texAnim[2] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, "tile03_DEF");
            entry->texAnim[3] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, "tile04_DEF");
            entry->texAnim[4] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, "tile06_DEF");
            entry->texAnim[5] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, "tile10_DEF");
            tile = rand8() % 10;
            rot = rand8() & 3;
            for (i = 0; i < 6; i++) {
                if (entry->type < 3) {
                    if (entry->type >= 0) {
                        HmfAnimBankSet(entry->texAnim[i], rot);
                    }
                }
                HmfAnimFrameSet(entry->texAnim[i], tile);
            }
        } else {
            entry->texFile = NULL;
            for (i = 0; i < 6; i++) {
                entry->texAnim[i] = -1;
            }
            Hu3DMotionAttrChange(entry->blockModel, 0, HU3D_MOTATTR_LOOP);
        }
        Hu3DModelRemakeStatic(entry->blockModel);
        Hu3DModelVtxBufferCopy(entry->blockModel);
        dice = omAddObj(-0x8000, 1, 1, -1, sMBDiceBlockMain);
        entry->dice = dice;
        *dice->model = entry->blockModel;
        omSetStatBit(dice, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        dice->trans.x = GwPlayer[playerNo].player_obj->coords.x;
        dice->trans.y = GwPlayer[playerNo].player_obj->coords.y + mbDiceHeight;
        dice->trans.z = GwPlayer[playerNo].player_obj->coords.z;
        dice->rot.y = -90.0f;
        dice->scale.z = dice->scale.y = dice->scale.x = dice->rot.x = dice->rot.z = 0.0f;
        dice->work[0] = 0;
        dice->work[1] = 135;
        dice->work[2] = 0;
        dice->work[3] = playerNo;
        entry->swing = 1.0f;
        entry->explodeShrink = 0.0f;
        entry->explodeSpread = 1.0f;
        mbDiceMode = DICE_MODE_NORMAL;
        switch (entry->type) {
            case 0:
                if (mbDiceMode == DICE_MODE_YOBIDASI) {
                    PlaySound(0x7F);
                } else {
                    PlaySound(0x34);
                }
                break;
            case 1:
                PlaySound(0x7D);
                break;
            case 2:
                PlaySound(0x7E);
                break;
            case 3:
                PlaySound(0x7B);
                break;
            case 4:
                PlaySound(0x7C);
                break;
            case 5:
                PlaySound(0x7A);
                break;
            default:
                PlaySound(0x6A);
                break;
        }
    }
}

// Make a block from the given model and texture, with up to six moving faces, and the object that runs it.
void sMBDiceBlockFileCreate(s32 playerNo, s32 modelDataNum, s32 texDataNum, char *nameTbl[]) {
    MBDiceWork *entry = &MBDiceData[playerNo];
    omObjData *dice;
    s32 i;

    if (entry->blockModel == -1) {
        mbDiceHeight = 250;
        MBDiceNumberKill(playerNo);
        entry->type = 0;
        entry->blockModel = LoadFormBinary(DataRead(modelDataNum), 0x6A9);
        Hu3DModelCameraSet(entry->blockModel, 1);
        Hu3DModelScaleSet(entry->blockModel, 0.0f, 0.0f, 0.0f);
        HmfModelObjAttrSet(entry->blockModel, 0x20000, 0x20000);
        if (texDataNum != -1) {
            entry->texFile = DataRead(texDataNum);
        } else {
            entry->texFile = NULL;
        }
        for (i = 0; i < 6; i++) {
            if (nameTbl[i] != NULL) {
                if (i == 0) {
                    entry->texAnim[0] = HmfAnimCreate(HmfModelData[entry->blockModel].hmf, entry->texFile, 0, nameTbl[0]);
                } else {
                    entry->texAnim[1] = HmfAnimLink(HmfModelData[entry->blockModel].hmf, entry->texAnim[0], 0, nameTbl[i]); // always 1, not i
                }
            } else {
                entry->texAnim[i] = -1;
            }
        }
        Hu3DModelRemakeStatic(entry->blockModel);
        Hu3DModelVtxBufferCopy(entry->blockModel);
        dice = omAddObj(-0x8000, 1, 1, -1, sMBDiceBlockMain);
        entry->dice = dice;
        *dice->model = entry->blockModel;
        omSetStatBit(dice, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        dice->trans.x = GwPlayer[playerNo].player_obj->coords.x;
        dice->trans.y = GwPlayer[playerNo].player_obj->coords.y + mbDiceHeight;
        dice->trans.z = GwPlayer[playerNo].player_obj->coords.z;
        dice->rot.y = -90.0f;
        dice->scale.z = dice->scale.y = dice->scale.x = dice->rot.x = dice->rot.z = 0.0f;
        dice->work[0] = 0;
        dice->work[1] = 135;
        dice->work[2] = 0;
        dice->work[3] = playerNo;
        entry->swing = 1.0f;
        entry->explodeShrink = 0.0f;
        entry->explodeSpread = 1.0f;
        PlaySound(0x6A);
    }
}

// Make a block with two faces for an event. type selects the pictures of the faces.
void sMBDiceBlockEventCreate(s32 diceNo, s32 type) {
    char* anims[6] =  {"donkeyxi_DEF", "starxi_DEF", NULL, NULL, NULL, NULL};
    s32 files[2];

    files[0] =0xA012C;
    files[1] =0xA012D;
    sMBDiceBlockFileCreate(diceNo,0xA012B, files[type], anims);
    mbDiceMode = DICE_MODE_EVENT;
    mbDiceEventType = type;
}

// Make the block of Bowser's event in Bowser's Magma Mountain.
void MBDiceKoopaBlockCreate(s32 playerNo) {
    char* anims[6] =  {"donkeyxi_DEF", "starxi_DEF", NULL, NULL, NULL, NULL};

    sMBDiceBlockFileCreate(playerNo,0xA012B,0xA012E, anims);
    mbDiceMode = DICE_MODE_KOOPA;
}

// Make the block of a mushroom space.
void MBDiceKinokoBlockCreate(s32 playerNo) {
    char* anims[6] =  {"starxi_DEF", NULL, NULL, NULL, NULL, NULL};

    sMBDiceBlockFileCreate(playerNo,0xA0002,0xA000A, anims);
    mbDiceMode = DICE_MODE_KINOKO;
}

// Make the block of a hidden space.
void MBDiceYobidasiBlockCreate(s32 playerNo) {
    char *anims[6] = {NULL, NULL, NULL, NULL, NULL, NULL};

    sMBDiceBlockFileCreate(playerNo, 0xA0003, -1, anims);
    mbDiceMode = DICE_MODE_YOBIDASI;
    MBPlayerVibrateSet(playerNo, 1);
}

// Free the player's dice or hit block: its models, face animations, data and objects.
void MBDiceBlockKill(s32 playerNo) {
    MBDiceWork *entry = &MBDiceData[playerNo];
    s32 i;

    if (entry->blockModel != -1) {
        Hu3DModelKill(entry->blockModel);
        for (i = 0; i < 6; i++) {
            if (entry->texAnim[i] != -1) {
                HmfAnimKill2(entry->texAnim[i]);
            }
        }
        if (entry->texFile != NULL) {
            DataClose(entry->texFile);
        }
        omDelObj(entry->dice);
        entry->dice = NULL;
        entry->blockModel = -1;
    }

    if (entry->model2 != -1) {
        Hu3DModelKill(entry->model2);
        entry->model2 = -1;
        if (entry->obj2 != NULL) {
            omDelObj(entry->obj2);
            entry->obj2 = NULL;
        }
    }

    if (entry->texAnimData != -1) {
        HmfAnimKill2(entry->texAnimData);
        entry->texAnimData = -1;
    }

    if (entry->texFile2 != NULL) {
        DataClose(entry->texFile2);
        entry->texFile2 = NULL;
    }
}

// Free the blocks and rolled numbers of all five dice work entries.
void MBDiceKillAll(void) {
    s32 i;

    for (i = 0; i <4; i++) {
        MBDiceBlockKill(i);
        MBDiceNumberKill(i);
    }
}

s32 MBDiceKinokoResultGet(s32 playerNo);

s32 MBDiceEventResultGet(s32 diceNo);

// The player hits the block: it bursts, the result is chosen, and a plus or minus block changes the coins.
void MBDiceBlockHit(s32 diceNo) {
    MBDiceWork *work = &MBDiceData[diceNo];
    s32 value;

    s32 i;

    if (work->blockModel == -1) {
        return;
    }
    work->dice->work[0] = 2;
    sMBDiceValDecide(diceNo);
    value = work->rollValue;
    switch (work->type) {
        case 1:
            ShowPlayerCoinChange(diceNo, value);
            MBCoinTakeCreate(diceNo, value);
            break;
        case 2:
            value = -value;
            ShowPlayerCoinChange(diceNo, value);
            MBCoinTakeCreate(diceNo, value);
            MBPlayerVibrateSet(diceNo, 3);
            break;
    }
    if (mbDiceMode == DICE_MODE_TURN_ORDER) {
        value = 0;
        for (i = 0; i < 4; i++) {
            value += MBDiceData[i].se != -1;
        }
    } else {
        value = 1;
    }
    if (value == 1) {
        HuAudFXStop(work->se);
    }
    work->se = -1;
    work->seStopF = 0;
    switch (mbDiceMode) {
        case DICE_MODE_YOBIDASI:
            PlaySound(0x5D);
            break;
        case DICE_MODE_KINOKO:
            if (MBDiceKinokoResultGet(diceNo) == 0) {
                PlaySound(0x100);
            } else {
                PlaySound(0xFF);
            }
            break;
        case DICE_MODE_EVENT:
            if (MBDiceEventResultGet(diceNo) == 0) {
                PlaySound(0x100);
            } else {
                PlaySound(0xFF);
            }
            break;
        default:
            if (work->type == 5) {
                PlaySound(0x5D);
            } else {
                PlaySound(0x35);
            }
            break;
    }
}

// The next rolls decide the order of the players, so all numbers will be different.
void MBDiceTurnOrderSet(void) {
    mbDiceMode = DICE_MODE_TURN_ORDER;
}

// Returns 1 if the player has a dice block.
s32 MBDiceBlockCheck(s32 playerNo) {
    if (~MBDiceData[playerNo].blockModel) {
        return 1;
    } else {
        return 0;
    }
}

// Set the rolled number.
void MBDiceRollValueSet(s32 playerNo, s8 value) {
    MBDiceData[playerNo].rollValue = value;
}

// Set the number that the next roll will give.
void MBDiceRollValueForce(s32 playerNo, s32 value) {
    MBDiceData[playerNo].predecidedRollValue = value;
}

// The number a player rolled.
s32 MBDiceRollValueGet(s32 playerNo) {
    return MBDiceData[playerNo].rollValue;
}

// Result of an event block, counted from 0.
s32 MBDiceEventResultGet(s32 diceNo) {
    return MBDiceData[diceNo].eventFace -1;
}

// Result of the block of Bowser's event, counted from 0.
s32 MBDiceKoopaResultGet(s32 diceNo) {
    return MBDiceData[diceNo].eventFace - 8;
}

// Result of a mushroom space: 1 is the good mushroom.
s32 MBDiceKinokoResultGet(s32 playerNo) {
    return MBDiceData[playerNo].eventResult - 3;
}

// Who comes from a hidden space: 0 Boo, 1 Koopa, 2 Bowser.
s32 MBDiceYobidasiResultGet(s32 playerNo) {
    return MBDiceData[playerNo].eventResult - 5;
}

void MBTelopPlayerSlideEnd(void);
void MBTelopPlayerSlideCreate(s32 playerNo);
s32 MBTelopPlayerSlideStatGet(void);

// Slide in the banner of a player and send it away when they press A.
void sMBDiceTelopProc(void) {
    s32 state;
    DiceRollData *work;

    work = HuPrcCurrentGet()->user_data;
    while (1) {
        state = work->state;
        switch (state) {
        case 0:
            MBTelopPlayerSlideCreate(work->playerNo);
            work->state = work->state + 1;
            break;
        case 1:
            if (MBTelopPlayerSlideStatGet() == 0) {
                HuPrcSleep(5);
                work->state = work->state + 1;
            }
            if ((GwPlayer[work->playerNo].flags & 1) || (ContBtnTrg[GwPlayer[work->playerNo].port] & 0x8000)) {
                MBTelopPlayerSlideEnd();
            }
            break;
        case 2:
            EndProcess(NULL);
            break;
        }
        HuPrcVSleep();
    }
}

// A normal roll: the block appears, the player jumps with A and hits it.
void sMBDiceRollProc(void) {
    DiceRollData *work;
    s32 timer;

    work = HuPrcCurrentGet()->user_data;
    timer = 0;

    while (TRUE) {
        switch (work->state) {
            case 0:
                mbDiceNormalF = 0;
                MBDiceBlockCreate(work->playerNo);
                mbDiceNormalF = 1;
                work->state++;
                HuPrcSleep(20);
                break;
            case 1:
                if ((GwPlayer[work->playerNo].flags & PLAYER_IS_CPU) || (ContBtnTrg[GwPlayer[work->playerNo].port] & A_BUTTON)) {
                    work->state++;
                    SetPlayerAnimation(work->playerNo, 2, 0);
                    MBModelVelYZSet(GwPlayer[work->playerNo].player_obj,20.0f, -3.0f);
                    mbPlayerBtnF = 0;
                    mbPlayerBtnF = 0;
                }
                break;
            case 2:
                timer++;
                if (timer >= 5) {
                    MBDiceBlockHit(work->playerNo);
                    MBDPlayerMotionShiftCur(work->playerNo, -1, 0, 10, 2);
                    work->state++;
                }
                break;
            case 3:
                HuPrcSleep(20);
                EndProcess(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Unused in the game: starts the process that shows the banner of a player.
Process* MBDiceTelopCreate(s32 playerNo) {
    Process* proc = omAddPrcObj(sMBDiceTelopProc, 0, 0, 0x40);
    DiceRollData* work = HuMemMemoryAlloc(proc->heap, sizeof(DiceRollData));

    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    return proc;
}

// Starts the process of a normal roll.
Process* MBDiceRollCreate(s32 playerNo) {
    Process* proc = omAddPrcObj(sMBDiceRollProc, 0, 0, 0x40);
    DiceRollData* work = HuMemMemoryAlloc(proc->heap, sizeof(DiceRollData));

    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    return proc;
}

// The roll on a mushroom space.
void sMBDiceKinokoRollProc(void) {
    DiceRollData *work;
    s32 timer;

    work = HuPrcCurrentGet()->user_data;
    timer = 0;

    while (TRUE) {
        switch (work->state) {
            case 0:
                mbDiceNormalF = 0;
                MBDiceKinokoBlockCreate(work->playerNo);
                mbDiceNormalF = 1;
                work->state++;
                HuPrcSleep(20);
                break;
            case 1:
                if ((GwPlayer[work->playerNo].flags & PLAYER_IS_CPU) || (ContBtnTrg[GwPlayer[work->playerNo].port] & A_BUTTON)) {
                    work->state++;
                    SetPlayerAnimation(work->playerNo, 2, 0);
                    MBModelVelYZSet(GwPlayer[work->playerNo].player_obj,20.0f, -3.0f);
                    mbPlayerBtnF = 0;
                    mbPlayerBtnF = 0;
                }
                break;
            case 2:
                timer++;
                if (timer >= 5) {
                    MBDiceBlockHit(work->playerNo);
                    MBDPlayerMotionShiftCur(work->playerNo, -1, 0, 10, 2);
                    work->state++;
                }
                break;
            case 3:
                HuPrcSleep(5);
                HuPrcSleep(15);
                EndProcess(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Starts the process of the roll on a mushroom space.
Process* MBDiceKinokoRollCreate(s32 playerNo) {
    Process* proc = omAddPrcObj(sMBDiceKinokoRollProc, 0, 0, 0x40);
    DiceRollData* work = HuMemMemoryAlloc(proc->heap, sizeof(DiceRollData));

    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    return proc;
}

// The roll on a hidden space. The face sinks into the player afterwards.
static void sMBDiceYobidasiRollProc(void) {
    s32 count = 0;
    DiceRollData *work = HuPrcCurrentGet()->user_data;
    f32 angle;

    while (1) {
        switch (work->state) {
            case 0:
                mbDiceNormalF = 0;
                MBDiceYobidasiBlockCreate(work->playerNo);
                mbDiceNormalF = 1;
                work->state++;
                HuPrcSleep(20);
                break;
            case 1:
                if ((GwPlayer[work->playerNo].flags & 1) || (ContBtnTrg[GwPlayer[work->playerNo].port] & 0x8000)) {
                    work->state++;
                    SetPlayerAnimation(work->playerNo, 2, 0);
                    MBModelVelYZSet(GwPlayer[work->playerNo].player_obj, 20.0f, -3.0f);
                    mbPlayerBtnF = 0;
                }
                break;
            case 2:
                count++;
                if (count >= 5) {
                    MBDiceBlockHit(work->playerNo);
                    MBDPlayerMotionShiftCur(work->playerNo, -1, 0, 10, 2);
                    work->state++;
                }
                break;
            case 3:
                HuPrcSleep(20);
                switch (MBDiceYobidasiResultGet(work->playerNo)) {
                    case 0:
                        PlaySound(0x81);
                        break;
                    case 2:
                        PlaySound(0x82);
                        break;
                    case 1:
                        PlaySound(0x83);
                        break;
                }
                for (angle = 0.0f; angle > -mbDiceHeight; angle -= 10.0f) {
                    MBDiceData[work->playerNo].omObj->scale.x -= 0.05;
                    MBDiceData[work->playerNo].omObj->trans.y = angle;
                    HuPrcVSleep();
                }
                MBDiceNumberKill(work->playerNo);
                EndProcess(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Starts the process of the roll on a hidden space.
Process* MBDiceYobidasiRollCreate(s32 playerNo) {
    Process* proc = omAddPrcObj(sMBDiceYobidasiRollProc, 0, 0, 0x40);
    DiceRollData* work = HuMemMemoryAlloc(proc->heap, sizeof(DiceRollData));

    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    return proc;
}

// Stop the player's dice sound and remember that it was paused.
void MBDiceSoundStop(s32 playerNo) {
    MBDiceWork* entry = &MBDiceData[playerNo];

    if (entry->se != -1) {
        HuAudFXStop(entry->se);
        entry->se = -1;
    }
    entry->seStopF = 1;
}

// Start the sound of the spinning block again after a pause.
void MBDiceSoundResume(s32 playerNo) {
    MBDiceWork *entry;
    omObjData *obj;
    s32 i;

    entry = &MBDiceData[playerNo];
    if ((entry->seStopF == 1) && (entry->blockModel != -1)) {
        obj = entry->dice;
        if ((obj != NULL) && (obj->work[0] != 2)) {
            if (mbDiceMode == DICE_MODE_KINOKO) {
                entry->se = PlaySound(0x4F);
            } else if (entry->type != 5 && mbDiceMode != DICE_MODE_YOBIDASI) {
                entry->se = PlaySound(0x2D);
            }
        }
    }
    entry->seStopF = 0;
}
