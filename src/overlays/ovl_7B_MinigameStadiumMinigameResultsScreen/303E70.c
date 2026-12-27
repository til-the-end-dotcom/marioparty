// Results of a minigame in Mini-Game Stadium. Every player stands on stacks of coins, which grow or shrink by the
// coins that were won or lost. This file has the stacks and the falling coins.

#include "common.h"
#include "303E70.h"

typedef struct CharFile {
    /* 0x00 */ s16 dir[6];
    /* 0x0C */ u8 nameFile[6];
} CharFile;

// x, y and z of the four stacks of each player.
f32 minigameStadiumMinigameResultsScreen_StackPosTbl[] = {
    -450.0f, -300.0f, -100.0f, -400.0f, -300.0f, -50.0f, -500.0f, -300.0f, -50.0f, -450.0f, -300.0f,
    0.0f, -150.0f, -300.0f, -100.0f, -100.0f, -300.0f, -50.0f, -200.0f, -300.0f, -50.0f, -150.0f,
    -300.0f, 0.0f, 150.0f, -300.0f, -100.0f, 200.0f, -300.0f, -50.0f, 100.0f, -300.0f, -50.0f,
    150.0f, -300.0f, 0.0f, 450.0f, -300.0f, -100.0f, 500.0f, -300.0f, -50.0f, 400.0f, -300.0f,
    -50.0f, 450.0f, -300.0f
};

s32 minigameStadiumMinigameResultsScreen_StackFullTbl[] = { 0, 1, 2, 4, 8 };
f32 minigameStadiumMinigameResultsScreen_PlayerPosX[] = { -450.0f, -150.0f, 150.0f, 450.0f };
f32 minigameStadiumMinigameResultsScreen_PlayerPosX2[] = { -450.0f, -150.0f, 150.0f, 450.0f };
CharFile minigameStadiumMinigameResultsScreen_CharFileTbl = { { 1, 2, 6, 3, 4, 5 }, { 1, 2, 3, 4, 5, 6 } };
f32 minigameStadiumMinigameResultsScreen_JumpAngle = 0.0f;
f32 minigameStadiumMinigameResultsScreen_JumpSpeed = 10.0f;
f32 minigameStadiumMinigameResultsScreen_JumpHeight = 100.0f;

// Set, but never read.
extern s32 minigameStadiumMinigameResultsScreen_ResultType;
void minigameStadiumMinigameResultsScreen_DataLoad(void);
void minigameStadiumMinigameResultsScreen_Main(void);
s32 minigameStadiumMinigameResultsScreen_ResultTypeGet(void);
void minigameStadiumMinigameResultsScreen_ExitWatch(omObjData *arg0);

extern s16 minigameStadiumMinigameResultsScreen_DigitAnim;
extern s16 minigameStadiumMinigameResultsScreen_HiddenAnim;
extern s16 minigameStadiumMinigameResultsScreen_PlusAnim;
extern s16 minigameStadiumMinigameResultsScreen_MinusAnim;
extern u16 minigameStadiumMinigameResultsScreen_PanelModel;
// Loaded, but never shown.
extern s16 minigameStadiumMinigameResultsScreen_UnusedAnim;
extern s16 minigameStadiumMinigameResultsScreen_CoinDigitAnim;
extern u16 minigameStadiumMinigameResultsScreen_BaseModel;
extern u16 minigameStadiumMinigameResultsScreen_PanelLoseModel;
void MBBackScaleProcKill();
void minigameStadiumMinigameResultsScreen_StackRise(Stack *arg0, StackPage *arg1, PlayerRise *arg2);
void AdjustPlayerCoins(s32, s32);
void minigameStadiumMinigameResultsScreen_ExitMain(void);
Process*omAddChildPrcObj(process_func arg0, u16 arg1, s32 arg2, s32 arg3, Process* arg4);
void minigameStadiumMinigameResultsScreen_StackMain(void);
void minigameStadiumMinigameResultsScreen_StackInit(void);
void minigameStadiumMinigameResultsScreen_PlayerMain(void);
void minigameStadiumMinigameResultsScreen_CoinMain(void);
void minigameStadiumMinigameResultsScreen_BackMain(void);
f32 minigameStadiumMinigameResultsScreen_StackHeightGet(s8 arg0, s16 arg1);
void espImageSet(u16 spriteId, s16 image);
void espColorSet(u16, s32, s32, s32);

