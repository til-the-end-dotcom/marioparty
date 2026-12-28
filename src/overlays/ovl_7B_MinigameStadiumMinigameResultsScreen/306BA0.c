// Results of a minigame in Mini-Game Stadium: the players, who climb with their stacks or fall with them.

#include "common.h"
#include "306BA0.h"

typedef struct PlayerInitWork {
/* 0x00 */ s8 playerNo;
/* 0x01 */ s8 rank;
/* 0x02 */ s16 flags;
/* 0x04 */ s8 jumpEndF;
/* 0x05 */ char pad_05[0x1];
/* 0x06 */ u16 coinOld;
/* 0x08 */ u16 coinBonus;
/* 0x0A */ s16 coinNew;
/* 0x0C */ f32 posX;
/* 0x10 */ f32 posY;
/* 0x14 */ f32 posZ;
/* 0x18 */ f32 unk_18;
/* 0x1C */ f32 unk_1C;
/* 0x20 */ f32 unk_20;
/* 0x24 */ char pad_24[0x4C];
/* 0x70 */ s32 coinShown;
/* 0x74 */ s32 riseCount;
/* 0x78 */ s16 dropCount;
/* 0x7A */ s8 seF;
} PlayerInitWork;

void minigameStadiumMinigameResultsScreen_PlayerPosCalc(void *arg0, PlayerStart *arg1);

typedef struct PlayerJump {
/* 0x00 */ s8 playerNo;
/* 0x01 */ char pad_01[0x1];
/* 0x02 */ u16 flags;
/* 0x04 */ s8 jumpEndF;
/* 0x05 */ char pad_05[0x7];
/* 0x0C */ f32 posX;
/* 0x10 */ f32 posY;
/* 0x14 */ f32 posZ;
/* 0x18 */ char pad_18[0xC];
/* 0x24 */ s16 model;
/* 0x26 */ char pad_26[0x2A];
/* 0x50 */ s16 waitMot;
/* 0x52 */ char pad_52[0x6];
/* 0x58 */ s16 jumpMot;
} PlayerJump;

f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);
extern f32 minigameStadiumMinigameResultsScreen_JumpAngle;
extern f32 minigameStadiumMinigameResultsScreen_JumpSpeed;
extern f32 minigameStadiumMinigameResultsScreen_JumpHeight;

typedef struct PlayerClimbMot {
/* 0x00 */ char pad_00[0x24];
/* 0x24 */ s16 model;
/* 0x26 */ char pad_26[0x2C];
/* 0x52 */ s16 climbMot;
} PlayerClimbMot;

typedef struct PlayerWaitMot {
/* 0x00 */ char pad_00[0x24];
/* 0x24 */ s16 model;
/* 0x26 */ char pad_26[0x2A];
/* 0x50 */ s16 waitMot;
} PlayerWaitMot;

void minigameStadiumMinigameResultsScreen_PlayerEndMotSet(PlayerEnd *arg0);
s8 minigameStadiumMinigameResultsScreen_MgLoseCheck(void);
void espColorSet(u16 spriteId, s32 r, s32 g, s32 b);
void espImageSet(u16 spriteId, s16 frame);

static inline s16 GetRowInPage(s16 row) {
    return row % 20;
}

void minigameStadiumMinigameResultsScreen_PlayerClimbMotSet(PlayerClimbMot *arg0);
void minigameStadiumMinigameResultsScreen_PlayerClimb(PlayerClimb *arg0);
void minigameStadiumMinigameResultsScreen_PlayerJump(PlayerJump *arg0);
void minigameStadiumMinigameResultsScreen_PlayerWaitMotSet(PlayerWaitMot *arg0);
void minigameStadiumMinigameResultsScreen_BonusNumDraw(ResultNumber *work);
void minigameStadiumMinigameResultsScreen_PlayerModelInit(PlayerModel *arg0);
void minigameStadiumMinigameResultsScreen_PlayerSprInit(PlayerSprite *arg0);
void minigameStadiumMinigameResultsScreen_PlayerWorkInit(PlayerInitWork *arg0);
void minigameStadiumMinigameResultsScreen_PlayerRankCalc(PlayerRank *arg0);
void minigameStadiumMinigameResultsScreen_PlayerPosInit(s32 arg0, s32 arg1);
void minigameStadiumMinigameResultsScreen_PlayerDigitCalc(PlayerDigit *arg0);
void minigameStadiumMinigameResultsScreen_PlayerWait(PlayerEnd *arg0);
void minigameStadiumMinigameResultsScreen_RankLastCalc(PlayerRank *arg0);
void minigameStadiumMinigameResultsScreen_PlayerFall(PlayerFall *arg0, u16 *button);
void minigameStadiumMinigameResultsScreen_PlayerEndMain(PlayerEnd *arg0);

