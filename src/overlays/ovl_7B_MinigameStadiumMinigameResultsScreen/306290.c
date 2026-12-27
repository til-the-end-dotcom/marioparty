// Results of a minigame in Mini-Game Stadium: background and the coin number of each player.

#include "common.h"
#include "306290.h"

extern s16 minigameStadiumMinigameResultsScreen_HiddenAnim;

void espImageSet(u16, s16);
void MBBoardBackCreate(void);
void MBBackTPLvlSet(s32 arg0);
void minigameStadiumMinigameResultsScreen_CameraInit(void);
void minigameStadiumMinigameResultsScreen_HiddenSpriteCreate(void);
void minigameStadiumMinigameResultsScreen_CoinNumMain(PlayerNumber *arg0, s32 arg1);
void minigameStadiumMinigameResultsScreen_PanelScale(PanelWork *arg0, s32 arg1, s8 arg2);
void minigameStadiumMinigameResultsScreen_HiddenSpriteMain(void);

// Process of the background and the numbers.
void minigameStadiumMinigameResultsScreen_BackMain(void) {
    PlayerProcess *players[4];
    Process *process;
    s32 i;
    s32 j;
    s32 k;

    process = HuPrcCurrentGet();
    minigameStadiumMinigameResultsScreen_BackPtr = process->user_data;
    minigameStadiumMinigameResultsScreen_PlayerProcessPtr = process->relative->user_data;
    for (i = 0; i < 4; i++) {
        players[i] = minigameStadiumMinigameResultsScreen_PlayerProcessPtr->player[i];
        minigameStadiumMinigameResultsScreen_PlayerBonusPtr[i] = (PlayerBonus *) players[i]->work;
    }
    LoadBackgroundData(D_FE2310);
    MBBoardBackCreate();
    MBBackTPLvlSet(128);
    minigameStadiumMinigameResultsScreen_CameraInit();
    minigameStadiumMinigameResultsScreen_BackPtr->model[0] = ModelRead(0xC000A, 0x80099);
    for (i = 1, j = 5, k = 0; i < 5; i++, j++, k++) {
        minigameStadiumMinigameResultsScreen_BackPtr->model[i] = Hu3DModelLink(minigameStadiumMinigameResultsScreen_BaseModel);
        if (minigameStadiumMinigameResultsScreen_PlayerBonusPtr[k]->coinBonus > 0) {
            minigameStadiumMinigameResultsScreen_BackPtr->model[j] = Hu3DModelLink(minigameStadiumMinigameResultsScreen_PanelModel);
        } else {
            minigameStadiumMinigameResultsScreen_BackPtr->model[j] = Hu3DModelLink(minigameStadiumMinigameResultsScreen_PanelLoseModel);
        }
    }
    Hu3DModelPosSet(minigameStadiumMinigameResultsScreen_BackPtr->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(minigameStadiumMinigameResultsScreen_BackPtr->model[0], 1.0f, 1.0f, 1.0f);
    minigameStadiumMinigameResultsScreen_BackPtr->scaleEndF = 0;
    for (i = 1, j = 5, k = 0; i < 5; i++, j++, k++) {
        Hu3DModelPosSet(minigameStadiumMinigameResultsScreen_BackPtr->model[i], minigameStadiumMinigameResultsScreen_PlayerPosX[k], 0.0f, 0.0f);
        Hu3DModelScaleSet(minigameStadiumMinigameResultsScreen_BackPtr->model[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrChange(minigameStadiumMinigameResultsScreen_BackPtr->model[i], 4, 0);
        Hu3DModelPosSet(minigameStadiumMinigameResultsScreen_BackPtr->model[j], minigameStadiumMinigameResultsScreen_PlayerPosX[k], 0.0f, 150.0f);
        minigameStadiumMinigameResultsScreen_BackPtr->panelScale[k].x = 0.1f;
        minigameStadiumMinigameResultsScreen_BackPtr->panelScale[k].y = minigameStadiumMinigameResultsScreen_BackPtr->panelScale[k].z = 1.0f;
        Hu3DModelScaleSet(minigameStadiumMinigameResultsScreen_BackPtr->model[j], minigameStadiumMinigameResultsScreen_BackPtr->panelScale[k].x, minigameStadiumMinigameResultsScreen_BackPtr->panelScale[k].y, minigameStadiumMinigameResultsScreen_BackPtr->panelScale[k].z);
    }
    minigameStadiumMinigameResultsScreen_HiddenSpriteCreate();
    for (i = 0; i < 4; i++) {
        minigameStadiumMinigameResultsScreen_CoinNumMain((PlayerNumber *) minigameStadiumMinigameResultsScreen_PlayerBonusPtr[i], i);
    }
    HuPrcSleep(16);
    SetFadeInTypeAndTime(0, 16);
    minigameStadiumMinigameResultsScreen_StartF = 1;
    while (1) {
        HuPrcVSleep();
        for (i = 0; i < 4; i++) {
            minigameStadiumMinigameResultsScreen_CoinNumMain((PlayerNumber *) minigameStadiumMinigameResultsScreen_PlayerBonusPtr[i], i);
        }
        for (i = 0; i < 4; i++) {
            if (minigameStadiumMinigameResultsScreen_PlayerBonusPtr[i]->coinBonus != 0) {
                minigameStadiumMinigameResultsScreen_PanelScale((PanelWork *) minigameStadiumMinigameResultsScreen_BackPtr, i, 1);
            }
        }
        minigameStadiumMinigameResultsScreen_HiddenSpriteMain();
    }
}

void minigameStadiumMinigameResultsScreen_HiddenSpriteCreate(void) {
    minigameStadiumMinigameResultsScreen_HiddenSprite = InitEspriteSlot(minigameStadiumMinigameResultsScreen_HiddenAnim, 0, 1);
    espPriSet(minigameStadiumMinigameResultsScreen_HiddenSprite, 0x10);
    SetBasicSpriteSize(minigameStadiumMinigameResultsScreen_HiddenSprite, 1.0f, 1.0f);
    espDispOff(minigameStadiumMinigameResultsScreen_HiddenSprite);
    SetBasicSpritePos(minigameStadiumMinigameResultsScreen_HiddenSprite, 0x118, 0x28);
}

// Shows a hidden picture in the corner while up, Z, L and R are held.
void minigameStadiumMinigameResultsScreen_HiddenSpriteMain(void) {
    if ((HuPadBtn.button & 0x2830) == 0x2830) {
        ShowBasicSprite(minigameStadiumMinigameResultsScreen_HiddenSprite);
        return;
    }
    espDispOff(minigameStadiumMinigameResultsScreen_HiddenSprite);
}

// Shows the number of coins. It rolls through random digits until the player has got all coins.
void minigameStadiumMinigameResultsScreen_CoinNumMain(PlayerNumber *player, s32 playerNo) {
    Vec3f pos;
    Vec2f screen;
    f32 x;
    s32 i;
    u32 value;
    s16 rest;

    HuPrcCurrentGet();
    if (!(player->flags & 0x80)) {
        for (i = 0, x = -65.0f; i < 3; i++, x += 65.0f) {
            value = (u32) (rand8() * 5) >> 7;
            pos.x = x + minigameStadiumMinigameResultsScreen_PlayerPosX[playerNo];
            pos.y = 75.0f;
            pos.z = 100.0f;
            Convert3DTo2D(0, &pos, &screen);
            SetBasicSpritePos(player->sprite[i], screen.x, screen.y);
            espImageSet(player->sprite[i], (u8) value);
            espPriSet(player->sprite[i], 0x11);
            ShowBasicSprite(player->sprite[i]);
        }
    } else {
        if (player->coinNew >= 1000) {
            player->digit[0] = player->digit[1] = player->digit[2] = 9;
        } else if (player->coinNew <= 0) {
            player->digit[0] = player->digit[1] = player->digit[2] = 0;
        } else {
            player->digit[0] = player->coinNew / 100;
            rest = player->coinNew % 100;
            player->digit[1] = rest / 10;
            player->digit[2] = rest % 10;
        }
        for (i = 0, x = -65.0f; i < 3; i++, x += 65.0f) {
            pos.x = x + minigameStadiumMinigameResultsScreen_PlayerPosX[playerNo];
            pos.y = 75.0f;
            pos.z = 100.0f;
            Convert3DTo2D(0, &pos, &screen);
            SetBasicSpritePos(player->sprite[i], screen.x, screen.y);
            espImageSet(player->sprite[i], player->digit[i]);
            espPriSet(player->sprite[i], 0x11);
            if (player->digit[0] == 0 && player->digit[1] == 0) {
                espDispOff(player->sprite[0]);
                espDispOff(player->sprite[1]);
                ShowBasicSprite(player->sprite[2]);
            } else if (player->digit[0] == 0 && player->digit[1] != 0) {
                espDispOff(player->sprite[0]);
                ShowBasicSprite(player->sprite[1]);
                ShowBasicSprite(player->sprite[2]);
            } else {
                ShowBasicSprite(player->sprite[i]);
            }
        }
    }
}

// Makes a panel wider or narrower.
void minigameStadiumMinigameResultsScreen_PanelScale(PanelWork *work, s32 playerNo, s8 growF) {
    s16 *models = work->model;

    Hu3DModelAttrChange(models[playerNo], 4, 0);
    if (growF != 0) {
        if (growF == 1) {
            work->scale[playerNo].x += 0.1f;
            if (work->scale[playerNo].x > 2.2f) {
                work->scale[playerNo].x = 2.2f;
                work->scaleEndF |= 1;
            }
        }
    } else {
        work->scale[playerNo].x -= 0.1f;
        if (work->scale[playerNo].x < 0.2f) {
            work->scale[playerNo].x = 0.2f;
            work->scaleEndF |= 1;
        }
    }
    models = work->model;
    Hu3DModelScaleSet(models[playerNo], work->scale[playerNo].x, work->scale[playerNo].y, work->scale[playerNo].z);
}