// Sets up the results.
void minigameStadiumMinigameResultsScreen_OvlEntry(void) {
    Hu3DAnimInit(0x20);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(0x20, 0x20);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    minigameStadiumMinigameResultsScreen_EndF = 0;
    minigameStadiumMinigameResultsScreen_ResultType = minigameStadiumMinigameResultsScreen_ResultTypeGet();
    minigameStadiumMinigameResultsScreen_StartF = 0;
    omAddPrcObj(minigameStadiumMinigameResultsScreen_Main, 0x3F00, 0x800, 0);
    Hu3DBGColorSet(0, 0, 0);
    omAddObj(5, 0, 0, -1, minigameStadiumMinigameResultsScreen_ExitWatch);
    minigameStadiumMinigameResultsScreen_DataLoad();
    PlayMusic(0x16);
}

// Loads the models and pictures that all parts use.
void minigameStadiumMinigameResultsScreen_DataLoad(void) {
    minigameStadiumMinigameResultsScreen_StackModel = ModelRead2(0xC0008, 0x69D);
    minigameStadiumMinigameResultsScreen_CoinModel = ModelRead2(0xC0009, 0x2DD);
    minigameStadiumMinigameResultsScreen_BaseModel = ModelRead(0xC0000, 0x2CD);
    minigameStadiumMinigameResultsScreen_PanelModel = ModelRead(0x210001, 0x2CD);
    minigameStadiumMinigameResultsScreen_PanelLoseModel = ModelRead(0xC000B, 0x2CD);
    minigameStadiumMinigameResultsScreen_PlusAnim = InitSprite(0xC0015);
    minigameStadiumMinigameResultsScreen_MinusAnim = InitSprite(0xC0016);
    minigameStadiumMinigameResultsScreen_DigitAnim = InitSprite(0xC0017);
    minigameStadiumMinigameResultsScreen_CoinDigitAnim = InitSprite(0xC0018);
    minigameStadiumMinigameResultsScreen_SparkleAnim = InitSprite(0x2B);
    minigameStadiumMinigameResultsScreen_HiddenAnim = InitSprite(0xC0014);
    minigameStadiumMinigameResultsScreen_UnusedAnim = InitSprite(0xC0013);
}

// Main process: creates the processes of the players, their stacks and their falling coins.
void minigameStadiumMinigameResultsScreen_Main(void) {
    Process *parent;
    Process *process;
    s32 i;

    minigameStadiumMinigameResultsScreen_CoinLandF = 0;
    parent = HuPrcCurrentGet();
    parent->user_data = minigameStadiumMinigameResultsScreen_Process = HuMemAllocTag(sizeof(ResultProcess), 0x7918);
    for (i = 0; i < 4; i++) {
        minigameStadiumMinigameResultsScreen_Process->player[i] = omAddChildPrcObj(minigameStadiumMinigameResultsScreen_PlayerMain, 0x3F00, 0x1000, 0, parent);
        minigameStadiumMinigameResultsScreen_Process->player[i]->user_data = minigameStadiumMinigameResultsScreen_PlayerNoPtr[i] = HuMemAllocTag(0x7C, 0x7918);
    }
    for (i = 0; i < 4; i++) {
        *minigameStadiumMinigameResultsScreen_PlayerNoPtr[i] = i;
    }
    for (i = 0; i < 4; i++) {
        minigameStadiumMinigameResultsScreen_Process->stack[i] = omAddChildPrcObj(minigameStadiumMinigameResultsScreen_StackInit, 0x4000, 0x800, 0, parent);
        minigameStadiumMinigameResultsScreen_Process->stack[i]->user_data = minigameStadiumMinigameResultsScreen_StackNoPtr[i] = HuMemAllocTag(0x98, 0x7918);
        minigameStadiumMinigameResultsScreen_Process->coin[i] = omAddChildPrcObj(minigameStadiumMinigameResultsScreen_CoinMain, 0x4000, 0x800, 0, parent);
        minigameStadiumMinigameResultsScreen_Process->coin[i]->user_data = minigameStadiumMinigameResultsScreen_CoinNoPtr[i] = HuMemAllocTag(0x98, 0x7918);
    }
    for (i = 0; i < 4; i++) {
        minigameStadiumMinigameResultsScreen_StackNoPtr[i]->playerNo = i;
        minigameStadiumMinigameResultsScreen_CoinNoPtr[i]->playerNo = i;
    }
    process = omAddChildPrcObj(minigameStadiumMinigameResultsScreen_BackMain, 0x3F00, 0x800, 0, parent);
    process->user_data = HuMemAllocTag(0x54, 0x7918);
    do {
        HuPrcVSleep();
    } while (minigameStadiumMinigameResultsScreen_EndF == 0);
    while (1) {
        HuPrcVSleep();
    }
}