// Process of one player.
void minigameStadiumMinigameResultsScreen_PlayerMain(void) {
    PlayerWork *players[4];
    ParentWork2 *parent;
    u16 *stackFlags;
    PlayerWork *work;
    Process *process;
    s32 i;

    process = HuPrcCurrentGet();
    work = process->user_data;
    parent = process->relative->user_data;
    stackFlags = parent->stack[work->playerNo]->user_data;
    minigameStadiumMinigameResultsScreen_PlayerModelInit((void *) work);
    minigameStadiumMinigameResultsScreen_PlayerSprInit((void *) work);
    minigameStadiumMinigameResultsScreen_PlayerWorkInit((void *) work);
    HuPrcSleep(2);
    minigameStadiumMinigameResultsScreen_PlayerRankCalc((void *) work);
    minigameStadiumMinigameResultsScreen_RankLastCalc(work);
    minigameStadiumMinigameResultsScreen_PlayerPosInit(work, stackFlags);
    Hu3DModelPosSet(work->model, work->posX, work->posY, work->posZ);
    Hu3DModelPosSet(work->nameModel, minigameStadiumMinigameResultsScreen_PlayerPosX2[work->playerNo], 0.0f, 0.0f);
    Hu3DModelScaleSet(work->model, 1.0f, 1.0f, 1.0f);
    minigameStadiumMinigameResultsScreen_PlayerDigitCalc((void *) work);
    while (work->flags == 0) {
        HuPrcVSleep();
        minigameStadiumMinigameResultsScreen_PlayerWait((void *) work);
    }
    if (work->flags & 1) {
        while (!(work->flags & 0x100)) {
            HuPrcVSleep();
            minigameStadiumMinigameResultsScreen_PlayerClimbMotSet((void *) work);
            minigameStadiumMinigameResultsScreen_PlayerClimb((void *) work);
            while (work->flags & 0x40) {
                HuPrcVSleep();
                minigameStadiumMinigameResultsScreen_PlayerJump((void *) work);
            }
            if (work->flags & 0x100) {
                minigameStadiumMinigameResultsScreen_PlayerWaitMotSet((void *) work);
            }
            if ((*stackFlags & 0x400) && !(work->flags & 0x40) && (work->flags & 0x100)) {
                break;
            }
        }
    } else if (work->flags & 2) {
        while (work->flags == 2) {
            HuPrcVSleep();
            minigameStadiumMinigameResultsScreen_PlayerDigitCalc((void *) work);
            minigameStadiumMinigameResultsScreen_PlayerFall(work, stackFlags);
            if ((*stackFlags & 0x400) && !(work->flags & 0x40)) {
                break;
            }
        }
    }
    work->flags |= 0x80;
    if (work->seF == 0) {
        HuAudFXPlayPlayerChecked(0x54, work->playerNo);
        work->seF = 1;
    }
    while (!(work->flags & 0x200)) {
        HuPrcVSleep();
        if (work->flags & 0x80) {
            work->flags |= 0x200;
        }
    }
    while (!(work->flags & 0x800)) {
        HuPrcVSleep();
        minigameStadiumMinigameResultsScreen_BonusNumDraw((void *) work);
        minigameStadiumMinigameResultsScreen_PlayerEndMain(work);
    }
    for (i = 0; i < 4; i++) {
        process = parent->player[i];
        players[i] = process->user_data;
    }
    if ((players[0]->flags & 0x800) && (players[1]->flags & 0x800) && (players[2]->flags & 0x800) && (players[3]->flags & 0x800)) {
        minigameStadiumMinigameResultsScreen_EndF = 1;
    }
    while (1) {
        HuPrcVSleep();
    }
}