// 1 = one player won and nobody lost, 2 = one player lost coins, 0 = other.
s32 minigameStadiumMinigameResultsScreen_ResultTypeGet(void) {
    s32 i, zeroNum, loseNum;

    for (loseNum = zeroNum = i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg == 0) {
            zeroNum++;
        } else {
            loseNum += GwPlayer[i].coins_mg < 0;
        }
    }
    if (zeroNum == 3 && loseNum == 0) {
        return 1;
    }
    if (loseNum == 1) {
        return 2;
    }
    return 0;
}

// 0 for some minigames, -1 for all others. GwSystem.unk_1E is the number of the minigame.
s8 minigameStadiumMinigameResultsScreen_MgLoseCheck(void) {
    s8 result;

    switch (GwSystem.mgNo) {
        case 0:
        case 2:
        case 5:
        case 6:
        case 10:
        case 12:
        case 15:
        case 18:
        case 25:
        case 27:
        case 32:
        case 41:
            result = 0;
            break;
        default:
            result = -1;
            break;
    }
    return result;
}

// Unused in the game: the player with the most coins won.
s8 minigameStadiumMinigameResultsScreen_BestPlayerGet(void) {
    s32 i;
    s32 best;

    i = 0;
    best = 0;

    do {
        if (GwPlayer[i].coins_mg > GwPlayer[best].coins_mg) {
            best = i;
        }
        i++;
    } while (i < 4);
    return best;
}

// Unused in the game: the first player who won coins, 4 = nobody.
s8 minigameStadiumMinigameResultsScreen_WinPlayerGet(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg > 0) {
            break;
        }
    }
    return i;
}

// Unused in the game: the first player who lost coins, 4 = nobody.
s8 minigameStadiumMinigameResultsScreen_LosePlayerGet(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg < 0) {
            break;
        }
    }
    return i;
}

// Process that creates the four stacks of a player.
void minigameStadiumMinigameResultsScreen_StackInit(void) {
    StackCtrlInit *stacks[4];
    StackCtrlInit *work;
    ParentWork *parent;
    PlayerCoin *coin;
    s32 coinOld;
    s32 i;

    minigameStadiumMinigameResultsScreen_StackProcess = HuPrcCurrentGet();
    work = minigameStadiumMinigameResultsScreen_StackProcess->user_data;
    minigameStadiumMinigameResultsScreen_ParentProcess = minigameStadiumMinigameResultsScreen_StackProcess->relative;
    parent = minigameStadiumMinigameResultsScreen_ParentProcess->user_data;
    for (i = 0; i < 4; i++) {
        minigameStadiumMinigameResultsScreen_PlayerCoinPtr[i] = parent->process[i]->user_data;
    }
    for (i = 0; i < 4; i++) {
        work->process[i] = omAddChildPrcObj(minigameStadiumMinigameResultsScreen_StackMain, 0x3F00, 0x800, 0, minigameStadiumMinigameResultsScreen_StackProcess);
        work->process[i]->user_data = stacks[i] = HuMemAllocTag(0x98, 0x7918);
    }
    for (i = 0; i < 4; i++) {
        stacks[i]->stackNo = work->stackNo = i;
        stacks[i]->playerNo = work->playerNo;
        if (minigameStadiumMinigameResultsScreen_PlayerCoinPtr[work->playerNo]->coinBonus > 0) {
            work->flags = 0;
        } else if (minigameStadiumMinigameResultsScreen_PlayerCoinPtr[work->playerNo]->coinBonus < 0) {
            work->flags = 0x20;
        } else {
            work->flags = 0x400;
        }
        coin = minigameStadiumMinigameResultsScreen_PlayerCoinPtr[work->playerNo];
        if (coin->coinBonus >= 0) {
            coinOld = coin->coinOld;
            if (coinOld > 80) {
                work->page = (coinOld - 61) / 20;
            } else {
                work->page = 0;
            }
        } else {
            work->page = 0;
        }
    }
    while (1) {
        HuPrcVSleep();
    }
}

void minigameStadiumMinigameResultsScreen_StackPageUp(Stack *arg0, StackCtrl *arg1);
void minigameStadiumMinigameResultsScreen_StackRiseMain(Stack *arg0, u16 *arg1, s32 arg2);
void minigameStadiumMinigameResultsScreen_StackPageDown(Stack *arg0, StackCtrl *arg1);
void minigameStadiumMinigameResultsScreen_StackDropMain(Stack *arg0, s32 *arg1, void *arg2);

// Process of one stack.
void minigameStadiumMinigameResultsScreen_StackMain(void) {
    Process *process;
    Stack *stack;
    StackCtrl *ctrl;
    ParentObj *parent;
    s32 i;
    s32 index;

    process = HuPrcCurrentGet();
    stack = process->user_data;
    process = process->relative;
    ctrl = process->user_data;
    process = process->relative;
    parent = process->user_data;
    for (i = 0; i < 4; i++) {
        minigameStadiumMinigameResultsScreen_PlayerStatePtr[i] = (PlayerState *) parent->player[i]->unk_8C;
    }
    stack->model = Hu3DModelLink(minigameStadiumMinigameResultsScreen_StackModel);
    Hu3DModelAttrChange(stack->model, 4, 0);
    index = stack->playerNo * 12 + stack->stackNo * 3;
    stack->pos.x = minigameStadiumMinigameResultsScreen_StackPosTbl[index];
    stack->pos.y = minigameStadiumMinigameResultsScreen_StackHeightGet(stack->stackNo, minigameStadiumMinigameResultsScreen_PlayerStatePtr[stack->playerNo]->coinOld);
    stack->pos.z = minigameStadiumMinigameResultsScreen_StackPosTbl[index + 2];
    Hu3DModelPosSet(stack->model, stack->pos.x, stack->pos.y, stack->pos.z);
    stack->scale.x = stack->scale.y = stack->scale.z = 1.0f;
    Hu3DModelScaleSet(stack->model, stack->scale.x, stack->scale.y, stack->scale.z);
    while (minigameStadiumMinigameResultsScreen_StartF == 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        if (minigameStadiumMinigameResultsScreen_PlayerStatePtr[i]->coinBonus > 0) {
            minigameStadiumMinigameResultsScreen_PlayerStatePtr[i]->flags = 1;
        } else if (minigameStadiumMinigameResultsScreen_PlayerStatePtr[i]->coinBonus < 0) {
            minigameStadiumMinigameResultsScreen_PlayerStatePtr[i]->flags = 2;
        } else {
            minigameStadiumMinigameResultsScreen_PlayerStatePtr[i]->flags = 0x80;
        }
    }
    while (!(ctrl->flags & 0x400)) {
        HuPrcVSleep();
        if (minigameStadiumMinigameResultsScreen_PlayerStatePtr[stack->playerNo]->coinBonus > 0) {
            if (ctrl->flags & 0x10) {
                do {
                    HuPrcVSleep();
                    minigameStadiumMinigameResultsScreen_StackPageUp(stack, ctrl);
                } while (ctrl->flags & 0x10);
            } else {
                minigameStadiumMinigameResultsScreen_StackRiseMain(stack, &ctrl->flags, (s32) minigameStadiumMinigameResultsScreen_PlayerStatePtr[stack->playerNo]);
            }
        } else if (minigameStadiumMinigameResultsScreen_PlayerStatePtr[stack->playerNo]->coinBonus < 0) {
            while (ctrl->flags & 0x10) {
                HuPrcVSleep();
                minigameStadiumMinigameResultsScreen_StackPageDown(stack, ctrl);
            }
            minigameStadiumMinigameResultsScreen_StackDropMain(stack, (s32 *) ctrl, minigameStadiumMinigameResultsScreen_PlayerStatePtr[stack->playerNo]);
        }
    }
    for (i = 0; i < 4; i++) {
        (&minigameStadiumMinigameResultsScreen_StackWork)[i] = (s32) parent->stack[i]->unk_8C;
    }
    if (minigameStadiumMinigameResultsScreen_PlayerStatePtr[0]->coinBonus == 0 && minigameStadiumMinigameResultsScreen_PlayerStatePtr[1]->coinBonus == 0 && minigameStadiumMinigameResultsScreen_PlayerStatePtr[2]->coinBonus == 0 && minigameStadiumMinigameResultsScreen_PlayerStatePtr[3]->coinBonus == 0) {
        minigameStadiumMinigameResultsScreen_PlayerStatePtr[0]->seF = minigameStadiumMinigameResultsScreen_PlayerStatePtr[1]->seF = minigameStadiumMinigameResultsScreen_PlayerStatePtr[2]->seF = minigameStadiumMinigameResultsScreen_PlayerStatePtr[3]->seF = 1;
    }
    while (1) {
        HuPrcVSleep();
    }
}

// Height of a stack. A coin is 22.5 high and 20 coins fill a stack.
f32 minigameStadiumMinigameResultsScreen_StackHeightGet(s8 stackNo, s16 coinNum) {
    f32 rem = (coinNum % 20);
    f32 y;

    if (coinNum > 80) {
        if (stackNo != 3) {
            y = 150.0f;
        } else if (rem == 0.0f) {
            y = 150.0f;
        } else {
            y = rem * 22.5f + 150.0f - 450.0f;
        }
    } else if (coinNum > stackNo * 20) {
        if (rem == 0.0f || stackNo < (coinNum / 20)) {
            y = 150.0f;
        } else {
            y = rem * 22.5f + 150.0f - 450.0f;
        }
    } else {
        y = -300.0f;
    }
    return y;
}