// Loads the models and motions of a player.
void minigameStadiumMinigameResultsScreen_PlayerModelInit(PlayerModel *player) {
    u8 charNo = GwPlayer[player->playerNo].character;
    s32 mode = 0x2DD;

    player->model = LoadFormFile((minigameStadiumMinigameResultsScreen_CharFileTbl.dir[charNo] << 16) | 0x9F, 0x2DD);
    player->waitMot = Hu3DModelLink(player->model);
    player->climbMot = LoadFormFile((minigameStadiumMinigameResultsScreen_CharFileTbl.dir[charNo] << 16) | 0x74, 0x2DD);
    player->winMot = LoadFormFile((minigameStadiumMinigameResultsScreen_CharFileTbl.dir[charNo] << 16) | 0xF, 0x2DD);
    if (charNo == 5) {
        player->loseMot = LoadFormFile((minigameStadiumMinigameResultsScreen_CharFileTbl.dir[5] << 16) | 0x3E, mode);
    } else {
        player->loseMot = LoadFormFile((minigameStadiumMinigameResultsScreen_CharFileTbl.dir[charNo] << 16) | 0x3F, mode);
    }
    player->jumpMot = LoadFormFile((minigameStadiumMinigameResultsScreen_CharFileTbl.dir[charNo] << 16) | 5, mode);
    player->nameModel = ModelRead(minigameStadiumMinigameResultsScreen_CharFileTbl.nameFile[charNo] | 0xC0000, mode);
    Hu3DModelPosSet(player->nameModel, minigameStadiumMinigameResultsScreen_PlayerPosX2[player->playerNo], 0.0f, 100.0f);
    Hu3DModelScaleSet(player->nameModel, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrChange(player->nameModel, 4, 0);
}

// Creates the sprites of a player.
void minigameStadiumMinigameResultsScreen_PlayerSprInit(PlayerSprite *player) {
    s32 i;

    player->plusSprite = InitEspriteSlot(minigameStadiumMinigameResultsScreen_PlusAnim, 0, 1);
    espPriSet(player->plusSprite, 0x10);
    SetBasicSpriteSize(player->plusSprite, 1.0f, 1.0f);
    espTPLvlSet(player->plusSprite, 0xC0);
    espDispOff(player->plusSprite);
    player->minusSprite = InitEspriteSlot(minigameStadiumMinigameResultsScreen_MinusAnim, 0, 1);
    espPriSet(player->minusSprite, 0x10);
    SetBasicSpriteSize(player->minusSprite, 1.0f, 1.0f);
    espTPLvlSet(player->minusSprite, 0xC0);
    espDispOff(player->minusSprite);
    for (i = 0; i < 4; i++) {
        player->plusDigits[i] = InitEspriteSlot(minigameStadiumMinigameResultsScreen_DigitAnim, 0, 1);
        espPriSet(player->plusDigits[i], 1);
        espColorSet(player->plusDigits[i], 0, 0, 0x80);
        SetBasicSpriteSize(player->plusDigits[i], 1.0f, 1.0f);
        espTPLvlSet(player->plusDigits[i], 0xFF);
        espDispOff(player->plusDigits[i]);
    }
    for (i = 0; i < 4; i++) {
        player->minusDigits[i] = InitEspriteSlot(minigameStadiumMinigameResultsScreen_DigitAnim, 0, 1);
        espPriSet(player->minusDigits[i], 1);
        espColorSet(player->minusDigits[i], 0x80, 0, 0);
        SetBasicSpriteSize(player->minusDigits[i], 1.0f, 1.0f);
        espTPLvlSet(player->minusDigits[i], 0xFF);
        espDispOff(player->minusDigits[i]);
    }
    for (i = 0; i < 3; i++) {
        player->coinSprite[i] = InitEspriteSlot(minigameStadiumMinigameResultsScreen_CoinDigitAnim, 0, 1);
    }
}

// Limits the change so that the player ends with 0 to 999 coins.
void minigameStadiumMinigameResultsScreen_PlayerWorkInit(PlayerInitWork *player) {
    s16 coin2;
    s16 coinNew;
    s16 coin;
    s16 unused;
    u16 bonus;

    player->posX = player->posZ = player->unk_18 = player->unk_1C = player->unk_20 = 0.0f;
    player->posY = 150.0f;
    player->rank = 1;
    player->seF = 0;
    player->flags = 0;
    player->jumpEndF = 0;
    player->riseCount = 0;
    player->coinShown = 0;
    player->coinOld = GwPlayer[player->playerNo].coins;
    bonus = GwPlayer[player->playerNo].coins_mg;
    player->coinBonus = bonus;
    coin = player->coinOld;
    if ((coin + (s16) bonus) < 0) {
        if (coin == 0) {
            player->coinBonus = 0;
        } else {
            player->coinBonus = -player->coinOld;
        }
    } else {
        coin2 = player->coinOld;
        if ((coin2 + (s16) player->coinBonus) >= 0x3E8) {
            player->coinBonus = 0x3E7 - coin2;
        }
    }
    coinNew = player->coinOld + player->coinBonus;
    player->coinNew = coinNew;
    if ((coinNew << 0x10) <= 0) {
        player->coinNew = 0;
    } else if (player->coinNew >= 0x3E8) {
        player->coinNew = 0x3E7;
    }
    player->dropCount = 0;
}

// Adds 1 to the rank for every player with a bigger coinBonus.
void minigameStadiumMinigameResultsScreen_PlayerRankCalc(PlayerRank *player) {
    PlayerRank *players[4];
    PlayerObjs *parent = HuPrcCurrentGet()->relative->user_data;
    Object *obj;
    PlayerRank *self;
    s32 i;
    u8 rank;

    for (i = 0; i < 4; i++) {
        obj = parent->player[i];
        players[i] = obj->unk_8C;
    }
    for (i = 0, rank = 0; i < 4; i++) {
        self = players[player->playerNo];
        if (self != players[i]) {
            if (self->coinBonus < players[i]->coinBonus) {
                rank++;
            }
        }
    }
    player->rank = rank + player->rank;
}

// Sets RankLast to the lowest place that a player has.
void minigameStadiumMinigameResultsScreen_RankLastCalc(PlayerRank *player) {
    PlayerRank *players[4];
    PlayerObjs *parent = HuPrcCurrentGet()->relative->user_data;
    Object *obj;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = parent->player[i];
        players[i] = obj->unk_8C;
    }
    i = 0;
    minigameStadiumMinigameResultsScreen_RankLast = 1;
    for (; i < 4; i++) {
        if (minigameStadiumMinigameResultsScreen_RankLast < players[i]->rank) {
            minigameStadiumMinigameResultsScreen_RankLast = players[i]->rank;
        }
    }
}

void minigameStadiumMinigameResultsScreen_PlayerPosInit(s32 player, s32 stackFlags) {
    minigameStadiumMinigameResultsScreen_PlayerPosCalc(stackFlags, player);
}

// Puts the player on top of the last stack.
void minigameStadiumMinigameResultsScreen_PlayerPosCalc(void *stackFlags, PlayerStart *player) {
    f32 rest;

    if (player->coinOld < 81) {
        if (player->coinOld < 21) {
            player->pos.x = minigameStadiumMinigameResultsScreen_PlayerPosX2[player->playerNo];
            player->pos.z = -50.0f;
            if (player->coinOld == 20) {
                player->pos.y = 600.0f;
            } else {
                rest = player->coinOld % 20;
                player->pos.y = rest * 22.5f + 150.0f;
            }
        } else if (player->coinOld < 41) {
            player->pos.x = minigameStadiumMinigameResultsScreen_PlayerPosX2[player->playerNo] + 50.0f;
            player->pos.z = 0.0f;
            if (player->coinOld == 40) {
                player->pos.y = 600.0f;
            } else {
                rest = player->coinOld % 20;
                player->pos.y = rest * 22.5f + 150.0f;
            }
        } else if (player->coinOld < 61) {
            player->pos.x = minigameStadiumMinigameResultsScreen_PlayerPosX2[player->playerNo] - 50.0f;
            player->pos.z = 0.0f;
            if (player->coinOld == 60) {
                player->pos.y = 600.0f;
            } else {
                rest = player->coinOld % 20;
                player->pos.y = rest * 22.5f + 150.0f;
            }
        } else if (player->coinOld < 81) {
            player->pos.x = minigameStadiumMinigameResultsScreen_PlayerPosX2[player->playerNo];
            player->pos.z = 50.0f;
            if (player->coinOld == 80) {
                player->pos.y = 600.0f;
            } else {
                rest = player->coinOld % 20;
                player->pos.y = rest * 22.5f + 150.0f;
            }
        }
    } else {
        player->pos.x = minigameStadiumMinigameResultsScreen_PlayerPosX2[player->playerNo];
        player->pos.z = 50.0f;
        rest = player->coinOld % 20;
        if (rest == 0.0f) {
            player->pos.y = 600.0f;
        } else {
            player->pos.y = rest * 22.5f + 150.0f;
        }
    }
}