// All four stacks are full: the first sinks and the others move up one place, so that a new one can grow.
void minigameStadiumMinigameResultsScreen_StackPageUp(Stack *stack, StackCtrl *ctrl) {
    Stack *other;
    s32 index = 0;
    s32 i;

    if (stack->stackNo == 0) {
        stack->pos.y -= 20.0f;
        if (stack->pos.y < -300.0f) {
            stack->pos.y = -300.0f;
        }
    } else {
        index = stack->playerNo * 12 + (stack->stackNo - 1) * 3;
        if ((stack->stackNo == 1) | (stack->stackNo == 3)) {
            stack->pos.x -= 10.0f;
            stack->pos.z -= 10.0f;
            if (stack->pos.x < minigameStadiumMinigameResultsScreen_StackPosTbl[index]) {
                stack->pos.x = minigameStadiumMinigameResultsScreen_StackPosTbl[index];
            }
            if (stack->stackNo == 1 && stack->pos.z < -100.0f) {
                stack->pos.z = -100.0f;
            } else if (stack->stackNo == 3 && stack->pos.z < -50.0f) {
                stack->pos.z = -50.0f;
            }
        } else if (stack->stackNo == 2) {
            stack->pos.x += 10.0f;
            if (stack->pos.x > minigameStadiumMinigameResultsScreen_StackPosTbl[index]) {
                stack->pos.x = minigameStadiumMinigameResultsScreen_StackPosTbl[index];
            }
        }
    }
    if (stack->stackNo == 2 && stack->pos.x == minigameStadiumMinigameResultsScreen_StackPosTbl[index]) {
        ctrl->flags &= ~0x18;
        ctrl->page++;
        for (i = 0; i < 4; i++) {
            other = ctrl->process[i]->user_data;
            if (other->stackNo == 0) {
                other->stackNo = 3;
            } else {
                other->stackNo--;
            }
        }
        for (i = 0; i < 4; i++) {
            other = ctrl->process[i]->user_data;
            index = other->playerNo * 12 + other->stackNo * 3;
            other->pos.x = minigameStadiumMinigameResultsScreen_StackPosTbl[index];
            other->pos.z = minigameStadiumMinigameResultsScreen_StackPosTbl[index + 2];
            if (other->stackNo == 3) {
                other->pos.y = -300.0f;
            } else {
                other->pos.y = 150.0f;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        other = ctrl->process[i]->user_data;
        Hu3DModelPosSet(other->model, other->pos.x, other->pos.y, other->pos.z);
    }
}

// The opposite of StackPageUp, for players who lose coins.
void minigameStadiumMinigameResultsScreen_StackPageDown(Stack *stack, StackCtrl *ctrl) {
    Stack *other;
    s32 index;
    s32 i;

    if (stack->stackNo == 3) {
        index = stack->playerNo * 12;
        stack->pos.x = minigameStadiumMinigameResultsScreen_StackPosTbl[index];
        stack->pos.y = 150.0f;
        stack->pos.z = -100.0f;
        Hu3DModelPosSet(stack->model, stack->pos.x, stack->pos.y, stack->pos.z);
    } else {
        index = stack->playerNo * 12 + (stack->stackNo + 1) * 3;
        if ((stack->stackNo == 0) | (stack->stackNo == 2)) {
            stack->pos.x += 10.0f;
            stack->pos.z += 10.0f;
            if (stack->pos.x > minigameStadiumMinigameResultsScreen_StackPosTbl[index]) {
                stack->pos.x = minigameStadiumMinigameResultsScreen_StackPosTbl[index];
            }
            if (stack->stackNo == 0 && stack->pos.z > -50.0f) {
                stack->pos.z = -50.0f;
            } else if (stack->stackNo == 2 && stack->pos.z > 0.0f) {
                stack->pos.z = 0.0f;
            }
        } else if (stack->stackNo == 1) {
            stack->pos.x -= 10.0f;
            if (stack->pos.x < minigameStadiumMinigameResultsScreen_StackPosTbl[index]) {
                stack->pos.x = minigameStadiumMinigameResultsScreen_StackPosTbl[index];
            }
        }
        stack->pos.y = 150.0f;
        Hu3DModelPosSet(stack->model, stack->pos.x, stack->pos.y, stack->pos.z);
    }
    index = stack->playerNo * 12 + 6;
    if (stack->stackNo == 1 && stack->pos.x == minigameStadiumMinigameResultsScreen_StackPosTbl[index] && stack->pos.z == -50.0f) {
        for (i = 0; i < 4; i++) {
            other = ctrl->process[i]->user_data;
            if (other->stackNo == 3) {
                other->stackNo = 0;
            } else {
                other->stackNo++;
            }
        }
        for (i = 0; i < 4; i++) {
            other = ctrl->process[i]->user_data;
            index = other->playerNo * 12 + other->stackNo * 3;
            other->pos.x = minigameStadiumMinigameResultsScreen_StackPosTbl[index];
            other->pos.z = minigameStadiumMinigameResultsScreen_StackPosTbl[index + 2];
            other->pos.y = 150.0f;
            Hu3DModelPosSet(other->model, other->pos.x, other->pos.y, other->pos.z);
        }
        ctrl->flags &= ~0x210;
        ctrl->page++;
    }
}

void minigameStadiumMinigameResultsScreen_StackDrop(Stack *arg0, StackPage2 *arg1, PlayerDrop *arg2);

// A stack sinks when all stacks after it are empty.
void minigameStadiumMinigameResultsScreen_StackDropMain(Stack *stack, s32 *flags, void *player) {
    Hu3DModelAttrChange(stack->model, 4, 0);
    switch (stack->stackNo) {
        case 0:
            if ((*flags & 0x04800000) == 0x00800000) {
                minigameStadiumMinigameResultsScreen_StackDrop(stack, flags, player);
            }
            stack->pos.z = -100.0f;
            break;
        case 1:
            if ((*flags & 0x05000000) == 0x01000000) {
                minigameStadiumMinigameResultsScreen_StackDrop(stack, flags, player);
            }
            stack->pos.z = -50.0f;
            break;
        case 2:
            if ((*flags & 0x06000000) == 0x02000000) {
                minigameStadiumMinigameResultsScreen_StackDrop(stack, flags, player);
            }
            stack->pos.z = -50.0f;
            break;
        case 3:
            minigameStadiumMinigameResultsScreen_StackDrop(stack, flags, player);
            stack->pos.z = 0.0f;
            break;
    }
    Hu3DModelPosSet(stack->model, stack->pos.x, stack->pos.y, stack->pos.z);
}

// Takes one coin off a stack.
void minigameStadiumMinigameResultsScreen_StackDrop(Stack *stack, StackPage2 *ctrl, PlayerDrop *player) {
    f32 rem;
    f32 y;
    s32 row; // Set but never read; the ROM has the instructions.

    // The original makes this test too, and does not use its result
    if (player->coinOld % 20 == 0) {
        row = player->coinOld;
    }
    rem = player->coinNew % 20;
    if (rem == 0.0f) {
        y = -300.0f;
    } else {
        y = rem * 22.5f + 150.0f - 450.0f;
    }
    if (stack->pos.y > -300.0f && !(ctrl->flags & 0x10)) {
        if (-player->coinBonus > player->dropCount) {
            stack->pos.y -= 22.5f;
            player->dropCount++;
        }
        if (stack->pos.y <= y && -player->coinBonus == player->dropCount) {
            stack->pos.y = y;
            ctrl->flags |= 0x400;
        }
    } else {
        stack->pos.y = -300.0f;
        switch (stack->stackNo) {
            case 3:
                ctrl->flags |= 0x200;
                break;
            case 2:
                ctrl->flags |= 0x100;
                break;
            case 1:
                ctrl->flags |= 0x80;
                break;
            case 0:
                ctrl->flags |= 0x40;
                break;
        }
    }
    if (player->coinOld > 80 && player->coinOld - player->dropCount >= 80 && (player->coinOld - player->dropCount) % 20 == 0 && minigameStadiumMinigameResultsScreen_PageOld == ctrl->page && !(ctrl->flags & 0x10)) {
        ctrl->flags |= 0x10;
    } else {
        ctrl->flags &= ~0x10;
    }
    if (!(ctrl->flags & 0x10)) {
        minigameStadiumMinigameResultsScreen_PageOld = ctrl->page;
    }
}

// A stack grows when the stack before it is full.
void minigameStadiumMinigameResultsScreen_StackRiseMain(Stack *stack, u16 *flags, s32 player) {
    Hu3DModelAttrChange(stack->model, 4, 0);
    if (minigameStadiumMinigameResultsScreen_CoinLandF != 0) {
        switch (stack->stackNo) {
            case 0:
                minigameStadiumMinigameResultsScreen_StackRise(stack, flags, player);
                break;
            case 1:
            case 2:
            case 3:
                if ((*flags & minigameStadiumMinigameResultsScreen_StackFullTbl[stack->stackNo]) && !(*flags & 0x400)) {
                    minigameStadiumMinigameResultsScreen_StackRise(stack, flags, player);
                }
                break;
        }
        Hu3DModelPosSet(stack->model, stack->pos.x, stack->pos.y, stack->pos.z);
    }
}

// Puts one coin on a stack.
void minigameStadiumMinigameResultsScreen_StackRise(Stack *stack, StackPage *ctrl, PlayerRise *player) {
    s32 stackNum = stack->stackNo;
    s32 next;

    next = ctrl->page + 1;
    stackNum += next;

    if (stack->pos.y < 150.0f) {
        if (player->coinShown > player->riseCount) {
            stack->pos.y += 22.5f;
            if (player->coinBonus >= player->coinShown) {
                player->riseCount++;
            }
        }
        if (player->coinShown >= player->coinBonus && player->coinNew < stackNum * 20) {
            if (!(ctrl->flags & 0x10)) {
                ctrl->flags |= 0x400;
            }
        }
    } else {
        stack->pos.y = 150.0f;
        if (player->coinNew > stackNum * 20) {
            ctrl->flags |= minigameStadiumMinigameResultsScreen_StackFullTbl[stack->stackNo + 1];
            if ((ctrl->flags & 8) && player->coinNew > (ctrl->page + 4) * 20) {
                ctrl->flags |= 0x10;
                player->flags |= 0x40;
            }
        } else if (player->coinNew == stackNum * 20) {
            ctrl->flags |= minigameStadiumMinigameResultsScreen_StackFullTbl[stack->stackNo + 1];
            if (!(ctrl->flags & 0x10)) {
                ctrl->flags |= 0x400;
            }
        }
    }
}

// Sets up the camera.
void minigameStadiumMinigameResultsScreen_CameraInit(void) {
    s16 cameraNo;
    u8 viewNo;

    MBBackScaleProcKill();
    omCameraInit(1);
    cameraNo = omCameraViewAdd();
    viewNo = cameraNo & 0xFF;
    ScissorSet(viewNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(viewNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(cameraNo, 12.0f, 80.0f, 8000.0f);
    Center.x = -10.0f;
    Center.y = 420.0f;
    Center.z = -50.0f;
    CRot.x = -22.5f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 5000.0f;
}

// Waits for A or two seconds, then adds the coins to the player data. 30000 is the limit for the total.
void minigameStadiumMinigameResultsScreen_ExitWatch(omObjData *obj) {
    s32 done = 0;
    s32 i;

    if (minigameStadiumMinigameResultsScreen_EndF != 0) {
        for (i = 0; i < 4; i++) {
            if (ContBtn[i] & 0x8000) {
                done = 1;
                break;
            }
        }
        minigameStadiumMinigameResultsScreen_EndTime++;
        if (minigameStadiumMinigameResultsScreen_EndTime > 60) {
            done = 1;
        }
        if (done) {
            for (i = 0; i < 4; i++) {
                AdjustPlayerCoins(i, GwPlayer[i].coins_mg);
                GwPlayer[i].coins_total += GwPlayer[i].coins_mg;
                if (GwPlayer[i].coins_total > 30000) {
                    GwPlayer[i].coins_total = 30000;
                }
                if (GwPlayer[i].coins_total < -30000) {
                    GwPlayer[i].coins_total = -30000;
                }
            }
            InitFadeOut(0, 0x14);
            HuAudSeqFadeOut(0x28);
            obj->func_ptr = minigameStadiumMinigameResultsScreen_ExitMain;
        }
    }
}

// Frees everything and goes on when the fade is over.
void minigameStadiumMinigameResultsScreen_ExitMain(void) {
    if (WipeStatGet() != 1) {
        MBBackKill();
        MBBackClose();
        omOvlReturnEx(1);
    }
}

// Process of the coins that fall on the stacks of a winner. Five models are used again and again.
void minigameStadiumMinigameResultsScreen_CoinMain(void) {
    ResultPlayer *players[4];
    Object *objs[4]; // Set but never read; the ROM has the instructions.
    Vec3f pos;
    Vec2f screen;
    Process *process;
    ResultCoins *work;
    ResultProcess *parent;
    s32 bestPlayer;
    s32 sparkleNo;
    s32 count;
    s32 i;
    s32 j;

    while (minigameStadiumMinigameResultsScreen_StartF == 0) {
        HuPrcVSleep();
    }
    process = HuPrcCurrentGet();
    work = process->user_data;
    parent = process->relative->user_data;
    for (i = 0; i < 4; i++) {
        players[i] = parent->player[i]->user_data;
    }
    if (players[work->player]->coins > 0) {
        work->count = 1;
        for (i = 0; i < 10; i += 2) {
            work->ids[i] = Hu3DModelLink(minigameStadiumMinigameResultsScreen_CoinModel);
            Hu3DModelAttrChange(work->ids[i], 4, 0);
            work->ids[i + 1] = InitEspriteSlot(minigameStadiumMinigameResultsScreen_SparkleAnim, 0, 1);
            espPriSet(work->ids[i + 1], 16);
            espColorSet(work->ids[i + 1], 255, 255, 190);
            espDispOff(work->ids[i + 1]);
            work->x = minigameStadiumMinigameResultsScreen_StackPosTbl[work->player * 12];
            work->y[i] = i * 50.0f + 950.0f;
            work->z = 0.0f;
            Hu3DModelPosSet(work->ids[i], work->x, work->y[i], work->z);
            pos.x = work->x;
            pos.y = work->y[i] + 5.0f;
            pos.z = work->z;
            Convert3DTo2D(0, &pos, &screen);
            SetBasicSpritePos(work->ids[i + 1], screen.x, screen.y);
            espImageSet(work->ids[i + 1], 0);
            work->rot.x = work->rot.y = work->rot.z = 0.0f;
            Hu3DModelRotSet(work->ids[i], work->rot.x, work->rot.y, work->rot.z);
            work->scale.x = work->scale.y = work->scale.z = 1.2f;
            Hu3DModelScaleSet(work->ids[i], work->scale.x, work->scale.y, work->scale.z);
            SetBasicSpriteSize(work->ids[i + 1], 1.0f, 1.0f);
        }
        j = 0;
        for (i = 0; i < 4; i++) {
            if (players[i]->coins > players[j]->coins) {
                j = i;
            }
        }
        bestPlayer = j;
        for (i = 0; i < 4; i++) {
            objs[i] = parent->stack[i]->user_data;
        }
        sparkleNo = 0;
        while (1) {
            HuPrcVSleep();
            count = 10;
            if (players[work->player]->coins < 5) {
                count = players[work->player]->coins * 2;
            }
            for (i = 0; i < count; i += 2) {
                if (players[work->player]->flags & 0x100) {
                    espDispOff(work->ids[i + 1]);
                }
                if (work->y[i] <= players[work->player]->y + 100.0f) {
                    minigameStadiumMinigameResultsScreen_CoinLandF = 1;
                    Hu3DModelAttrChange(work->ids[i], 4, 4);
                    if (sparkleNo < 15) {
                        espImageSet(work->ids[i + 1], sparkleNo);
                        if (players[work->player]->flags & 0x100) {
                            espDispOff(work->ids[i + 1]);
                        } else {
                            ShowBasicSprite(work->ids[i + 1]);
                        }
                        sparkleNo += 2;
                    } else {
                        sparkleNo = 0;
                        work->y[i] = i * 50.0f + 950.0f;
                        Hu3DModelPosSet(work->ids[i], work->x, work->y[i], work->z);
                        pos.x = work->x;
                        pos.y = work->y[i] + 5.0f;
                        pos.z = work->z;
                        Convert3DTo2D(0, &pos, &screen);
                        SetBasicSpritePos(work->ids[i + 1], screen.x, screen.y);
                        espImageSet(work->ids[i + 1], 0);
                        espDispOff(work->ids[i + 1]);
                        if (players[work->player]->player == bestPlayer && minigameStadiumMinigameResultsScreen_CoinShown < players[work->player]->coins) {
                            PlaySound(0xFC);
                            minigameStadiumMinigameResultsScreen_CoinShown++;
                            for (j = 0; j < 4; j++) {
                                if (players[j]->coins > 0) {
                                    players[j]->shown++;
                                }
                            }
                        }
                        if (minigameStadiumMinigameResultsScreen_CoinShown >= players[work->player]->coins) {
                            players[work->player]->flags |= 0x100;
                        }
                    }
                    if (work->count >= players[work->player]->coins) {
                        players[work->player]->flags &= ~4;
                    }
                } else {
                    if (work->count < players[work->player]->coins) {
                        Hu3DModelAttrChange(work->ids[i], 4, 0);
                    }
                    if (work->y[i] == i * 50.0f + 950.0f) {
                        work->count++;
                    }
                    work->rot.y += 20.0f;
                    work->rot.z += 20.0f;
                    Hu3DModelRotSet(work->ids[i], work->rot.x + 10.0f, work->rot.y, work->rot.z);
                    work->y[i] -= 30.0f;
                    Hu3DModelPosSet(work->ids[i], work->x, work->y[i], work->z);
                    pos.x = work->x;
                    pos.z = work->z;
                    pos.y = work->y[i] + 5.0f;
                    Convert3DTo2D(0, &pos, &screen);
                    SetBasicSpritePos(work->ids[i + 1], screen.x, screen.y);
                    espDispOff(work->ids[i + 1]);
                }
            }
        }
    }
    while (1) {
        HuPrcVSleep();
    }
}