void minigameStadiumMinigameResultsScreen_PlayerWait(PlayerEnd *player) {
    Hu3DModelAttrChange(player->model, 4, 0);
    Hu3DMotionAttrChange(player->model, 2, 2);
}

// Splits the coins into digits.
void minigameStadiumMinigameResultsScreen_PlayerDigitCalc(PlayerDigit *player) {
    s32 value;
    s16 rest;

    if (player->coinBonus < 0) {
        value = -player->coinBonus;
    } else {
        value = player->coinBonus;
    }
    player->digit1 = value / 100;
    rest = value % 100;
    player->digit2 = rest / 10;
    player->digit3 = rest % 10;
}

// Lifts the player with the growing stack.
void minigameStadiumMinigameResultsScreen_PlayerClimb(PlayerClimb *player) {
    f32 goal = GetRowInPage(player->coinNew) * 22.5f + 150.0f;

    if (player->coinShown > player->riseCount) {
        player->pos.y += 22.5f;
    }
    if (GetRowInPage(player->coinOld) + player->coinBonus < 20) {
        if (player->pos.y > goal) {
            player->pos.y = goal;
        }
        if (GetRowInPage(player->coinOld) == 0 && player->coinOld != 0) {
            player->pos.y = 600.0f;
        }
    } else if (player->pos.y > 600.0f) {
        player->pos.y = 600.0f;
    }
    Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
}

// Lowers the player with the shrinking stack.
void minigameStadiumMinigameResultsScreen_PlayerFall(PlayerFall *player, u16 *stackFlags) {
    f32 goal = GetRowInPage(player->coinNew) * 22.5f + 150.0f;

    player->pos.y -= 22.5f;
    if (-player->coinBonus >= 20) {
        if (player->pos.y < 150.0f) {
            player->pos.y = 150.0f;
        }
    } else if (GetRowInPage(player->coinOld) > 0 && GetRowInPage(player->coinOld) < GetRowInPage(player->coinNew)) {
        if (player->pos.y < 150.0f) {
            player->pos.y = 150.0f;
        }
    } else if (player->pos.y <= goal) {
        player->pos.y = goal;
    }
    Hu3DModelPosSet(player->model, player->pos.x, player->pos.y, player->pos.z);
}

// The player jumps from a full stack to the next one.
void minigameStadiumMinigameResultsScreen_PlayerJump(PlayerJump *player) {
    f32 posZ;
    f32 angle;
    f32 time;
    f32 posX;
    f32 goalX;
    s16 mot;
    s16 mot2;
    s16 mot3;

    if (player->posX == (minigameStadiumMinigameResultsScreen_PlayerPosX2[player->playerNo] - 50.0f)) {
        if ((player->posZ == -50.0f) && (player->jumpEndF == 1)) {
            minigameStadiumMinigameResultsScreen_JumpAngle = 0.0f;
            minigameStadiumMinigameResultsScreen_JumpSpeed = 10.0f;
            minigameStadiumMinigameResultsScreen_JumpHeight = 100.0f;
            player->posY = 600.0f;
            mot = Hu3DModelMotionGet(player->model);
            if (mot != Hu3DModelMotionGet(player->waitMot)) {
                Hu3DMotionShiftSet(player->model, Hu3DModelMotionGet(player->waitMot), 0, 8, 0);
            }
            Hu3DModelPosSet(player->model, player->posX, player->posY, player->posZ);
            player->jumpEndF = 0;
            player->flags = player->flags & 0xFFBF;
            return;
        }
    }
    posX = player->posX - 10.0f;
    player->posX = posX;
    goalX = minigameStadiumMinigameResultsScreen_PlayerPosX2[player->playerNo] - 50.0f;
    if (posX < goalX) {
        player->posX = goalX;
    }
    posZ = player->posZ - 10.0f;
    player->posZ = posZ;
    if (posZ < -50.0f) {
        player->posZ = -50.0f;
    }
    angle = minigameStadiumMinigameResultsScreen_JumpAngle + minigameStadiumMinigameResultsScreen_JumpSpeed;
    minigameStadiumMinigameResultsScreen_JumpAngle = angle;
    if (angle > 180.0f) {
        minigameStadiumMinigameResultsScreen_JumpAngle = 180.0f;
    }
    Hu3DModelPosSet(player->model, player->posX, (sindf(minigameStadiumMinigameResultsScreen_JumpAngle) * minigameStadiumMinigameResultsScreen_JumpHeight) + player->posY, player->posZ);
    mot2 = Hu3DModelMotionGet(player->model);
    if (mot2 != Hu3DModelMotionGet(player->jumpMot)) {
        Hu3DMotionShiftSet(player->model, Hu3DModelMotionGet(player->jumpMot), 0, 8, 0);
    }
    mot3 = Hu3DModelMotionGet(player->model);
    if (mot3 == Hu3DModelMotionGet(player->jumpMot)) {
        time = Hu3DMotionTimeGet(player->model);
        if (Hu3DModelMotionMaxTimeGet(player->model) <= time) {
            player->jumpEndF = 1;
        }
    }
}

// Shows the won coins above the player or the lost coins below, with a sign.
void minigameStadiumMinigameResultsScreen_BonusNumDraw(ResultNumber *work) {
    Vec3f pos;
    Vec2f screen;
    f32 x;
    s32 i;

    if (work->number > 0) {
        work->digits[0] = 11;
        pos.x = work->x;
        pos.y = work->y + 220.0f;
        pos.z = work->z;
        Convert3DTo2D(0, &pos, &screen);
        SetBasicSpritePos(work->plusSprite, screen.x, screen.y);
        ShowBasicSprite(work->plusSprite);
        if (work->digits[1] == 0 && work->digits[2] == 0) {
            for (i = 0, x = -25.0f; i < 4; i++, x += 12.5f) {
                if (i != 1 && i != 2) {
                    pos.x = x + work->x;
                    pos.y = work->y + 230.0f;
                    pos.z = work->z;
                    Convert3DTo2D(0, &pos, &screen);
                    SetBasicSpritePos(work->plusDigits[i], screen.x, screen.y);
                    espImageSet(work->plusDigits[i], work->digits[i]);
                    espTPLvlSet(work->plusDigits[i], 255);
                    ShowBasicSprite(work->plusDigits[i]);
                }
            }
        } else if (work->digits[1] == 0 && work->digits[2] != 0) {
            for (i = 0; i < 4; i++) {
                if (i != 1) {
                    pos.y = work->y + 230.0f;
                    pos.z = work->z;
                    if (i == 0) {
                        pos.x = work->x - 50.0f;
                    } else if (i == 2) {
                        pos.x = work->x;
                    } else if (i == 3) {
                        pos.x = work->x + 50.0f;
                    }
                    Convert3DTo2D(0, &pos, &screen);
                    SetBasicSpritePos(work->plusDigits[i], screen.x, screen.y);
                    espImageSet(work->plusDigits[i], work->digits[i]);
                    espTPLvlSet(work->plusDigits[i], 255);
                    ShowBasicSprite(work->plusDigits[i]);
                }
            }
        } else if (work->digits[1] != 0) {
            for (i = 0, x = -75.0f; i < 4; i++, x += 50.0f) {
                pos.x = x + work->x;
                pos.y = work->y + 230.0f;
                pos.z = work->z;
                Convert3DTo2D(0, &pos, &screen);
                SetBasicSpritePos(work->plusDigits[i], screen.x, screen.y);
                espImageSet(work->plusDigits[i], work->digits[i]);
                espTPLvlSet(work->plusDigits[i], 255);
                ShowBasicSprite(work->plusDigits[i]);
            }
        }
    } else if (work->number < 0) {
        work->digits[0] = 12;
        pos.x = work->x;
        pos.y = work->y - 50.0f;
        pos.z = work->z;
        Convert3DTo2D(0, &pos, &screen);
        SetBasicSpritePos(work->minusSprite, screen.x, screen.y);
        ShowBasicSprite(work->minusSprite);
        if (work->digits[1] == 0 && work->digits[2] == 0) {
            for (i = 0, x = -25.0f; i < 4; i++, x += 12.5f) {
                if (i != 1 && i != 2) {
                    pos.x = x + work->x;
                    pos.y = work->y - 70.0f;
                    pos.z = work->z;
                    Convert3DTo2D(0, &pos, &screen);
                    SetBasicSpritePos(work->minusDigits[i], screen.x, screen.y);
                    espImageSet(work->minusDigits[i], work->digits[i]);
                    espPriSet(work->minusDigits[i], 1);
                    espTPLvlSet(work->minusDigits[i], 255);
                    ShowBasicSprite(work->minusDigits[i]);
                }
            }
        } else if (work->digits[1] == 0 && work->digits[2] != 0) {
            for (i = 0; i < 4; i++) {
                if (i != 1) {
                    pos.y = work->y - 70.0f;
                    pos.z = work->z;
                    if (i == 0) {
                        pos.x = work->x - 50.0f;
                    } else if (i == 2) {
                        pos.x = work->x;
                    } else if (i == 3) {
                        pos.x = work->x + 50.0f;
                    }
                    Convert3DTo2D(0, &pos, &screen);
                    SetBasicSpritePos(work->minusDigits[i], screen.x, screen.y);
                    espImageSet(work->minusDigits[i], work->digits[i]);
                    espPriSet(work->minusDigits[i], 1);
                    espTPLvlSet(work->minusDigits[i], 255);
                    ShowBasicSprite(work->minusDigits[i]);
                }
            }
        } else if (work->digits[1] != 0) {
            for (i = 0, x = -75.0f; i < 4; i++, x += 50.0f) {
                pos.x = x + work->x;
                pos.y = work->y - 70.0f;
                pos.z = work->z;
                Convert3DTo2D(0, &pos, &screen);
                SetBasicSpritePos(work->minusDigits[i], screen.x, screen.y);
                espImageSet(work->minusDigits[i], work->digits[i]);
                espPriSet(work->minusDigits[i], 1);
                espTPLvlSet(work->minusDigits[i], 255);
                ShowBasicSprite(work->minusDigits[i]);
            }
        }
    }
    work->flags |= 0x400;
}

// Changes the motion when the result is there.
void minigameStadiumMinigameResultsScreen_PlayerEndMain(PlayerEnd *player) {
    Process *process = HuPrcCurrentGet();
    PlayerEnd *self = process->user_data;
    PlayerObjs *parent = process->relative->user_data;
    Object *obj;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = parent->player[i];
        minigameStadiumMinigameResultsScreen_PlayerEndPtr[i] = obj->unk_8C;
    }
    if (self->flags & 0x400) {
        minigameStadiumMinigameResultsScreen_PlayerEndMotSet(self);
    }
}

void minigameStadiumMinigameResultsScreen_PlayerClimbMotSet(PlayerClimbMot *player) {
    s16 mot;

    mot = Hu3DModelMotionGet(player->model);
    if (mot != Hu3DModelMotionGet(player->climbMot)) {
        Hu3DMotionShiftSet(player->model, Hu3DModelMotionGet(player->climbMot), 0, 8, 2);
    }
}

void minigameStadiumMinigameResultsScreen_PlayerWaitMotSet(PlayerWaitMot *player) {
    s16 mot;

    mot = Hu3DModelMotionGet(player->model);
    if (mot != Hu3DModelMotionGet(player->waitMot)) {
        Hu3DMotionShiftSet(player->model, Hu3DModelMotionGet(player->waitMot), 0, 8, 2);
    }
}

// Winners cheer and losers are sad, for 90 frames.
void minigameStadiumMinigameResultsScreen_PlayerEndMotSet(PlayerEnd *player) {
    s8 loseF = minigameStadiumMinigameResultsScreen_MgLoseCheck();

    if (player->coinBonus > 0) {
        if (Hu3DModelMotionGet(player->model) != Hu3DModelMotionGet(player->winMot)) {
            Hu3DMotionShiftSet(player->model, Hu3DModelMotionGet(player->winMot), 0, 8, 0);
        }
        HuPrcVSleep();
    } else if (player->coinBonus < 0) {
        if (Hu3DModelMotionGet(player->model) != Hu3DModelMotionGet(player->loseMot)) {
            Hu3DMotionShiftSet(player->model, Hu3DModelMotionGet(player->loseMot), 0, 8, 0);
        }
        HuPrcVSleep();
    } else if (loseF == 0) {
        if (player->coinBonus < 0) {
            if (Hu3DModelMotionGet(player->model) != Hu3DModelMotionGet(player->loseMot)) {
                Hu3DMotionShiftSet(player->model, Hu3DModelMotionGet(player->loseMot), 0, 8, 0);
            }
            HuPrcVSleep();
        }
    }
    minigameStadiumMinigameResultsScreen_EndWait++;
    if (minigameStadiumMinigameResultsScreen_EndWait > 90U) {
        player->flags |= 0x800;
    }
}
